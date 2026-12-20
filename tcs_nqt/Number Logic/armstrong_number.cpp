#include <bits/stdc++.h>
using namespace std;

/* 
Given an integer N, determine whether it is an Armstrong number or not. 
Return true if it is an Armstrong number, otherwise return false.
An Armstrong number, also known as a Narcissistic number, is a number that is equal to the sum of its own digits, 
where each digit is raised to the power of the total number of digits.
*/

bool checkArmstrong(int num) {
   if (num < 0) return false;
   if (num == 0) return true;

   // save the original & track the counts of digits
   int temp = num;
   int count = 0;
   while (temp > 0) {
      count++;
      temp /= 10;
   }
   
   // get the original again to perform check
   temp = num;
   long long sum = 0;

   while (temp > 0) {
      int digit = temp % 10;
      long long powerValue = 1;
      temp /= 10;

      for (int i = 1; i <= count; i++) {
         powerValue *= digit;
      }

      sum += powerValue;
   }

   return sum == num;
}

int main() {
   cout << checkArmstrong(153) << endl;
   cout << checkArmstrong(122) << endl;
   return 0;
}