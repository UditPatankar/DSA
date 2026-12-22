#include <bits/stdc++.h>
using namespace std;
/* 
Given an integer N. Return the integer formed by replacing every digit 0 with 1 in the decimal representation of N.
*/

long long replaceZeroWithOne(long long num) {
   string s = to_string(num);
   for (char &ch : s) {
      if (ch == '0') ch = '1';
   }
   return stoll(s);
}

int main() {
   long long n;
   cin >> n;
   cout << replaceZeroWithOne(n) << endl;
   return 0;
}