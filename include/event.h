#ifndef EVENT_H
#define EVENT_H

enum class EventType {
    MINING_COMPLETE,      // Truck has finished mining operation
    ARRIVE_AT_STATION,    // Truck has reached an unload station
    UNLOAD_COMPLETE,      // Truck has finished unloading at station
    ARRIVE_AT_SITE        // Truck has arrived back at mining site
};

class Event {
public:
    EventType type;
    double time;
    int truckId;
    int stationId;

    Event(EventType t, double tm, int truck, int station = -1);

    bool operator>(const Event& other) const;
};

#endif // EVENT_H