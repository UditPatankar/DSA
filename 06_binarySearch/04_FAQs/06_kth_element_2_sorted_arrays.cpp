#include <bits/stdc++.h>
using namespace std;

/*
Problem: Find the k-th element of two sorted arrays (1-indexed).

Idea in simple words:
- Draw a divider line in both arrays.
- Left part has exactly 'k' seats. We fill these seats from 'a' and 'b'.
- mid1 = seats taken by 'a'.  mid2 = k - mid1 = seats taken by 'b'.
- Binary search on mid1 only. mid2 is automatic.
- Split is correct when: l1 <= r2 and l2 <= r1.
- Then the k-th element = biggest element in the left part = max(l1, l2).
*/

int kthElement(vector<int> &a, vector<int> &b, int k) {

   // make 'a' the smaller array, so binary search runs on the smaller one
   // (don't forget to pass 'k' again here)
   if(a.size() > b.size()) return kthElement(b, a, k);

   int n1 = a.size();
   int n2 = b.size();

   // RANGE OF mid1 (how many seats 'a' can give):
   // 'b' cannot give more than n2, so 'a' must give at least (k - n2). Never below 0.
   // 'a' cannot give more than k (only k seats), and not more than it has (n1).
   int low = max(0, k - n2);
   int high = min(k, n1);

   while(low <= high) {
      int mid1 = (low + high) / 2;   // elements of 'a' before the line
      int mid2 = k - mid1;           // elements of 'b' before the line

      // l = element just BEFORE the line, r = element just AFTER the line
      // mid == 0 means nothing before the line -> INT_MIN (never disturbs the check)
      // mid == n  means nothing after the line  -> INT_MAX (never disturbs the check)
      int l1 = (mid1 == 0)  ? INT_MIN : a[mid1 - 1];
      int r1 = (mid1 == n1) ? INT_MAX : a[mid1];
      int l2 = (mid2 == 0)  ? INT_MIN : b[mid2 - 1];   // note: 'b' here, not 'a'
      int r2 = (mid2 == n2) ? INT_MAX : b[mid2];       // note: 'b' here, not 'a'

      // correct split: nothing on left side is bigger than anything on right side
      // use <= because equal values are allowed on both sides
      if(l1 <= r2 && l2 <= r1) {
         return max(l1, l2);   // k-th element = biggest element of the left part
      }
      else if(l1 > r2) {
         high = mid1 - 1;   // took too many from 'a', so take less
      }
      else {
         low = mid1 + 1;    // took too few from 'a', so take more
      }
   }

   return -1;   // will never reach here if k is between 1 and n1 + n2
}

int main() {
   vector<int> a = {2, 3, 6, 7, 9};
   vector<int> b = {1, 4, 8, 10};
   cout << kthElement(a, b, 5) << endl;   // 6

   vector<int> c = {1, 2, 3};
   vector<int> d = {4, 5, 6, 7};
   cout << kthElement(c, d, 5) << endl;   // 5

   vector<int> e = {2};
   vector<int> f = {2};
   cout << kthElement(e, f, 1) << endl;   // 2 (equal values case)

   return 0;
}