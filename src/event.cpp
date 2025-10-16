#include "event.h"

Event::Event(EventType t, double tm, int truck, int station)
    : type(t), time(tm), truckId(truck), stationId(station) {}

bool Event::operator>(const Event& other) const 
{
    // Compare based on time
    // Returns true if this event happens AFTER other event
    return time > other.time;
}