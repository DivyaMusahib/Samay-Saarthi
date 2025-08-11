#ifndef INTERVAL_TREE_H
#define INTERVAL_TREE_H

#include "DateTime.h"
#include <vector>
#include <memory>
#include <algorithm>
#include <iostream>

// Represents a time interval with a start, end, and an associated ID.
struct Interval {
    DateTime start;
    DateTime end;
    int id; // Reference to the ScheduleItem ID

    Interval(const DateTime& s, const DateTime& e, int itemId = -1)
        : start(s), end(e), id(itemId) {}

    bool overlaps(const Interval& other) const {
        return !(end <= other.start || start >= other.end);
    }

    int getDuration() const {
        return start.getDurationInMinutes(end);
    }
};

// A node in the Interval Tree.
struct IntervalNode {
    Interval interval;
    DateTime maxEnd; // Maximum end time in the subtree rooted at this node
    std::shared_ptr<IntervalNode> left;
    std::shared_ptr<IntervalNode> right;

    IntervalNode(const Interval& i) : interval(i), maxEnd(i.end), left(nullptr), right(nullptr) {}
};

// An efficient tree data structure for storing intervals and querying for overlaps.
class IntervalTree {
private:
    std::shared_ptr<IntervalNode> root;

    // Recursive helper functions
    std::shared_ptr<IntervalNode> insert(std::shared_ptr<IntervalNode> node, const Interval& interval);
    void searchOverlapping(std::shared_ptr<IntervalNode> node, const Interval& query, std::vector<Interval>& result) const;
    void updateMaxEnd(std::shared_ptr<IntervalNode> node);
    void collectAllIntervals(std::shared_ptr<IntervalNode> node, std::vector<Interval>& result) const;

public:
    IntervalTree() : root(nullptr) {}

    // Public interface for tree operations
    void insert(const Interval& interval);
    std::vector<Interval> findOverlapping(const Interval& query) const;
    std::vector<Interval> getAllIntervals() const;
    bool isEmpty() const { return root == nullptr; }

    // Finds free slots within a given time range and minimum duration.
    std::vector<Interval> findFreeSlots(const DateTime& rangeStart, const DateTime& rangeEnd, int minDuration) const;
};

#endif
