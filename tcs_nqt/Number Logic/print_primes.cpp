#include <bits/stdc++.h>
using namespace std;
/* 
Given an integer n, list all prime numbers from 2 through n in ascending order. Include n if it is prime. A prime number is an integer greater than 1 with exactly two positive divisors, 1 and itself. The primeTillN function returns the list, and the driver prints it.
*/

bool isPrime(int num) {
   for (int i = 2; i*i <= num; i++) {
      if (num % i == 0) return false;
   }
   return true;
}

vector<int> primeTillN(int n) {
   vector<int> list;
   for (int i = 2; i <= n; i++) {
      if (isPrime(i)) list.push_back(i);
   }
   return list;
}

int main() {
   int n = 0;
   cin >> n;
   vector<int> list = primeTillN(n);
   for (auto i : list) cout << i << endl;
   return 0;
}