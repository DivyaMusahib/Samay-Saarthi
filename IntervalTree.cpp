#include "IntervalTree.h"

/**
 * @brief Updates the maxEnd value of a node based on its children.
 * @param node The node to update.
 */
void IntervalTree::updateMaxEnd(std::shared_ptr<IntervalNode> node) {
    if (!node) return;

    node->maxEnd = node->interval.end;
    if (node->left && node->left->maxEnd > node->maxEnd) {
        node->maxEnd = node->left->maxEnd;
    }
    if (node->right && node->right->maxEnd > node->maxEnd) {
        node->maxEnd = node->right->maxEnd;
    }
}

/**
 * @brief Recursively inserts a new interval into the tree.
 * @param node The current node in the recursion.
 * @param interval The interval to insert.
 * @return The root of the modified subtree.
 */
std::shared_ptr<IntervalNode> IntervalTree::insert(std::shared_ptr<IntervalNode> node, const Interval& interval) {
    if (!node) {
        return std::make_shared<IntervalNode>(interval);
    }

    // Insert into the left or right subtree based on the start time.
    if (interval.start < node->interval.start) {
        node->left = insert(node->left, interval);
    } else {
        node->right = insert(node->right, interval);
    }

    // Update the maxEnd value on the way back up the recursion.
    if (node->maxEnd < interval.end) {
        node->maxEnd = interval.end;
    }
    
    return node;
}

/**
 * @brief Recursively searches for intervals that overlap with a query interval.
 * @param node The current node in the recursion.
 * @param query The interval to check for overlaps.
 * @param result A vector to store the found overlapping intervals.
 */
void IntervalTree::searchOverlapping(std::shared_ptr<IntervalNode> node, const Interval& query, std::vector<Interval>& result) const {
    if (!node) return;

    // If the current node's interval overlaps, add it to the results.
    if (node->interval.overlaps(query)) {
        result.push_back(node->interval);
    }

    // If the left child's maxEnd is after the query's start, there might be an overlap there.
    if (node->left && node->left->maxEnd > query.start) {
        searchOverlapping(node->left, query, result);
    }

    // The right child is searched if the query could possibly overlap with it.
    searchOverlapping(node->right, query, result);
}

/**
 * @brief Performs an in-order traversal to collect all intervals in the tree.
 * @param node The current node in the recursion.
 * @param result A vector to store all the intervals.
 */
void IntervalTree::collectAllIntervals(std::shared_ptr<IntervalNode> node, std::vector<Interval>& result) const {
    if (!node) return;
    collectAllIntervals(node->left, result);
    result.push_back(node->interval);
    collectAllIntervals(node->right, result);
}

// Public Methods

void IntervalTree::insert(const Interval& interval) {
    root = insert(root, interval);
}

std::vector<Interval> IntervalTree::findOverlapping(const Interval& query) const {
    std::vector<Interval> result;
    searchOverlapping(root, query, result);
    return result;
}

std::vector<Interval> IntervalTree::getAllIntervals() const {
    std::vector<Interval> result;
    collectAllIntervals(root, result);
    return result;
}

std::vector<Interval> IntervalTree::findFreeSlots(const DateTime& rangeStart, const DateTime& rangeEnd, int minDuration) const {
    std::vector<Interval> freeSlots;
    
    // Get all scheduled intervals that overlap with the desired range.
    Interval queryRange(rangeStart, rangeEnd);
    std::vector<Interval> busySlots = findOverlapping(queryRange);

    // Sort the busy slots by their start time to process them chronologically.
    std::sort(busySlots.begin(), busySlots.end(),
              [](const Interval& a, const Interval& b) {
                  return a.start < b.start;
              });

    // Use a "cursor" to track the end of the last known busy period.
    DateTime currentTime = rangeStart;

    for (const auto& busy : busySlots) {
        // If there's a gap between the cursor and the start of the next busy slot...
        if (currentTime < busy.start) {
            int gapDuration = currentTime.getDurationInMinutes(busy.start);
            // If the gap is long enough, it's a free slot.
            if (gapDuration >= minDuration) {
                freeSlots.emplace_back(currentTime, busy.start);
            }
        }
        // Move the cursor to the end of the current busy slot.
        if (currentTime < busy.end) {
            currentTime = busy.end;
        }
    }

    // After checking all busy slots, check for a final gap at the end of the range.
    if (currentTime < rangeEnd) {
        int finalGapDuration = currentTime.getDurationInMinutes(rangeEnd);
        if (finalGapDuration >= minDuration) {
            freeSlots.emplace_back(currentTime, rangeEnd);
        }
    }

    return freeSlots;
}
