/*
 * ============================================================
 *  ARRAYS & HASHING — PATTERN GUIDE
 * ============================================================
 *
 *  This is the MOST USED pattern family. ~30% of all interview
 *  problems involve hashing in some form.
 *
 *  THE KEY INSIGHT:
 *  ───────────────────────────────────────────────────
 *  Brute force → "Let me check everything"    → O(n²)
 *  HashMap     → "Let me REMEMBER and LOOKUP" → O(n)
 *  ───────────────────────────────────────────────────
 *
 *  3 SUB-PATTERNS:
 *
 *  1. FREQUENCY COUNTING
 *     → "count", "most common", "duplicate", "frequency"
 *     → Use: unordered_map<element, count>
 *
 *  2. LOOKUP / EXISTENCE CHECK
 *     → "find pair", "complement", "have we seen this before"
 *     → Use: unordered_map<value, index> or unordered_set
 *
 *  3. PREFIX SUM
 *     → "subarray sum", "range sum", "cumulative"
 *     → Use: prefix array + sometimes HashMap
 *
 *  ───────────────────────────────────────────────────
 *  HASHMAP CHEAT SHEET (C++ unordered_map):
 *  ───────────────────────────────────────────────────
 *
 *  unordered_map<int, int> m;
 *
 *  m[key] = value;        // insert or update      O(1)
 *  m.count(key);          // 0 or 1 (exists?)      O(1)
 *  m[key]++;              // increment counter      O(1)
 *  m.erase(key);          // remove                 O(1)
 *  m.find(key) != m.end() // another way to check   O(1)
 *
 *  // iterate all pairs
 *  for (auto& [key, val] : m) {
 *      // use key and val
 *  }
 *
 *  unordered_set<int> s;
 *  s.insert(val);         // add
 *  s.count(val);          // 0 or 1
 *  s.erase(val);          // remove
 *
 *  ───────────────────────────────────────────────────
 *  PRACTICE ORDER:
 *  ───────────────────────────────────────────────────
 *  01_two_sum.cpp              → Lookup pattern       🟢 Easy
 *  02_contains_duplicate.cpp   → Existence pattern    🟢 Easy
 *  03_valid_anagram.cpp        → Frequency pattern    🟢 Easy
 *  04_group_anagrams.cpp       → HashMap + Sort key   🟡 Medium
 *  05_subarray_sum_equals_k.cpp→ Prefix Sum + HashMap 🟡 Medium
 * ============================================================
 */

#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <string>
using namespace std;

// ─────────────────────────────────────────────────────
// TEMPLATE 1: FREQUENCY COUNTING
// ─────────────────────────────────────────────────────
void frequency_template(vector<int>& arr) {
    unordered_map<int, int> freq;

    // Count everything
    for (int x : arr) {
        freq[x]++;
    }

    // Use the counts
    for (auto& [val, count] : freq) {
        cout << val << " appears " << count << " times" << endl;
    }
}

// ─────────────────────────────────────────────────────
// TEMPLATE 2: COMPLEMENT LOOKUP (Two Sum style)
// ─────────────────────────────────────────────────────
// "For each element, have I SEEN my partner before?"
void lookup_template(vector<int>& arr, int target) {
    unordered_map<int, int> seen;   // value → index

    for (int i = 0; i < arr.size(); i++) {
        int complement = target - arr[i];

        if (seen.count(complement)) {
            cout << "Found pair at indices " << seen[complement] << ", " << i << endl;
            return;
        }

        seen[arr[i]] = i;   // remember this number
    }
}

// ─────────────────────────────────────────────────────
// TEMPLATE 3: PREFIX SUM
// ─────────────────────────────────────────────────────
// Pre-compute running totals → answer range queries in O(1)
void prefix_sum_template(vector<int>& arr) {
    int n = arr.size();
    vector<int> prefix(n + 1, 0);

    // Build prefix: prefix[i] = sum of arr[0..i-1]
    for (int i = 0; i < n; i++) {
        prefix[i + 1] = prefix[i] + arr[i];
    }

    // Query: sum from index L to R (inclusive)
    int L = 1, R = 3;
    int rangeSum = prefix[R + 1] - prefix[L];
    cout << "Sum from " << L << " to " << R << " = " << rangeSum << endl;
}

int main() {
    vector<int> arr = {2, 4, 1, 3, 5};

    cout << "=== Frequency Counting ===" << endl;
    frequency_template(arr);

    cout << "\n=== Complement Lookup (target=6) ===" << endl;
    lookup_template(arr, 6);

    cout << "\n=== Prefix Sum ===" << endl;
    prefix_sum_template(arr);

    return 0;
}
