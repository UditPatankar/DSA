#include <bits/stdc++.h>
using namespace std;

/*
 * Problem: Minimize Max Distance to Gas Station
 * -----------------------------------------------------------------------------
 * Given a sorted array 'stations' of size 'n' representing positions on the
 * X-axis, place 'k' new stations (at integer or non-integer positions) to
 * minimize the maximum distance between any two adjacent stations.
 *
 * Approach: Greedy + Max Heap (Priority Queue)
 * Time Complexity:  O(n log n + k log n)
 * Space Complexity: O(n)
 */

long double minMaxDistance(const vector<int> &stations, int k) {
    int n = static_cast<int>(stations.size());
    if (n < 2 || k <= 0) {
        return 0.0L;
    }

    // Tracks how many new stations are placed inside each gap [i, i + 1]
    vector<int> placedInGap(n - 1, 0);

    // Max-heap stores {current_largest_segment_length, gap_index}
    priority_queue<pair<long double, int>> pq;

    for (int i = 0; i < n - 1; i++) {
        long double gapLen = static_cast<long double>(stations[i + 1] - stations[i]);
        pq.push({gapLen, i});
    }

    // Place each of the k stations into the gap that currently has the largest piece
    for (int step = 0; step < k; step++) {
        auto [currentMaxLen, gapIdx] = pq.top();
        pq.pop();

        placedInGap[gapIdx]++;

        long double totalGapLen = static_cast<long double>(stations[gapIdx + 1] - stations[gapIdx]);
        long double newSegmentLen = totalGapLen / static_cast<long double>(placedInGap[gapIdx] + 1);

        pq.push({newSegmentLen, gapIdx});
    }

    return pq.top().first;
}

int main() {
    vector<int> gasStations = {1, 13, 17, 23};
    int k = 5;

    long double ans = minMaxDistance(gasStations, k);
    cout << fixed << setprecision(6) << ans << endl;

    return 0;
}