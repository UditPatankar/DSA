#include <bits/stdc++.h>
using namespace std;

/*
Problem:
Search for 'target' in a matrix where:
1. Every row is sorted from small to big (left to right).
2. Every column is sorted from small to big (top to bottom).
*/

// APPROACH - Start from top-right corner and move left or down step by step
// Time Complexity: O(rows + cols) - at most we move down 'rows' times and left 'cols' times
// Space Complexity: O(1) - no extra list or memory used
bool searchMatrix(const vector<vector<int>> &a, int &target) {
   // Safely return false if the matrix is empty
   if (a.empty() || a[0].empty()) return false;

   int rows = a.size();      // total number of rows
   int cols = a[0].size();   // total number of columns

   // Start at top-right corner: left side has smaller numbers, down side has bigger numbers
   int r = 0, c = cols - 1;

   // Keep moving while inside valid row and column limits
   while (r < rows && c >= 0) {
      int currEl = a[r][c];

      // Target found
      if (currEl == target) return true;

      // Current value is bigger than target, so move left to get smaller numbers
      if (currEl > target) c--;
      // Current value is smaller than target, so move down to get bigger numbers
      else r++;
   }

   // Target not found
   return false;
}

int main() {
   vector<vector<int>> matrix = {
      {1, 4, 7, 11, 15},
      {2, 5, 8, 12, 19},
      {3, 6, 9, 16, 22},
      {10, 13, 14, 17, 24},
      {18, 21, 23, 26, 30}
   };
   int target = 5;

   int ans = searchMatrix(matrix, target);
   if (ans == true) cout << "Target found." << endl;
   else cout << "Target not found!" << endl;

   return 0;
}