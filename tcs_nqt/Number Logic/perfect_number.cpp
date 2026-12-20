#include <bits/stdc++.h>
using namespace std;

/* 
Given an integer N, determine whether it is a Perfect Number or not. Return true if it is a Perfect Number, otherwise return false.
A Perfect Number is a positive integer that is equal to the sum of its positive divisors, excluding the number itself.
*/

bool checkPerfect(long long num) {
   if (num <= 1) return false;

   long long sum = 1;   // to avoid adding num itself
   
   // loop till sqr root only, coz after that point all the divisors will repeat only
   for (long long i = 2; i*i <= num; i++) {
      if (num % i == 0) {
         sum += i;   // add the divisor as well as quotient, ex: 2 * 3 = 6 -> add 2 & 3 both.
         
         if (i != num/i) {
            sum += num/i;  // avoid adding sqr root twice, ex: 6 * 6 = 36, don't add 2nd 6 coz you already added 1st as divisor
         }
      }
   }

   return sum == num;
}

int main() {
   long long n;
   cin >> n;
   cout << (checkPerfect(n) ? "true" : "false");
   return 0;
}