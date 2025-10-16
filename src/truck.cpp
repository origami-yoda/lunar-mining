/**
 * @file truck.cpp
 * @brief Implementation of Truck class
 */

#include "truck.h"
#include "constants.h"

Truck::Truck(int id)
    : id_(id),
      state_(TruckState::MINING),
      stateStartTime_(0.0),
      assingedStationId_(-1),
      currentHe3Load_(0.0),
      stats_(id)
{}

int Truck::getId() const
{
    return id_;
}

TruckState Truck::getState() const
{
    return state_;
}

int Truck::getAssingedStationId() const
{
    return assingedStationId_;
}

double Truck::getCurrentLoad() const
{
    return currentHe3Load_;
}

const TruckStats& Truck::getTruckStats() const
{
    return stats_;
}

void Truck::setState(TruckState newState, double currentTime)
{
    double elapsed = currentTime - stateStartTime_;

    switch (state_)
    {
        case TruckState::MINING:
        {
            stats_.totalMininingTime += elapsed;
            double mined = HE3_PER_MIN * elapsed;
            currentHe3Load_ += mined;
            stats_.totalHe3Mined += mined;
            break;
        }
        case TruckState::TRAVELING_TO_STATION:
        {
            stats_.totalTravelTime += elapsed;
            break;
        }
        case TruckState::TRAVELING_TO_SITE:
        {
            stats_.totalTravelTime += elapsed;
            break;
        }
        case TruckState::QUEUED_AT_STATION:
        {
            stats_.totalQueueTime += elapsed;
            break;
        }
        case TruckState::UNLOADING:
        {
            stats_.totalUnloadTime += elapsed;
            stats_.completedTrips++;
            break;
        }
    }

    state_ = newState;
    stateStartTime_ = currentTime;
}

void Truck::setAssignedStation(int stationId)
{
    assingedStationId_ = stationId;
}

double Truck::unloadHe3()
{
    double unloaded = currentHe3Load_;
    currentHe3Load_ = 0.0;
    return unloaded;
}

void Truck::finalizeStats(double endTime)
{
    double elapsed = endTime - stateStartTime_;

    switch (state_)
    {
        case TruckState::MINING:
        {
            stats_.totalMininingTime += elapsed;
            double he3Produced = HE3_PER_MIN * elapsed;
            currentHe3Load_ += he3Produced;
            stats_.totalHe3Mined += he3Produced;
            break;
        }
        case TruckState::TRAVELING_TO_STATION:
        {
            stats_.totalTravelTime += elapsed;
            break;
        }
        case TruckState::TRAVELING_TO_SITE:
        {
            stats_.totalTravelTime += elapsed;
            break;
        }
        case TruckState::QUEUED_AT_STATION:
        {
            stats_.totalQueueTime += elapsed;
            break;
        }
        case TruckState::UNLOADING:
        {
            stats_.totalUnloadTime += elapsed;
            break;
        }
    }
}