#ifndef STATS_H
#define STATS_H

struct TruckStats
{
    int truckID;
    int completedTrips;
    double totalMininingTime;
    double totalTravelTime;
    double totalQueueTime;
    double totalUnloadTime;
    double totalHe3Mined;

    explicit TruckStats(int id):
        truckID(id),
        completedTrips(0),
        totalMininingTime(0),
        totalTravelTime(0),
        totalQueueTime(0),
        totalUnloadTime(0),
        totalHe3Mined(0) {}

    double getTotalActiveTime() const 
    {
        return totalMininingTime + totalTravelTime + totalUnloadTime;
    }

    double getProductivity() const
    {
        double active = getTotalActiveTime();
        if (active > 0.0)
        {
            return active / (active + totalQueueTime);
        }
        else 
        {
            return 0.0;
        }
    }
};

struct StationStats
{
    int stationId;
    int totalTrucksServiced;
    double totalActiveTime;
    double totalIdleTime;
    int maxQueueLength;
    double totalHe3Processed;

    explicit StationStats(int id):
        stationId(id),
        totalTrucksServiced(0),
        totalActiveTime(0),
        totalIdleTime(0),
        maxQueueLength(0),
        totalHe3Processed(0) {}

    double getUtilization() const
    {
        double totalTime = totalActiveTime + totalIdleTime;
        if (totalTime > 0.0)
        {
            return totalActiveTime / totalTime;
        }
        else 
        {
            return 0.0;
        }
    }

    double getAverageHe3PerTruck() const
    {
        if (totalTrucksServiced > 0)
        {
            return totalHe3Processed / totalTrucksServiced;
        }
        else 
        {
            return 0.0;
        }
    }
};

#endif // STATS_H