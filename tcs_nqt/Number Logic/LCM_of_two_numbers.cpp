#include <bits/stdc++.h>
using namespace std;
/* 
Given two positive integers n1 and n2, return their least common multiple (LCM), the smallest positive integer divisible by both numbers.
*/

long long getLCM(int n1, int n2) {
   int a = n1, b = n2;

   // find the GCD -
   while (b != 0) {
      int temp = b;
      b = a % b;
      a = temp;
   }

   // GCD is a
   // LCM = (n1 * n2) / GCD
   return (1LL * n1 / a) * n2;
}

int main() {
   int n1 = 0, n2 = 0;
   cin >> n1 >> n2;
   cout << getLCM(n1, n2) << endl;
   return 0;
}