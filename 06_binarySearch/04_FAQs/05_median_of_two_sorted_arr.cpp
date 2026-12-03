#include <bits/stdc++.h>
using namespace std;

/* 
Given two sorted arrays nums1 and nums2 of size m and n respectively, 
return the median of the two sorted arrays.
The overall run time complexity should be O(log (m+n)).
*/

// # BRUTE FORCE - 
/* double findMedian(vector<int> &nums1, vector<int> &nums2) {
   int n1 = nums1.size();
   int n2 = nums2.size();

   // merge the two sorted arrays
   vector<int> nums3;
   int l = 0, r = 0; 

   while(l < n1 && r < n2) {
      if (nums1[l] < nums2[r])
         nums3.push_back(nums1[l++]);
      else 
         nums3.push_back(nums2[r++]);
   }

   while(l < n1) {
      nums3.push_back(nums1[l++]);
   }
   while(r < n2) {
      nums3.push_back(nums2[r++]);
   }

   // now that we have the merged sorted array, we just need to find the median, 
   int n = nums3.size();
  
   // if size is even
   if (n % 2 == 0) 
      return (nums3[n/2] + nums3[n/2 - 1]) / 2.0;

   // if size is odd
   else 
      return nums3[n/2];
}
 */

// # SPACE OPTIMIZATION -
/* double findMedian(const vector<int> &nums1, const vector<int> &nums2) {
    int n1 = static_cast<int>(nums1.size());
    int n2 = static_cast<int>(nums2.size());
    int n = n1 + n2;

    if (n == 0) {
        return 0.0;
    }

    // Indices of the middle element(s) in the virtual merged sorted sequence
    int ind1 = n / 2;
    int ind2 = n / 2 - 1;
    int ind1el = -1;
    int ind2el = -1;

    int l = 0;   // Pointer for nums1
    int r = 0;   // Pointer for nums2
    int cnt = 0; // Current index in the virtual merged array

    // Helper to record needed median values and advance the virtual index
    auto pickElement = [&](int val) {
        if (cnt == ind1) ind1el = val;
        if (cnt == ind2) ind2el = val;
        cnt++;
    };

    // Compare elements from both arrays and advance the smaller one
    while (l < n1 && r < n2 && cnt <= ind1) {
        if (nums1[l] < nums2[r]) {
            pickElement(nums1[l++]);
        } else {
            pickElement(nums2[r++]);
        }
    }

    // Drain remaining elements from nums1 if needed
    while (l < n1 && cnt <= ind1) {
        pickElement(nums1[l++]);
    }

    // Drain remaining elements from nums2 if needed
    while (r < n2 && cnt <= ind1) {
        pickElement(nums2[r++]);
    }

    // Even total length -> average of the two middle elements
    if (n % 2 == 0) {
        return (static_cast<double>(ind1el) + static_cast<double>(ind2el)) / 2.0;
    }

    // Odd total length -> single middle element
    return static_cast<double>(ind1el);
} */

// OPTIMAL - log (min (n1, n2))
// *** fine got it so the whole essence of this problem is that we need to check how many elements from both arrays we can take on left half so that the final partition is sorted. And we can do this linearly by trying to pick linearly or by picking them binary way. 
double findMedian(const vector<int> &a, const  vector<int> &b) {
    // make a smaller, so bs runs on smaller array
    if (a.size() > b.size()) return findMedian(b, a);

    int n1 = a.size();
    int n2 = b.size();
    int total = n1 + n2;    // size of the hypothetical merged sorted array
    int leftHalf = (total + 1) / 2; // size of the left half of hypothetical array

    // binary search space = how many elements of 'a' go on left part (0 to n1)
    int low = 0;    // we can possibly take 0 elements from 'a', partition line will be before index 0
    int high = n1;  // and even we can take all the elements from 'a', after last index n1

    while(low <= high) {
        // note: the partition line will be just before the mid1 'index'
        int mid1 = (low + high) / 2; // no. of elements on left part of 'a'
        int mid2 = leftHalf - mid1; // no. of elements on left part of 'b'

        // evaluate the value of l1 l2 r1 and r2
        int l1 = (mid1 < 0) ? INT_MIN : a[mid1 - 1]; // if 0 elements of 'a' goes on left part -> no l1, so consider it as min
        int r1 = (mid1 > n1) ? INT_MAX : a[mid1];   // if all the elements of 'a' goes to left part -> no r1, so consider it as max
        int l2 = (mid2 < 0) ?  INT_MIN : b[mid2 - 1];   // same for b l2
        int r2 = (mid2 > n2) ? INT_MAX : b[mid2]; // same for b r2

        // if the partition is valid
        if (l1 < r2 && l2 < r1) {
            if (total % 2 == 0) return (max(l1, l2) + min(r1, r2)) / 2;
            else max(l1, l2);
        } 

        // for invalid partitions
        if (l1 > r2) high = mid1 - 1; // we took too many elements form 'a' -> move left
        else low = mid1 + 1; // we took very few elements from 'a' -> move right
    }
    return 0;
}

int main() {
   vector<int> nums1 = {1, 3, 4, 7, 10, 12};
   vector<int> nums2 = {2, 3, 6, 15};
   double ans = findMedian(nums1, nums2);
   cout << "median: " << ans << endl;
   return 0;
}