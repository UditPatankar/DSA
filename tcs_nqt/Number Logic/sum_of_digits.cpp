#include <bits/stdc++.h>
using namespace std;
/* 
Given an integer n, return the sum of all digits present in the number using recursion.
The negative sign, if present, is not considered a digit.
*/

int sumOfDigits(long long num) {
   num = abs(num); // remove negative
   if (num == 0) return 0; // base case
   return (num % 10) + sumOfDigits(num/10);  // hypothesis
}

int main() {
   long long num;
   cin >> num;
   cout << sumOfDigits(num) << endl;
   return 0;
}