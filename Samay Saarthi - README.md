Samay Saarthi (समय सारथी): The Charioteer of Time
Samay Saarthi is a sophisticated, command-line-based scheduling application built in modern C++. It provides a robust and intuitive interface for managing a personal calendar, powered by a high-performance Interval Tree data structure for instantaneous conflict detection and efficient time-slot analysis.

This project demonstrates a strong understanding of data structures, object-oriented design, and modern C++ software engineering practices.

## 🌟 Key Features
Intelligent Conflict Detection: Automatically checks for overlapping events upon creation and asks for user confirmation, preventing accidental double-booking.

Efficient Time Analysis: Instantly find all available time slots of a specified duration within a given date range.

Multiple Item Types: Add different kinds of schedule items:

Events: General-purpose items with a start and end time.

Meetings: Events with an associated location.

Reminders: Single point-in-time notifications.

Persistent Storage: Your schedule is automatically saved to data/schedule.txt and reloaded when the application starts, with robust parsing to handle special characters.

Intuitive Menu-Driven Interface: A simple and clean number-based menu for easy navigation and operation.

Comprehensive Calendar View: Display all your scheduled items, sorted chronologically.

Schedule Statistics: Get a summary of your schedule, including the number of items of each type and total time scheduled.

## 🛠️ Technology & Architecture
Language: C++17

Core Data Structure: A custom-implemented Interval Tree provides the backbone for all time-based queries. This ensures that finding conflicts or free slots is highly efficient, with a time complexity of O(log n + k), where n is the number of items and k is the number of conflicts/results.

Object-Oriented Design: The application is built on a solid OOP foundation:

ScheduleItem: A polymorphic base class enables handling different item types (Event, Meeting) seamlessly.

Scheduler: The main engine that orchestrates all logic, from user commands to file I/O.

DateTime: A robust class for handling date and time logic with strict validation.

Error Handling: Utilizes custom exceptions (ScheduleConflictException) to manage application flow and provide clear, actionable feedback to the user.

File I/O: Uses standard C++ streams for saving and loading schedule data, with custom string escaping to ensure data integrity.

## 🚀 Getting Started
No external dependencies are required. The project can be compiled with any standard C++17 compiler.

Prerequisites
A C++17 compatible compiler (e.g., g++ version 8 or higher).

Compilation
Open your terminal, navigate to the project directory, and run the following command. This will compile all source files and create an executable named samay_saarthi.

g++ -std=c++17 -o samay_saarthi main.cpp Scheduler.cpp ScheduleItem.cpp DateTime.cpp IntervalTree.cpp

Execution
Once compiled, run the application with this command:

./samay_saarthi

The program will start, and the schedule data will be stored in data/schedule.txt.

## 🔮 Future Improvements
Unit Testing: Implement a testing suite using a framework like Google Test to verify the logic of the IntervalTree and DateTime classes.

Build System: Integrate CMake to create a more professional and portable build process.

Recurring Events: Extend the system to handle weekly or monthly recurring events.