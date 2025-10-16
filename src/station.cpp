#include "station.h"
#include "constants.h"

Station::Station(int id)
    : id_(id),
      busy_(false),
      busyStart_(0.0),
      lastIdleTime_(0.0),
      stats_(id)
{}

int Station::getId() const
{
    return id_;
}

bool Station::isBusy() const
{
    return busy_;
}

int Station::getQueueLength() const
{
    return static_cast<int>(queue_.size());
}

double Station::getWaitTime(double currentTime) const
{
    double wait = 0.0;
    
    // If busy, add remaining time for current truck
    if (busy_)
    {
        double elapsed = currentTime - busyStart_;
        double remaining = UNLOAD_TIME - elapsed;
        if (remaining > 0.0)
        {
            wait += remaining;
        }
    }
    
    // Add time for all trucks in queue
    wait += UNLOAD_TIME * static_cast<double>(queue_.size());
    
    return wait;
}

void Station::addTruckToQueue(int truckId, double currentTime)
{
    queue_.push(truckId);
    
    // Update max queue length statistic
    if (static_cast<int>(queue_.size()) > stats_.maxQueueLength)
    {
        stats_.maxQueueLength = static_cast<int>(queue_.size());
    }
}

int Station::getNextTruckFromQueue(double currentTime)
{
    if (queue_.empty())
    {
        return -1;
    }
    
    int truckId = queue_.front();
    queue_.pop();
    return truckId;
}

void Station::startUnloading(double currentTime)
{
    // If was idle, record idle time
    if (!busy_)
    {
        stats_.totalIdleTime += (currentTime - lastIdleTime_);
    }
    
    busy_ = true;
    busyStart_ = currentTime;
}

void Station::finishUnloading(double currentTime)
{
    if (busy_)
    {
        // Record active time
        stats_.totalActiveTime += (currentTime - busyStart_);
        stats_.totalTrucksServiced += 1;
        
        // Station becomes idle
        busy_ = false;
        lastIdleTime_ = currentTime;
    }
}

void Station::recordHe3Unloaded(double amount)
{
    stats_.totalHe3Processed += amount;
}

void Station::finalizeStats(double simulationEndTime)
{
    if (busy_)
    {
        // Still processing a truck at end of simulation
        stats_.totalActiveTime += (simulationEndTime - busyStart_);
    }
    else
    {
        // Was idle at end of simulation
        stats_.totalIdleTime += (simulationEndTime - lastIdleTime_);
    }
}

const StationStats& Station::getStats() const
{
    return stats_;
}