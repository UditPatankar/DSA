#include <bits/stdc++.h>
using namespace std;
/* 
Given a positive integer N, find and return the total count of its divisors.
A divisor is any positive integer that divides N completely, leaving a remainder of 0.
*/
int getCount(int num) {
   int count = 0;
   for (long long i = 1; i*i <= num; i++) {
      if (num % i == 0) {
         count++; // count the divisor
         if (i != num/i) {
            count++; // count the quotient, but ignore perfect square root - 6x6
         }
      }
   }
   return count;
}

int main() {
   int num = 0;
   cin >> num;
   cout << getCount(num) << endl;
   return 0;
}