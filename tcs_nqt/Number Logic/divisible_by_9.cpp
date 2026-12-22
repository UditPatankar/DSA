#include <bits/stdc++.h>
using namespace std;
/* 
Given a string s representing a non-negative integer in decimal form, process its digits directly from the string. Return true if the represented integer is divisible by 9 and false otherwise.
*/

bool checkDivisibility(const string& num) {
   int sum = 0;
   for (char ch : num) {
      sum += (ch - '0');
   }
   return sum % 9 == 0;
}

int main() {
   string num;
   cin >> num;
   cout << boolalpha << checkDivisibility(num) << endl;
   return 0;
}