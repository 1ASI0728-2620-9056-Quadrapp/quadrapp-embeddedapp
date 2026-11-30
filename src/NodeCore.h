#ifndef QUADRAPP_NODE_CORE_H
#define QUADRAPP_NODE_CORE_H

/** Event/command contracts: sensors raise events, actuators handle commands. */

struct Event {
    int id;
    int source;  // index of the sensor that raised it
};

struct Command {
    int id;
};

class EventHandler {
public:
    virtual ~EventHandler() = default;
    virtual void on(const Event& event) = 0;
};

class CommandHandler {
public:
    virtual ~CommandHandler() = default;
    virtual void handle(const Command& command) = 0;
};

class Sensor {
public:
    Sensor(int index, EventHandler& handler) : index(index), handler(handler) {}
    virtual ~Sensor() = default;
    virtual void begin() = 0;
    virtual void measure() = 0;

protected:
    void raise(int eventId) { handler.on(Event{eventId, index}); }
    const int index;

private:
    EventHandler& handler;
};

#endif
