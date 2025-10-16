#include "simulation.h"
#include "constants.h"
#include <iostream>
#include <iomanip>
#include <algorithm>
#include <limits>

Simulation::Simulation(int numTrucks, int numStations, unsigned int seed)
    : rng_(seed),
      miningTimeDist_(MIN_MINING_TIME, MAX_MINING_TIME),
      currentTime_(0.0)
{
    for (int i = 0; i < numTrucks; ++i)
    {
        trucks_.push_back(std::make_unique<Truck>(i));
    }

    for (int i = 0; i < numStations; ++i)
    {
        stations_.push_back(std::make_unique<Station>(i));
    }

    // Schedule initial mining complete events for all trucks
    for (int i = 0; i < numTrucks; ++i)
    {
        double miningTime = miningTimeDist_(rng_);
        trucks_[i]->setState(TruckState::MINING, 0.0);
        eventQueue_.push(Event(EventType::MINING_COMPLETE, miningTime, i));
    }
}

void Simulation::run()
{
    std::cout << "Starting simulation with " << trucks_.size() 
              << " trucks and " << stations_.size() << " stations...\n";

    std::cout << "Initial events scheduled: " << eventQueue_.size() << "\n";

    int eventCount = 0;
    while (!eventQueue_.empty() && currentTime_ < SIMULATION_DURATION)
    {
        Event event = eventQueue_.top();
        eventQueue_.pop();

        // Jump to event time
        currentTime_ = event.time;

        // Don't process events beyond simulation end
        if (currentTime_ > SIMULATION_DURATION)
        {
            break;
        }

        eventCount++;

        processEvent(event);
    }

    std::cout << "Total events processed: " << eventCount << "\n";

    finalize();
}

void Simulation::processEvent(const Event& event)
{
    if (event.truckId < 0 || event.truckId >= static_cast<int>(trucks_.size()))
    {
        std::cerr << "Error: Invalid truck ID " << event.truckId << "\n";
        return;
    }

    Truck& truck = *trucks_[event.truckId];

    switch (event.type)
    {
        case EventType::MINING_COMPLETE:
            handleMiningComplete(truck);
            break;
        
        case EventType::ARRIVE_AT_STATION:
            handleArriveAtStation(truck);
            break;
        
        case EventType::UNLOAD_COMPLETE:
            handleUnloadComplete(truck, event.stationId);
            break;
        
        case EventType::ARRIVE_AT_SITE:
            handleArriveAtSite(truck);
            break;
    }
}

void Simulation::handleMiningComplete(Truck& truck)
{
    // Truck finished mining, now travels to station
    truck.setState(TruckState::TRAVELING_TO_STATION, currentTime_);
    
    // Schedule arrival at station
    double arrivalTime = currentTime_ + TRAVEL_TIME;
    eventQueue_.push(Event(EventType::ARRIVE_AT_STATION, arrivalTime, truck.getId()));
}

void Simulation::handleArriveAtStation(Truck& truck)
{
    // Find station with minimum estimated wait time
    Station* bestStation = nullptr;
    double minWaitTime = std::numeric_limits<double>::max();

    for (auto& station : stations_)
    {
        double waitTime = station->getWaitTime(currentTime_);
        if (waitTime < minWaitTime)
        {
            minWaitTime = waitTime;
            bestStation = station.get();
        }
    }

    // Assign truck to this station
    truck.setAssignedStation(bestStation->getId());
    
    // Add truck to station's queue
    truck.setState(TruckState::QUEUED_AT_STATION, currentTime_);
    bestStation->addTruckToQueue(truck.getId(), currentTime_);

    // If station is idle, start unloading immediately
    if (!bestStation->isBusy())
    {
        startUnloading(truck, *bestStation);
    }
}

void Simulation::startUnloading(Truck& truck, Station& station)
{
    truck.setState(TruckState::UNLOADING, currentTime_);
    station.startUnloading(currentTime_);

    // Schedule unload complete event
    double unloadCompleteTime = currentTime_ + UNLOAD_TIME;
    eventQueue_.push(Event(EventType::UNLOAD_COMPLETE, unloadCompleteTime, truck.getId(), station.getId()));
}

void Simulation::handleUnloadComplete(Truck& truck, int stationId)
{
    // Validate station ID from event
    if (stationId < 0 || stationId >= static_cast<int>(stations_.size()))
    {
        std::cerr << "Error: Invalid station ID " << stationId << " in event for truck " << truck.getId() << "\n";
        return;
    }

    // Get the station that just finished unloading this truck
    Station& station = *stations_[stationId];

    // Transfer He-3 from truck to station (this is where He-3 is counted as "processed")
    double he3Amount = truck.unloadHe3();
    station.recordHe3Unloaded(he3Amount);

    // Complete unloading at station
    station.finishUnloading(currentTime_);

    // Clear truck's station assignment
    truck.setAssignedStation(-1);
    
    // Truck travels back to mining site
    truck.setState(TruckState::TRAVELING_TO_SITE, currentTime_);
    
    // Schedule arrival at site
    double arrivalTime = currentTime_ + TRAVEL_TIME;
    eventQueue_.push(Event(EventType::ARRIVE_AT_SITE, arrivalTime, truck.getId()));

    // If there are trucks waiting at this station, start next one
    if (station.getQueueLength() > 0)
    {
        int nextTruckId = station.getNextTruckFromQueue(currentTime_);
        if (nextTruckId >= 0 && nextTruckId < static_cast<int>(trucks_.size()))
        {
            Truck& nextTruck = *trucks_[nextTruckId];
            startUnloading(nextTruck, station);
        }
    }
}

void Simulation::handleArriveAtSite(Truck& truck)
{
    // Truck arrived at mining site, start mining
    truck.setState(TruckState::MINING, currentTime_);
    
    // Generate random mining duration
    double miningDuration = miningTimeDist_(rng_);
    
    // Schedule mining complete event
    double miningCompleteTime = currentTime_ + miningDuration;
    
    // Don't schedule events beyond simulation end
    if (miningCompleteTime <= SIMULATION_DURATION)
    {
        eventQueue_.push(Event(EventType::MINING_COMPLETE, miningCompleteTime, truck.getId()));
    }
}

void Simulation::finalize()
{
    for (auto& truck : trucks_)
    {
        truck->finalizeStats(currentTime_);
    }

    for (auto& station : stations_)
    {
        station->finalizeStats(currentTime_);
    }
}

void Simulation::printStatistics() const
{
    std::cout << "\n";
    std::cout << "SIMULATION STATISTICS\n";

    printTruckStatistics();
    std::cout << "\n";
    printStationStatistics();
    std::cout << "\n";
    printSummary();
}

void Simulation::printTruckStatistics() const
{
    std::cout << "TRUCK STATISTICS:\n";

    for (const auto& truck : trucks_)
    {
        const TruckStats& stats = truck->getTruckStats();
        
        std::cout << "Truck " << truck->getId() << ":\n";
        std::cout << "  Total He-3 Mined:    " << std::fixed << std::setprecision(2) 
                  << stats.totalHe3Mined << " units\n";
        std::cout << "  Trips Completed:     " << stats.completedTrips << "\n";
        std::cout << "  Mining Time:         " << std::setprecision(1) 
                  << stats.totalMininingTime << " min (" << (stats.totalMininingTime / 60.0) << " hrs)\n";
        std::cout << "  Travel Time:         " << stats.totalTravelTime 
                  << " min (" << (stats.totalTravelTime / 60.0) << " hrs)\n";
        std::cout << "  Queue Time:          " << stats.totalQueueTime 
                  << " min (" << (stats.totalQueueTime / 60.0) << " hrs)\n";
        std::cout << "  Unload Time:         " << stats.totalUnloadTime 
                  << " min (" << (stats.totalUnloadTime / 60.0) << " hrs)\n";
        
        double utilization = stats.getProductivity() * 100.0;
        
        std::cout << "  Productivity:        " << std::setprecision(1) 
                  << utilization << "%\n\n";
    }
}

void Simulation::printStationStatistics() const
{
    std::cout << "STATION STATISTICS:\n";
    std::cout << "------------------\n";

    for (const auto& station : stations_)
    {
        const StationStats& stats = station->getStats();
        
        std::cout << "Station " << station->getId() << ":\n";
        std::cout << "  Trucks Processed:    " << stats.totalTrucksServiced << "\n";
        std::cout << "  Total He-3 Unloaded: " << std::fixed << std::setprecision(2) 
                  << stats.totalHe3Processed << " units\n";
        std::cout << "  Avg He-3 per Truck:  " << std::setprecision(2) 
                  << stats.getAverageHe3PerTruck() << " units\n";
        std::cout << "  Busy Time:           " << std::setprecision(1) 
                  << stats.totalActiveTime << " min (" << (stats.totalActiveTime / 60.0) << " hrs)\n";
        std::cout << "  Idle Time:           " << stats.totalIdleTime 
                  << " min (" << (stats.totalIdleTime / 60.0) << " hrs)\n";
        std::cout << "  Max Queue Length:    " << stats.maxQueueLength << "\n";
        
        double utilization = stats.getUtilization() * 100.0;
        
        std::cout << "  Utilization:         " << std::setprecision(1) 
                  << utilization << "%\n\n";
    }
}

void Simulation::printSummary() const
{
    std::cout << "OVERALL SUMMARY:\n";

    // Calculate total He-3 mined by trucks
    double totalHe3Mined = 0.0;
    int totalTrips = 0;
    for (const auto& truck : trucks_)
    {
        const TruckStats& stats = truck->getTruckStats();
        totalHe3Mined += stats.totalHe3Mined;
        totalTrips += stats.completedTrips;
    }

    double totalHe3Processed = 0.0;
    int totalTrucksProcessed = 0;
    for (const auto& station : stations_)
    {
        const StationStats& stats = station->getStats();
        totalHe3Processed += stats.totalHe3Processed;
        totalTrucksProcessed += stats.totalTrucksServiced;
    }

    std::cout << "  Total He-3 Mined:        " << std::fixed << std::setprecision(2) 
              << totalHe3Mined << " units\n";
    std::cout << "  Total He-3 Processed:    " << totalHe3Processed << " units\n";
    std::cout << "  He-3 In Transit:         " << (totalHe3Mined - totalHe3Processed) << " units\n";
    std::cout << "  Total Trips Completed:   " << totalTrips << "\n";
    std::cout << "  Avg He-3 per Trip:       " << std::setprecision(2) 
              << (totalTrips > 0 ? totalHe3Processed / totalTrips : 0.0) << " units\n";
    std::cout << "  Trucks:                  " << trucks_.size() << "\n";
    std::cout << "  Stations:                " << stations_.size() << "\n";
    std::cout << "  Truck/Station Ratio:     " << std::setprecision(2) 
              << (double)trucks_.size() / stations_.size() << ":1\n";
}