#ifndef SCHEDULER_H
#define SCHEDULER_H

#include "ScheduleItem.h"
#include "IntervalTree.h"
#include <vector>
#include <memory>
#include <string>
#include <stdexcept>
#include <filesystem>

// Represents a conflict between two schedule items.
// MOVED TO THE TOP: This struct must be defined before it is used inside the Scheduler class.
struct Conflict {
    std::shared_ptr<ScheduleItem> item1;
    std::shared_ptr<ScheduleItem> item2;
    DateTime overlapStart;
    DateTime overlapEnd;
};

// Custom exception for handling schedule conflicts.
class ScheduleConflictException : public std::runtime_error {
private:
    std::vector<std::shared_ptr<ScheduleItem>> conflictingItems;

public:
    ScheduleConflictException(const std::string& message, std::vector<std::shared_ptr<ScheduleItem>> conflicts)
        : std::runtime_error(message), conflictingItems(std::move(conflicts)) {}

    const std::vector<std::shared_ptr<ScheduleItem>>& getConflicts() const {
        return conflictingItems;
    }
};


// Manages all schedule items, file I/O, and core logic.
class Scheduler {
private:
    std::vector<std::shared_ptr<ScheduleItem>> scheduleItems;
    IntervalTree intervalTree;
    std::string dataFile;

    // Helper functions
    void addToIntervalTree(const std::shared_ptr<ScheduleItem>& item);
    void sortSchedule();
    std::vector<std::shared_ptr<ScheduleItem>> findConflicts(const DateTime& start, const DateTime& end) const;

public:
    Scheduler(const std::string& filename = "data/schedule.txt");
    ~Scheduler();

    // Core operations now can throw a ScheduleConflictException
    void addEvent(const std::string& title, const DateTime& start, const DateTime& end, bool force = false);
    void addMeeting(const std::string& title, const DateTime& start, const DateTime& end, const std::string& location = "", bool force = false);
    void addReminder(const std::string& title, const DateTime& time);
    void addDailySchedule(const std::string& title, const DateTime& start, const DateTime& end, bool force = false);
    bool deleteItem(int id);

    // Query operations using Interval Tree
    std::vector<Conflict> detectAllConflicts();
    std::vector<Interval> findFreeSlots(const DateTime& start, const DateTime& end, int durationMinutes);

    // Display operations
    void displayCalendar() const;
    void displayConflicts();
    void displayStatistics() const;

    // File operations
    void saveToFile() const;
    void loadFromFile();

    // Utility
    std::shared_ptr<ScheduleItem> findItemById(int id) const;
    int getScheduleSize() const { return scheduleItems.size(); }
};

#endif
