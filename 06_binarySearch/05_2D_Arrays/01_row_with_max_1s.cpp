#include <bits/stdc++.h>
using namespace std;

/*
 * Problem: Row with Maximum 1s
 *
 * Notes:
 * - Each row has only 0s and 1s, sorted in ascending order (0s first, then 1s).
 * - Return the smallest row index with the highest count of 1s, or -1 if no 1 exists.
 * - cntMax starts at 0 and index at -1: if no row has count > 0, answer stays -1.
 * - Strict '>' when updating cntMax keeps the smaller index on ties.
 */

// # 1. BRUTE FORCE
// Notes:
// - Loop through every row and sum its values to get the count of 1s.
// - Time: O(n * m) | Space: O(1)
int findRowBrute(vector<vector<int>> &a) {
    int n = (int)a.size();
    if (n == 0) return -1;

    int index = -1;
    int cntMax = 0;

    for (int i = 0; i < n; i++) {
        int currCnt = 0;
        int cols = (int)a[i].size();

        // Sum all entries in row i to count 1s
        for (int j = 0; j < cols; j++) {
            currCnt += a[i][j];
        }

        // Strict '>' keeps the earlier (smaller) row index on ties
        if (currCnt > cntMax) {
            cntMax = currCnt;
            index = i;
        }
    }

    return index;
}

// # 2. OPTIMAL (Binary Search per Row)
// Notes:
// - Find the first '1' in a sorted row using binary search instead of scanning every cell.
// - Number of 1s in row = row length - firstOneIndex (0 if no '1' exists).
// - Time: O(n * log(m)) | Space: O(1)
int countOnes(vector<int> &r) {
    int low = 0;
    int high = (int)r.size() - 1;

    while (low <= high) {
        int mid = low + ((high - low) / 2);

        if (r[mid] == 1) {
            // Possible first '1'; move left to check for an earlier '1'
            high = mid - 1;
        } else {
            // '0' at mid; move right toward '1's
            low = mid + 1;
        }
    }

    // 'low' points to first '1', or r.size() if no '1' is present
    return (int)r.size() - low;
}

int findRowOptimal(vector<vector<int>> &a) {
    int n = (int)a.size();
    if (n == 0) return -1;

    int index = -1;
    int cntMax = 0;

    for (int i = 0; i < n; i++) {
        int currCnt = countOnes(a[i]);

        // Strict '>' keeps the smaller index on ties
        if (currCnt > cntMax) {
            cntMax = currCnt;
            index = i;
        }
    }

    return index;
}

int main() {
    vector<vector<int>> a = {
        {0, 0, 1, 1, 1},
        {0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1},
        {0, 0, 0, 0, 0},
        {0, 1, 1, 1, 1}
    };

    cout << "Brute force ans: " << findRowBrute(a) << endl;
    cout << "Optimal ans:     " << findRowOptimal(a) << endl;

    return 0;
}