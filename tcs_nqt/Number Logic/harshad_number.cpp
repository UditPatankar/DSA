#include <bits/stdc++.h>
using namespace std;

/* 
Given a positive integer N, call it a Harshad (Niven) number if the sum of its decimal digits divides it evenly.
Return true if N is a Harshad number and false otherwise.
*/

bool checkHarshad(int num) {
   if (num <= 0) return false;

   int temp = num;
   int sum = 0;

   while (temp != 0) {
      sum += temp % 10;
      temp /= 10;
   }

   return (num % sum == 0);
}

int main() {
   int num;
   cin >> num;
   cout << (checkHarshad(num) ? "true" : "false") << endl;
   return 0;
}