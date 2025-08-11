#include "ScheduleItem.h"
#include <sstream>
#include <iomanip>

// Initialize the static ID counter.
int ScheduleItem::nextId = 1;

// Constructor for new items (auto-increments ID)
ScheduleItem::ScheduleItem(const std::string& title, const DateTime& start,
                           const DateTime& end, ItemType type)
    : id(nextId++), title(title), startTime(start), endTime(end), type(type) {}

// Constructor for loaded items (uses provided ID)
ScheduleItem::ScheduleItem(int id, const std::string& title, const DateTime& start,
                           const DateTime& end, ItemType type)
    : id(id), title(title), startTime(start), endTime(end), type(type) {}

std::string ScheduleItem::getDetails() const {
    std::ostringstream oss;
    oss << std::left << std::setw(8) << ("[" + std::to_string(id) + "]")
        << std::setw(10) << getTypeString()
        << ": " << title
        << " (" << startTime << " - " << endTime << ")";
    return oss.str();
}

std::string ScheduleItem::getTypeString() const {
    switch(type) {
        case ItemType::EVENT: return "EVENT";
        case ItemType::MEETING: return "MEETING";
        case ItemType::REMINDER: return "REMINDER";
        case ItemType::DAILY_SCHEDULE: return "DAILY";
        default: return "UNKNOWN";
    }
}

bool ScheduleItem::overlaps(const ScheduleItem& other) const {
    return !(endTime <= other.startTime || startTime >= other.endTime);
}

int ScheduleItem::getDuration() const {
    return startTime.getDurationInMinutes(endTime);
}

bool ScheduleItem::operator<(const ScheduleItem& other) const {
    if (startTime != other.startTime) {
        return startTime < other.startTime;
    }
    return endTime < other.endTime;
}

// --- Event Implementation ---
Event::Event(const std::string& title, const DateTime& start, const DateTime& end)
    : ScheduleItem(title, start, end, ItemType::EVENT) {}
Event::Event(int id, const std::string& title, const DateTime& start, const DateTime& end)
    : ScheduleItem(id, title, start, end, ItemType::EVENT) {}
std::string Event::getDetails() const {
    return ScheduleItem::getDetails() + " [" + std::to_string(getDuration()) + " mins]";
}

// --- Meeting Implementation ---
Meeting::Meeting(const std::string& title, const DateTime& start,
                 const DateTime& end, const std::string& loc)
    : ScheduleItem(title, start, end, ItemType::MEETING), location(loc) {}
Meeting::Meeting(int id, const std::string& title, const DateTime& start,
                 const DateTime& end, const std::string& loc)
    : ScheduleItem(id, title, start, end, ItemType::MEETING), location(loc) {}
std::string Meeting::getDetails() const {
    std::string details = ScheduleItem::getDetails();
    if (!location.empty()) {
        details += " @ " + location;
    }
    return details + " [" + std::to_string(getDuration()) + " mins]";
}

// --- Reminder Implementation ---
Reminder::Reminder(const std::string& title, const DateTime& time)
    : ScheduleItem(title, time, time, ItemType::REMINDER) {}
Reminder::Reminder(int id, const std::string& title, const DateTime& time)
    : ScheduleItem(id, title, time, time, ItemType::REMINDER) {}
std::string Reminder::getDetails() const {
     std::ostringstream oss;
    oss << std::left << std::setw(8) << ("[" + std::to_string(id) + "]")
        << std::setw(10) << getTypeString()
        << ": " << title
        << " (At: " << startTime << ")";
    return oss.str();
}

// --- DailySchedule Implementation ---
DailySchedule::DailySchedule(const std::string& title, const DateTime& start, const DateTime& end)
    : ScheduleItem(title, start, end, ItemType::DAILY_SCHEDULE) {}
DailySchedule::DailySchedule(int id, const std::string& title, const DateTime& start, const DateTime& end)
    : ScheduleItem(id, title, start, end, ItemType::DAILY_SCHEDULE) {}
std::string DailySchedule::getDetails() const {
    return ScheduleItem::getDetails() + " [Daily Routine]";
}
