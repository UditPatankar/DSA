#include <bits/stdc++.h>
using namespace std;

/*
Problem:
Given a 2D list of numbers where:
1. Every row is sorted from small to big.
2. The first number of a row is bigger than the last number of the previous row.
Check if 'target' is present in the matrix.
*/

// BETTER APPROACH - Check row by row and do binary search on each row
// Time Complexity: O(rows * log(cols)) - we check 'rows' rows, and in each row we cut search space in half each step
// Space Complexity: O(1) - only a few variables used, no extra list or memory
/* bool searchMatrix(const vector<vector<int>> &a, int &target) {
   // If matrix is empty, return false
   if (a.size() == 0) return false;

   int rows = a.size();      // total number of rows
   int cols = a[0].size();   // total number of columns

   // Loop through each row one by one
   for (int r = 0; r < rows; r++) {
      int low = 0;
      int high = cols - 1;

      // Binary search inside the current row 'r'
      while (low <= high) {
         // Find middle index safely without overflow
         int mid = low + ((high - low) / 2);
         int currValue = a[r][mid];

         // Found the target
         if (currValue == target) return true;

         // Target is bigger, so move to right half
         if (currValue < target) low = mid + 1;
         // Target is smaller, so move to left half
         else high = mid - 1;
      }
   }

   // Target was not found in any row
   return false;
} */

// OPTIMAL APPROACH - Treat the 2D matrix as one single sorted 1D list and do binary search
// Time Complexity: O(log(rows * cols)) - total items = rows * cols, and we cut search space in half each step
// Space Complexity: O(1) - only a few variables used, no extra list or memory
bool searchMatrix(const vector<vector<int>> &a, int &target) {
   // Safely return false if the matrix is empty
   if (a.empty() || a[0].empty()) return false;

   int rows = a.size();      // total number of rows
   int cols = a[0].size();   // total number of columns

   // Treat the 2D matrix as a virtual 1D sorted array from index 0 to (rows * cols - 1)
   int low = 0;
   int high = rows * cols - 1;

   while (low <= high) {
      // Middle index in the virtual 1D array
      int mid = low + ((high - low) / 2);

      // Convert 1D index 'mid' back into 2D row and column indices
      int r = mid / cols; // row number
      int c = mid % cols; // column number inside that row

      int currValue = a[r][c];

      // Target found
      if (currValue == target) return true;

      // Target is bigger, so search the right half
      if (currValue < target) low = mid + 1;
      // Target is smaller, so search the left half
      else high = mid - 1;
   }

   // Target not found in matrix
   return false;
}

int main() {
   vector<vector<int>> matrix = {
      {1, 3, 5, 7},
      {10, 11, 16, 20},
      {23, 30, 34, 60}
   };
   int target = 16;

   bool ans = searchMatrix(matrix, target);
   if (ans == true) cout << "Target found." << endl;
   else cout << "Target not found!" << endl;

   return 0;
}