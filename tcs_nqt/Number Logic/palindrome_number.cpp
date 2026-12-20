#include <bits/stdc++.h>
using namespace std;

/* 
You are given an integer n. You need to check whether the number is a palindrome number or not. 
Return true if it's a palindrome number, otherwise return false.
A palindrome number is a number which reads the same both left to right and right to left.
*/

bool checkPal(int num) {
   if (num < 0) return false;

   int original = num;  // save original num, to check at the end
   long long rev = 0;   // for reverse of num

   while(num != 0) {
      int rem = num % 10;  // get the last digit
      rev = rev * 10 + rem;   // update the reverse
      num /= 10; // update the num
   }
   return rev == original;
}

int main() {
   cout << checkPal(123421) << endl;
   cout << checkPal(123321) << endl;
   return 0;
}