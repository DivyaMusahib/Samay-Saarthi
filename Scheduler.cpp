#include "Scheduler.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <iomanip>
#include <stdexcept>
#include <map>

// Helper functions for escaping/unescaping strings for file storage
std::string escapeString(const std::string& input) {
    std::string output;
    for (char c : input) {
        if (c == '|') {
            output += "\\p"; // Pipe escape sequence
        } else if (c == '\\') {
            output += "\\\\"; // Backslash escape
        } else {
            output += c;
        }
    }
    return output;
}

std::string unescapeString(const std::string& input) {
    std::string output;
    for (size_t i = 0; i < input.length(); ++i) {
        if (input[i] == '\\' && i + 1 < input.length()) {
            if (input[i + 1] == 'p') {
                output += '|';
                i++; // Skip next character
            } else if (input[i + 1] == '\\') {
                output += '\\';
                i++; // Skip next character
            } else {
                output += input[i];
            }
        } else {
            output += input[i];
        }
    }
    return output;
}


Scheduler::Scheduler(const std::string& filename) : dataFile(filename) {
    try {
        namespace fs = std::filesystem;
        fs::path dataPath(dataFile);
        if (dataPath.has_parent_path() && !fs::exists(dataPath.parent_path())) {
            fs::create_directories(dataPath.parent_path());
        }
        loadFromFile();
    } catch (const std::filesystem::filesystem_error& e) {
        std::cerr << "Filesystem error: " << e.what() << std::endl;
    }
}

Scheduler::~Scheduler() {
    saveToFile();
}

void Scheduler::sortSchedule() {
    std::sort(scheduleItems.begin(), scheduleItems.end(),
              [](const auto& a, const auto& b) { return *a < *b; });
}

void Scheduler::addToIntervalTree(const std::shared_ptr<ScheduleItem>& item) {
    if (item->getType() != ItemType::REMINDER) {
        Interval interval(item->getStartTime(), item->getEndTime(), item->getId());
        intervalTree.insert(interval);
    }
}

/**
 * @brief Finds any existing schedule items that conflict with a given time interval.
 * @param start The start of the interval to check.
 * @param end The end of the interval to check.
 * @return A vector of pointers to the conflicting items.
 */
std::vector<std::shared_ptr<ScheduleItem>> Scheduler::findConflicts(const DateTime& start, const DateTime& end) const {
    std::vector<std::shared_ptr<ScheduleItem>> conflictingItems;
    // Zero-duration items (like reminders) cannot conflict.
    if (start == end) return conflictingItems;

    Interval query(start, end);
    auto overlappingIntervals = intervalTree.findOverlapping(query);

    for (const auto& interval : overlappingIntervals) {
        auto item = findItemById(interval.id);
        if (item) {
            conflictingItems.push_back(item);
        }
    }
    return conflictingItems;
}

void Scheduler::addEvent(const std::string& title, const DateTime& start, const DateTime& end, bool force) {
    if (end < start) throw std::invalid_argument("End time cannot be before start time.");

    if (!force) {
        auto conflicts = findConflicts(start, end);
        if (!conflicts.empty()) {
            throw ScheduleConflictException("Conflict detected.", conflicts);
        }
    }

    auto event = std::make_shared<Event>(title, start, end);
    scheduleItems.push_back(event);
    addToIntervalTree(event);
    sortSchedule();
}

void Scheduler::addMeeting(const std::string& title, const DateTime& start, const DateTime& end, const std::string& location, bool force) {
    if (end < start) throw std::invalid_argument("End time cannot be before start time.");

    if (!force) {
        auto conflicts = findConflicts(start, end);
        if (!conflicts.empty()) {
            throw ScheduleConflictException("Conflict detected.", conflicts);
        }
    }

    auto meeting = std::make_shared<Meeting>(title, start, end, location);
    scheduleItems.push_back(meeting);
    addToIntervalTree(meeting);
    sortSchedule();
}

void Scheduler::addDailySchedule(const std::string& title, const DateTime& start, const DateTime& end, bool force) {
    if (end < start) throw std::invalid_argument("End time cannot be before start time.");

    if (!force) {
        auto conflicts = findConflicts(start, end);
        if (!conflicts.empty()) {
            throw ScheduleConflictException("Conflict detected.", conflicts);
        }
    }

    auto daily = std::make_shared<DailySchedule>(title, start, end);
    scheduleItems.push_back(daily);
    addToIntervalTree(daily);
    sortSchedule();
}

void Scheduler::addReminder(const std::string& title, const DateTime& time) {
    auto reminder = std::make_shared<Reminder>(title, time);
    scheduleItems.push_back(reminder);
    sortSchedule();
    std::cout << "\nReminder added: " << reminder->getDetails() << std::endl;
}

bool Scheduler::deleteItem(int id) {
    auto it = std::find_if(scheduleItems.begin(), scheduleItems.end(),
                          [id](const auto& item) { return item->getId() == id; });

    if (it != scheduleItems.end()) {
        std::cout << "\nDeleted: " << (*it)->getDetails() << std::endl;
        scheduleItems.erase(it);
        // Rebuild tree after deletion
        intervalTree = IntervalTree();
        for(const auto& item : scheduleItems) {
            addToIntervalTree(item);
        }
        return true;
    }
    return false;
}

std::vector<Conflict> Scheduler::detectAllConflicts() {
    std::vector<Conflict> conflicts;
    if (scheduleItems.size() < 2) return conflicts;

    for (const auto& item : scheduleItems) {
        if (item->getType() == ItemType::REMINDER) continue;

        Interval query(item->getStartTime(), item->getEndTime());
        auto overlappingIntervals = intervalTree.findOverlapping(query);

        for (const auto& overlap : overlappingIntervals) {
            if (item->getId() < overlap.id) { // Avoid self-comparison and duplicates
                auto otherItem = findItemById(overlap.id);
                if (otherItem) {
                    Conflict conflict;
                    conflict.item1 = item;
                    conflict.item2 = otherItem;
                    conflict.overlapStart = std::max(item->getStartTime(), otherItem->getStartTime());
                    conflict.overlapEnd = std::min(item->getEndTime(), otherItem->getEndTime());
                    conflicts.push_back(conflict);
                }
            }
        }
    }
    return conflicts;
}

std::vector<Interval> Scheduler::findFreeSlots(const DateTime& start, const DateTime& end, int durationMinutes) {
    if (end < start) throw std::invalid_argument("End of range cannot be before start.");
    return intervalTree.findFreeSlots(start, end, durationMinutes);
}

void Scheduler::displayCalendar() const {
    std::cout << "\n" << std::string(70, '=') << std::endl;
    std::cout << "                        FULL SCHEDULE CALENDAR" << std::endl;
    std::cout << std::string(70, '=') << std::endl;

    if (scheduleItems.empty()) {
        std::cout << "No scheduled items." << std::endl;
    } else {
        for (const auto& item : scheduleItems) {
            std::cout << item->getDetails() << std::endl;
        }
    }
    std::cout << std::string(70, '=') << std::endl;
}

void Scheduler::displayConflicts() {
    auto conflicts = detectAllConflicts();

    std::cout << "\n" << std::string(60, '!') << std::endl;
    std::cout << "                   ⚠️  CONFLICTS DETECTED  ⚠️" << std::endl;
    std::cout << std::string(60, '!') << std::endl;

    if (conflicts.empty()) {
        std::cout << "✓ No conflicts detected!" << std::endl;
    } else {
        for (size_t i = 0; i < conflicts.size(); ++i) {
            const auto& conflict = conflicts[i];
            std::cout << "Conflict " << (i + 1) << ":" << std::endl;
            std::cout << "   " << conflict.item1->getDetails() << std::endl;
            std::cout << "   " << conflict.item2->getDetails() << std::endl;
            std::cout << "   Overlap: " << conflict.overlapStart << " - " << conflict.overlapEnd << std::endl;
            if (i < conflicts.size() - 1) std::cout << "---" << std::endl;
        }
    }
     std::cout << std::string(60, '!') << std::endl;
}

void Scheduler::displayStatistics() const {
    std::map<ItemType, int> typeCounts;
    int totalDuration = 0;

    for (const auto& item : scheduleItems) {
        typeCounts[item->getType()]++;
        if (item->getType() != ItemType::REMINDER) {
            totalDuration += item->getDuration();
        }
    }

    std::cout << "\n" << std::string(40, '-') << std::endl;
    std::cout << "            STATISTICS" << std::endl;
    std::cout << std::string(40, '-') << std::endl;
    std::cout << "Total Items: " << scheduleItems.size() << std::endl;
    std::cout << "  - Events: " << typeCounts[ItemType::EVENT] << std::endl;
    std::cout << "  - Meetings: " << typeCounts[ItemType::MEETING] << std::endl;
    std::cout << "  - Reminders: " << typeCounts[ItemType::REMINDER] << std::endl;
    std::cout << "  - Daily Schedules: " << typeCounts[ItemType::DAILY_SCHEDULE] << std::endl;
    std::cout << "Total Scheduled Time: " << totalDuration << " minutes ("
              << std::fixed << std::setprecision(1) << (totalDuration / 60.0) << " hours)" << std::endl;
    std::cout << "Potential Conflicts: " << const_cast<Scheduler*>(this)->detectAllConflicts().size() << std::endl;
    std::cout << std::string(40, '-') << std::endl;
}

void Scheduler::saveToFile() const {
    std::ofstream file(dataFile);
    if (!file.is_open()) {
        std::cerr << "Error: Could not open file for saving: " << dataFile << std::endl;
        return;
    }

    file << ScheduleItem::getNextId() << std::endl;

    for (const auto& item : scheduleItems) {
        file << item->getId() << "|"
             << static_cast<int>(item->getType()) << "|"
             << escapeString(item->getTitle()) << "|"
             << item->getStartTime().toString() << "|"
             << item->getEndTime().toString();

        if (item->getType() == ItemType::MEETING) {
            auto meeting = std::dynamic_pointer_cast<const Meeting>(item);
            if (meeting) {
                file << "|" << escapeString(meeting->getLocation());
            }
        }
        file << std::endl;
    }
}

void Scheduler::loadFromFile() {
    std::ifstream file(dataFile);
    if (!file.is_open()) return;

    scheduleItems.clear();
    std::string line;

    if (std::getline(file, line)) {
        try {
            int nextId = std::stoi(line);
            ScheduleItem::setNextId(nextId);
        } catch (...) {
            // File might be empty or corrupt, proceed with default ID
        }
    }

    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> tokens;

        while (std::getline(ss, token, '|')) {
            tokens.push_back(token);
        }

        if (tokens.size() < 5) continue;

        try {
            int id = std::stoi(tokens[0]);
            ItemType type = static_cast<ItemType>(std::stoi(tokens[1]));
            std::string title = unescapeString(tokens[2]);
            DateTime start(tokens[3]);
            DateTime end(tokens[4]);

            std::shared_ptr<ScheduleItem> newItem = nullptr;
            switch (type) {
                case ItemType::EVENT:
                    newItem = std::make_shared<Event>(id, title, start, end);
                    break;
                case ItemType::MEETING: {
                    std::string location = (tokens.size() > 5) ? unescapeString(tokens[5]) : "";
                    newItem = std::make_shared<Meeting>(id, title, start, end, location);
                    break;
                }
                case ItemType::REMINDER:
                    newItem = std::make_shared<Reminder>(id, title, start);
                    break;
                case ItemType::DAILY_SCHEDULE:
                    newItem = std::make_shared<DailySchedule>(id, title, start, end);
                    break;
            }
            if (newItem) {
                scheduleItems.push_back(newItem);
            }

        } catch (const std::exception& e) {
            std::cerr << "Warning: Skipping corrupted line in data file. Error: " << e.what() << std::endl;
        }
    }

    sortSchedule();
    // Rebuild the interval tree from the loaded data
    intervalTree = IntervalTree();
    for(const auto& item : scheduleItems) {
        addToIntervalTree(item);
    }
}

std::shared_ptr<ScheduleItem> Scheduler::findItemById(int id) const {
    auto it = std::find_if(scheduleItems.begin(), scheduleItems.end(),
                           [id](const auto& item) { return item->getId() == id; });
    return (it != scheduleItems.end()) ? *it : nullptr;
}
