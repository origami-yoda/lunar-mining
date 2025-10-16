#ifndef TRUCK_H
#define TRUCK_H

#include "stats.h"

enum class TruckState
{
    MINING, 
    TRAVELING_TO_STATION,
    QUEUED_AT_STATION, 
    UNLOADING,
    TRAVELING_TO_SITE
};

class Truck
{
private:
    int id_;
    TruckState state_;
    double stateStartTime_;
    int assingedStationId_;
    double currentHe3Load_;
    TruckStats stats_;
 
public:
    explicit Truck(int id);
    
    int getId() const;
    TruckState getState() const;
    int getAssingedStationId() const;
    double getCurrentLoad() const;
    const TruckStats& getTruckStats() const;
    
    void setState(TruckState newState, double currentTime);
    void setAssignedStation(int stationId);
    void finalizeStats(double endTime);
    double unloadHe3();
};

#endif // TRUCK_H