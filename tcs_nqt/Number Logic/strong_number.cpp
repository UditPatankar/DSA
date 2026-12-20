#include <bits/stdc++.h>
using namespace std;

/* 
Given a positive integer N, call it a Strong Number if the sum of the factorials of its decimal digits equals N.
Return "Yes" if N is a Strong Number and "No" otherwise.
*/

// helper for factorial
long long fact(int n) {
   if (n <= 1) return 1;
   return fact(n-1) * n;
}

string checkStrong(int num) {
   if (num <= 0) return "No";

   int temp = num;
   int sum = 0;

   while (temp > 0) {
      int d = temp % 10;
      temp /= 10;
      sum += fact(d);
   }
   return sum == num ? "Yes" : "No";
} 

int main() {
   int n1, n2;
   cin >> n1;  // 40585
   cout << checkStrong(n1) << endl;
   return 0;
}