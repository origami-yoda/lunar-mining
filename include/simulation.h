#ifndef SIMULATION_H
#define SIMULATION_H

#include <vector>
#include <queue>
#include <memory>
#include <random>
#include "truck.h"
#include "station.h"
#include "event.h"

class Simulation
{
private:
    std::vector<std::unique_ptr<Truck>> trucks_;
    std::vector<std::unique_ptr<Station>> stations_;
    std::priority_queue<Event, std::vector<Event>, std::greater<Event>> eventQueue_;
    std::mt19937 rng_;
    std::uniform_real_distribution<double> miningTimeDist_;
    double currentTime_;

    // Event handlers
    void processEvent(const Event& event);
    void handleMiningComplete(Truck& truck);
    void handleArriveAtStation(Truck& truck);
    void handleUnloadComplete(Truck& truck, int stationId); 
    void handleArriveAtSite(Truck& truck);
    void startUnloading(Truck& truck, Station& station);

    void finalize();

    void printTruckStatistics() const;
    void printStationStatistics() const;
    void printSummary() const;

public:
    Simulation(int numTrucks, int numStations, unsigned int seed = 42);

    void run();
    void printStatistics() const;
};

#endif // SIMULATION_H