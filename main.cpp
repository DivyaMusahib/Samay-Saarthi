#include "Scheduler.h"
#include <iostream>
#include <string>
#include <limits>
#include <stdexcept>

// Forward declarations for UI functions
void displayMenu();
int getIntegerFromUser(const std::string& prompt);
DateTime getDateTimeFromUser(const std::string& prompt);
void handleAddItem(Scheduler& scheduler);
void handleAddEvent(Scheduler& scheduler);
void handleAddMeeting(Scheduler& scheduler);
void handleAddReminder(Scheduler& scheduler);
void handleAddDaily(Scheduler& scheduler);
void handleDeleteItem(Scheduler& scheduler);
void handleFindFreeSlots(Scheduler& scheduler);

int main() {
    try {
        Scheduler scheduler("data/schedule.txt");
        bool running = true;

        // --- UPDATED WELCOME MESSAGE ---
        std::cout << "\n  === Welcome to Samay Saarthi ===" << std::endl;
        std::cout << "        The Charioteer of Your Time" << std::endl;
        // --------------------------------

        while (running) {
            try {
                displayMenu();
                int choice = getIntegerFromUser("Enter your choice: ");

                switch (choice) {
                    case 1: handleAddItem(scheduler); break;
                    case 2: handleDeleteItem(scheduler); break;
                    case 3: scheduler.displayCalendar(); break;
                    case 4: scheduler.displayConflicts(); break;
                    case 5: handleFindFreeSlots(scheduler); break;
                    case 6: scheduler.displayStatistics(); break;
                    case 7: running = false; break;
                    default: std::cout << "\nInvalid choice. Please try again.\n" << std::endl;
                }
            } catch (const std::runtime_error& e) {
                std::cout << "\n" << e.what() << " Exiting." << std::endl;
                running = false;
            }
        }
        std::cout << "\nGoodbye! Your schedule has been saved." << std::endl;

    } catch (const std::exception& e) {
        std::cerr << "A fatal error occurred: " << e.what() << std::endl;
        return 1;
    }
    return 0;
}

void displayMenu() {
    std::cout << "\n" << std::string(45, '=') << std::endl;
    std::cout << "              MAIN MENU" << std::endl;
    std::cout << std::string(45, '=') << std::endl;
    std::cout << " 1. Add Schedule Item" << std::endl;
    std::cout << " 2. Delete Schedule Item" << std::endl;
    std::cout << " 3. View Full Calendar" << std::endl;
    std::cout << " 4. Check for Conflicts" << std::endl;
    std::cout << " 5. Find Free Time Slots" << std::endl;
    std::cout << " 6. View Statistics" << std::endl;
    std::cout << " 7. Exit" << std::endl;
    std::cout << std::string(45, '=') << std::endl;
}

int getIntegerFromUser(const std::string& prompt) {
    std::string line;
    int value;
    while (true) {
        std::cout << prompt;
        if (std::getline(std::cin, line)) {
            try {
                value = std::stoi(line);
                return value;
            } catch (const std::invalid_argument&) {
                std::cout << "Invalid input. Please enter a whole number." << std::endl;
            } catch (const std::out_of_range&) {
                std::cout << "Input is out of range for an integer." << std::endl;
            }
        } else {
            throw std::runtime_error("Input stream closed.");
        }
    }
}

DateTime getDateTimeFromUser(const std::string& prompt) {
    std::string dateTimeStr;
    while (true) {
        std::cout << prompt << " (YYYY-MM-DD HH:MM): ";
        std::getline(std::cin, dateTimeStr);
        try {
            return DateTime(dateTimeStr);
        } catch (const std::invalid_argument& e) {
            std::cout << "Error: " << e.what() << ". Please use the format YYYY-MM-DD HH:MM." << std::endl;
        }
    }
}

void handleAddItem(Scheduler& scheduler) {
    std::cout << "\n--- Add New Item ---" << std::endl;
    std::cout << " 1. Event" << std::endl;
    std::cout << " 2. Meeting" << std::endl;
    std::cout << " 3. Reminder" << std::endl;
    std::cout << " 4. Daily Schedule" << std::endl;
    std::cout << " 5. Back to Main Menu" << std::endl;
    std::cout << "--------------------" << std::endl;
    
    int typeChoice = getIntegerFromUser("Enter item type: ");

    switch (typeChoice) {
        case 1: handleAddEvent(scheduler); break;
        case 2: handleAddMeeting(scheduler); break;
        case 3: handleAddReminder(scheduler); break;
        case 4: handleAddDaily(scheduler); break;
        case 5: break;
        default: std::cout << "\nInvalid type choice. Returning to main menu.\n" << std::endl;
    }
}

void handleAddEvent(Scheduler& scheduler) {
    std::string title;
    std::cout << "Enter event title: ";
    std::getline(std::cin, title);

    DateTime start = getDateTimeFromUser("Enter start time");
    DateTime end = getDateTimeFromUser("Enter end time");

    try {
        scheduler.addEvent(title, start, end);
        std::cout << "\nEvent added successfully!" << std::endl;
    } catch (const ScheduleConflictException& e) {
        std::cout << "\nWARNING: This item conflicts with the following scheduled items:" << std::endl;
        for (const auto& item : e.getConflicts()) {
            std::cout << "  - " << item->getDetails() << std::endl;
        }
        std::cout << "Do you want to add this item anyway? (y/n): ";
        
        std::string choice;
        std::getline(std::cin, choice);

        if (!choice.empty() && (choice[0] == 'y' || choice[0] == 'Y')) {
            scheduler.addEvent(title, start, end, true); // Force add
            std::cout << "\nEvent added successfully despite conflicts." << std::endl;
        } else {
            std::cout << "\nAction cancelled. Item was not added." << std::endl;
        }
    } catch (const std::exception& e) {
        std::cout << "Error adding event: " << e.what() << std::endl;
    }
}

void handleAddMeeting(Scheduler& scheduler) {
    std::string title, location;
    std::cout << "Enter meeting title: ";
    std::getline(std::cin, title);
    std::cout << "Enter meeting location: ";
    std::getline(std::cin, location);

    DateTime start = getDateTimeFromUser("Enter start time");
    DateTime end = getDateTimeFromUser("Enter end time");

    try {
        scheduler.addMeeting(title, start, end, location);
        std::cout << "\nMeeting added successfully!" << std::endl;
    } catch (const ScheduleConflictException& e) {
        std::cout << "\nWARNING: This item conflicts with the following scheduled items:" << std::endl;
        for (const auto& item : e.getConflicts()) {
            std::cout << "  - " << item->getDetails() << std::endl;
        }
        std::cout << "Do you want to add this item anyway? (y/n): ";
        
        std::string choice;
        std::getline(std::cin, choice);

        if (!choice.empty() && (choice[0] == 'y' || choice[0] == 'Y')) {
            scheduler.addMeeting(title, start, end, location, true); // Force add
            std::cout << "\nMeeting added successfully despite conflicts." << std::endl;
        } else {
            std::cout << "\nAction cancelled. Item was not added." << std::endl;
        }
    } catch (const std::exception& e) {
        std::cout << "Error adding meeting: " << e.what() << std::endl;
    }
}

void handleAddDaily(Scheduler& scheduler) {
    std::string title;
    std::cout << "Enter daily schedule title: ";
    std::getline(std::cin, title);

    DateTime start = getDateTimeFromUser("Enter start time");
    DateTime end = getDateTimeFromUser("Enter end time");

    try {
        scheduler.addDailySchedule(title, start, end);
        std::cout << "\nDaily Schedule added successfully!" << std::endl;
    } catch (const ScheduleConflictException& e) {
        std::cout << "\nWARNING: This item conflicts with the following scheduled items:" << std::endl;
        for (const auto& item : e.getConflicts()) {
            std::cout << "  - " << item->getDetails() << std::endl;
        }
        std::cout << "Do you want to add this item anyway? (y/n): ";
        
        std::string choice;
        std::getline(std::cin, choice);

        if (!choice.empty() && (choice[0] == 'y' || choice[0] == 'Y')) {
            scheduler.addDailySchedule(title, start, end, true); // Force add
            std::cout << "\nDaily Schedule added successfully despite conflicts." << std::endl;
        } else {
            std::cout << "\nAction cancelled. Item was not added." << std::endl;
        }
    } catch (const std::exception& e) {
        std::cout << "Error adding daily schedule: " << e.what() << std::endl;
    }
}

void handleAddReminder(Scheduler& scheduler) {
    std::string title;
    std::cout << "Enter reminder title: ";
    std::getline(std::cin, title);
    DateTime time = getDateTimeFromUser("Enter reminder time");
    scheduler.addReminder(title, time);
}

void handleDeleteItem(Scheduler& scheduler) {
    int id = getIntegerFromUser("Enter the ID of the item to delete: ");
    if (!scheduler.deleteItem(id)) {
        std::cout << "Item with ID " << id << " not found." << std::endl;
    }
}

void handleFindFreeSlots(Scheduler& scheduler) {
    int duration = getIntegerFromUser("Enter desired duration in minutes: ");
    DateTime start = getDateTimeFromUser("Enter search range start");
    DateTime end = getDateTimeFromUser("Enter search range end");

    try {
        auto freeSlots = scheduler.findFreeSlots(start, end, duration);
        if (freeSlots.empty()) {
            std::cout << "\nNo free slots of at least " << duration << " minutes found in the given range." << std::endl;
        } else {
            std::cout << "\n--- Available Slots ---" << std::endl;
            for (const auto& slot : freeSlots) {
                std::cout << "  " << slot.start << " - " << slot.end
                          << " (" << slot.getDuration() << " mins)" << std::endl;
            }
            std::cout << "-----------------------" << std::endl;
        }
    } catch (const std::exception& e) {
        std::cout << "Error finding free slots: " << e.what() << std::endl;
    }
}
