// ============================================================================
// PROBLEM EXPLANATION & LOGIC (IN PLAIN ENGLISH)
// ============================================================================
//
// 1. WHAT IS THE QUESTION ACTUALLY ASKING?
//    - You have N people and R seats.
//    - You need to count how many unique "seating blueprints" can be made
//      where ALL R seats are filled, and every seat has a DIFFERENT person.
//    - Yes, if N > R, some people are left standing in each blueprint. That's
//      expected! You don't need everyone to get a turn—just count all possible
//      valid snapshots/blueprints.
//    - Order matters: [Person A, Person B] is a different blueprint from [Person B, Person A].
//
// 2. EDGE CASE (R > N):
//    - If there are more seats than people (e.g., 3 people, 5 seats), it is
//      impossible to fill every seat with a different person -> Answer is 0.
//
// 3. WHY WE MULTIPLY: N * (N - 1) * (N - 2) ... (R times)
//    - Suppose N = 5 people (A, B, C, D, E) and R = 3 seats: [ _ , _ , _ ]
//    - Seat 1 has 5 choices -> 5 starting branches: [A,_,_], [B,_,_], etc.
//    - Seat 2 has 4 choices left (1 person is already seated). Each of the 5
//      branches splits into 4 paths -> 5 * 4 = 20 partial blueprints.
//    - Seat 3 has 3 choices left (2 people are already seated). Each of the 20
//      paths splits into 3 final paths -> 20 * 3 = 60 total blueprints.
//    - Because each seat choice branches out previous possibilities, we multiply
//      available choices R times.
//
// 4. WHY MODULO 10^9 + 7 (1,000,000,007)?
//    - Multiplying big numbers creates massive answers (hundreds of digits) that
//      burst C++ variables (overflow) and turn into broken negative numbers.
//    - Modulo (%) is like a giant clock with 1,000,000,007 hours. Whenever a
//      number gets too big, it wraps around the clock (keeps the remainder).
//    - We wrap around the clock AFTER EVERY MULTIPLICATION (not at the end),
//      which gives the exact same remainder while keeping our number small.
//
// 5. WHY (total * (people_left % MOD)) % MOD NEVER OVERFLOWS `long long`:
//    - A `long long` box holds up to ~9.22 * 10^18 (19 digits, starts with 9).
//    - Iteration 1: `total` is 1. Multiplying `1 * people_left` never makes
//      the input bigger, so it cannot overflow. Then `% MOD` shrinks it under 10^9.
//    - All later iterations: Both `total` and `(people_left % MOD)` are strictly
//      <= 1,000,000,006.
//    - Worst-case multiplication: 1,000,000,006 * 1,000,000,006 = ~1.00 * 10^18
//      (starts with 1), which is 9x smaller than `long long`'s limit (~9.22 * 10^18).
//    - Then `% MOD` immediately shrinks it back under 10^9 for the next step.
// ============================================================================
#include <bits/stdc++.h>
using namespace std;

long long getPermutation(long long N, long long R) {
   // N - no. of persons
   // R - no. of seats 
   // total blueprints of seating arrangements - N * (N-1) * (N-2) ..... (R times)

   // EDGE CASE -
   if (R > N) return 0; // seats are more than people, cannot fill all the seats

   long long total_bp = 1; 
   long long people_left = N;
   long long mod = 1e9 + 7;
   
   for (long long seats = 1; seats <= R; seats++) {
      total_bp = (total_bp * (people_left % mod)) % mod;
      
      people_left--; // N -> N-1 -> N-2 ..... R times
   }
   return total_bp;
}

int main() {
   long long N = 0, R = 0;
   cin >> N >> R;
   cout << getPermutation(N, R) << endl;
   return 0;
}