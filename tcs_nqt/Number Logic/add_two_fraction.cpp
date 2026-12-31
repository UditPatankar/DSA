#include <bits/stdc++.h>
using namespace std;

// Helper to get GCD
long long getGCD(long long a, long long b) {
   if (b == 0) return a;
   return getGCD(b, a % b);
}

string addFraction(string s1, string s2) {
   // Parse fraction 1
   long long num1 = 0, den1 = 0;
   sscanf(s1.c_str(), "%lld/%lld", &num1, &den1);

   // Parse fraction 2
   long long num2 = 0, den2 = 0;
   sscanf(s2.c_str(), "%lld/%lld", &num2, &den2);

   // find LCM of denominators
   long long lcm = (den1 / getGCD(den1, den2)) * den2;
   
   // new numerator -
   long long numerator = (num1 * (lcm / den1)) + (num2 * (lcm / den2));

   // simplify the final num & den
   long long gcd = getGCD(abs(numerator), lcm);

   // final simplifies fraction - numerator / lcm
   numerator = numerator / gcd;  
   lcm = lcm / gcd;

   return to_string(numerator) + "/" + to_string(lcm);
}

int main() {
   string s1 = "", s2 = "";
   cin >> s1 >> s2;
   cout << addFraction(s1, s2);
   return 0;
}