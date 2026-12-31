#include <bits/stdc++.h>
using namespace std;

/* 
Given two integers a and b, find their GCD using the Euclidean Algorithm. The GCD of two numbers is the largest positive integer that divides both numbers exactly.
*/

int getGCD(int a, int b) {
   if (a == 0 && b == 0) return 0;

   while (b != 0) {
      int temp = b; // store the current divisor (smaller)
      b = a % b;  // update the new divisor as reminder
      a = temp;  // update the new dividend as old divisor
   }
   
   return a;
}

int main() {
   int num1 = 0, num2 = 0;
   cin >> num1 >> num2;
   cout << getGCD(num1, num2) << endl;
   return 0;
}