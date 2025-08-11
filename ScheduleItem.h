#ifndef SCHEDULE_ITEM_H
#define SCHEDULE_ITEM_H

#include "DateTime.h"
#include <string>
#include <memory>

enum class ItemType {
    EVENT = 0,
    MEETING = 1,
    REMINDER = 2,
    DAILY_SCHEDULE = 3
};

// Base class for all schedule items.
class ScheduleItem {
protected:
    int id;
    std::string title;
    DateTime startTime;
    DateTime endTime;
    ItemType type;

    // Static member to ensure unique IDs across the application instance.
    static int nextId;

public:
    // Constructor for creating a new item with an auto-incremented ID.
    ScheduleItem(const std::string& title, const DateTime& start, const DateTime& end, ItemType type);
    // Constructor for loading an item from a file with a specific ID.
    ScheduleItem(int id, const std::string& title, const DateTime& start, const DateTime& end, ItemType type);
    virtual ~ScheduleItem() = default;

    // Getters
    int getId() const { return id; }
    std::string getTitle() const { return title; }
    DateTime getStartTime() const { return startTime; }
    DateTime getEndTime() const { return endTime; }
    ItemType getType() const { return type; }

    // Static ID management
    static int getNextId() { return nextId; }
    static void setNextId(int id) { nextId = id; }

    // Utility functions
    virtual std::string getDetails() const;
    std::string getTypeString() const;
    bool overlaps(const ScheduleItem& other) const;
    int getDuration() const;

    // Comparison for sorting
    bool operator<(const ScheduleItem& other) const;
};

// Derived class for Events
class Event : public ScheduleItem {
public:
    Event(const std::string& title, const DateTime& start, const DateTime& end);
    Event(int id, const std::string& title, const DateTime& start, const DateTime& end);
    std::string getDetails() const override;
};

// Derived class for Meetings
class Meeting : public ScheduleItem {
private:
    std::string location;

public:
    Meeting(const std::string& title, const DateTime& start, const DateTime& end, const std::string& loc = "");
    Meeting(int id, const std::string& title, const DateTime& start, const DateTime& end, const std::string& loc = "");
    std::string getDetails() const override;
    std::string getLocation() const { return location; }
};

// Derived class for Reminders
class Reminder : public ScheduleItem {
public:
    Reminder(const std::string& title, const DateTime& time);
    Reminder(int id, const std::string& title, const DateTime& time);
    std::string getDetails() const override;
};

// Derived class for Daily Schedules
class DailySchedule : public ScheduleItem {
public:
    DailySchedule(const std::string& title, const DateTime& start, const DateTime& end);
    DailySchedule(int id, const std::string& title, const DateTime& start, const DateTime& end);
    std::string getDetails() const override;
};

#endif
