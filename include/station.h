#ifndef STATION_H
#define STATION_H

#include <queue>
#include "stats.h"

class Station
{
private:
    int id_;
    std::queue<int> queue_;  
    bool busy_;
    double busyStart_;
    double lastIdleTime_;
    StationStats stats_;

public:
    explicit Station(int id);

    int getId() const;
    bool isBusy() const;
    int getQueueLength() const;
    
    double getWaitTime(double currentTime) const;
    void addTruckToQueue(int truckId, double currentTime);
    int getNextTruckFromQueue(double currentTime);
    void startUnloading(double currentTime);
    void finishUnloading(double currentTime);
    void recordHe3Unloaded(double amount);
    void finalizeStats(double simulationEndTime);
    const StationStats& getStats() const;
};

#endif // STATION_H