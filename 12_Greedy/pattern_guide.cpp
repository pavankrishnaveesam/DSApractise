/*
 * ============================================================
 *  GREEDY — PATTERN GUIDE
 * ============================================================
 *
 *  WHAT IS GREEDY:
 *  Make the LOCALLY OPTIMAL choice at each step, hoping it leads
 *  to the GLOBALLY OPTIMAL solution.
 *
 *  GREEDY vs DP:
 *  ───────────────────────────────────────────────────
 *  DP:     Try all possibilities, pick the best   → Always optimal
 *  Greedy: Make one "best" choice, move forward   → Sometimes optimal
 *  ───────────────────────────────────────────────────
 *
 *  Greedy works when:
 *  → Local best choice = global best choice (can be proven)
 *  → Problem has "greedy choice property"
 *
 *  Greedy FAILS when:
 *  → Coin Change with coins [1, 5, 11], amount=15
 *  → Greedy: 11+1+1+1+1 = 5 coins. Optimal: 5+5+5 = 3 coins.
 *
 *  KEY GREEDY PATTERNS:
 *  1. INTERVAL SCHEDULING → sort by end time
 *  2. HUFFMAN / PRIORITY BASED → process smallest/largest first
 *  3. JUMP GAME STYLE → track how far you can reach
 *
 *  ───────────────────────────────────────────────────
 *  PRACTICE ORDER:
 *  01_activity_selection.cpp   → Interval scheduling    🟢 Easy
 *  02_jump_game.cpp            → Reachability           🟡 Medium
 *  03_task_scheduler.cpp       → Frequency + Greedy     🟡 Medium
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// ─────────────────────────────────────────────────────
// INTERVAL SCHEDULING: Max non-overlapping intervals
// ─────────────────────────────────────────────────────
// Sort by END TIME. Greedily pick earliest-ending intervals.
int maxActivities(vector<vector<int>>& intervals) {
    sort(intervals.begin(), intervals.end(),
         [](auto& a, auto& b) { return a[1] < b[1]; });  // sort by end

    int count = 1;
    int lastEnd = intervals[0][1];

    for (int i = 1; i < intervals.size(); i++) {
        if (intervals[i][0] >= lastEnd) {   // no overlap
            count++;
            lastEnd = intervals[i][1];
        }
    }
    return count;
}

/*
 *  WHY SORT BY END TIME?
 *  Ending early gives maximum room for future activities.
 *  This is provably optimal (exchange argument).
 *
 *  Related LeetCode problems:
 *  → Non-overlapping Intervals (#435) — minimize removals
 *  → Meeting Rooms (#252) — can attend all?
 *  → Meeting Rooms II (#253) — min rooms needed
 */

int main() {
    vector<vector<int>> intervals = {{0,6},{1,4},{3,5},{3,8},{4,7},{5,9},{6,10},{8,11}};
    cout << "Max activities: " << maxActivities(intervals) << endl;  // 4
    return 0;
}
