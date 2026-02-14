/*
 * ============================================================
 *  PROBLEM: Course Schedule (LeetCode #207)
 *  Link: https://leetcode.com/problems/course-schedule/
 *  Difficulty: 🟡 Medium
 *  Pattern: CYCLE DETECTION IN DIRECTED GRAPH (Topological Sort)
 * ============================================================
 *
 *  STATEMENT:
 *  Given numCourses and prerequisites, determine if you can
 *  finish all courses (no circular dependencies).
 *
 *  THINK:
 *  Prerequisites = directed graph. Cycle = impossible to finish.
 *  → Detect if directed graph has a cycle!
 *
 *  APPROACH: BFS with in-degree (Kahn's algorithm)
 *  1. Count in-degrees (how many prereqs each course has)
 *  2. Start with courses that have 0 prereqs
 *  3. Process them, reduce in-degrees of dependent courses
 *  4. If all courses processed → no cycle!
 * ============================================================
 */
#include <iostream>
#include <vector>
#include <queue>
using namespace std;

bool canFinish(int numCourses, vector<vector<int>>& prerequisites) {
    vector<vector<int>> graph(numCourses);
    vector<int> inDegree(numCourses, 0);

    // Build graph
    for (auto& pre : prerequisites) {
        graph[pre[1]].push_back(pre[0]);   // pre[1] → pre[0]
        inDegree[pre[0]]++;
    }

    // Start with courses having 0 prerequisites
    queue<int> q;
    for (int i = 0; i < numCourses; i++) {
        if (inDegree[i] == 0) q.push(i);
    }

    int completed = 0;
    while (!q.empty()) {
        int course = q.front(); q.pop();
        completed++;

        for (int next : graph[course]) {
            inDegree[next]--;
            if (inDegree[next] == 0) q.push(next);   // all prereqs done!
        }
    }

    return completed == numCourses;   // all courses completed?
}

/*
 *  DRY RUN: numCourses=4, prerequisites=[[1,0],[2,0],[3,1],[3,2]]
 *
 *  Graph: 0 → [1,2], 1 → [3], 2 → [3]
 *  In-degrees: [0, 1, 1, 2]
 *
 *  Queue: [0] (only course with 0 prereqs)
 *  Process 0: completed=1, reduce 1→0, reduce 2→0 → queue: [1, 2]
 *  Process 1: completed=2, reduce 3→1 → queue: [2]
 *  Process 2: completed=3, reduce 3→0 → queue: [3]
 *  Process 3: completed=4 → all done! ✅
 *
 *  TOPOLOGICAL SORT:
 *  The order we processed: [0, 1, 2, 3] is a valid course order.
 *  Course Schedule II (#210) asks you to return this order.
 *
 *  Time: O(V + E)   Space: O(V + E)
 */

int main() {
    vector<vector<int>> prereqs = {{1,0},{2,0},{3,1},{3,2}};
    cout << (canFinish(4, prereqs) ? "Can finish" : "Cannot finish") << endl;

    vector<vector<int>> cycle = {{1,0},{0,1}};   // cycle!
    cout << (canFinish(2, cycle) ? "Can finish" : "Cannot finish") << endl;

    return 0;
}
