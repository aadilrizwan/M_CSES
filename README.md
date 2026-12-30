# CSES Problem Set Solutions (C++17)

Complete, organized repository of C++17 solutions for the official [CSES Problem Set](https://cses.fi/problemset/list/) (400 problems across 18 sections).

## Summary

- **Total Problems:** 400
- **Completed:** 400
- **Remaining:** 0
- **Pre-existing Solutions Preserved:** 58 (including 6 bug-fixed files)
- **Newly Implemented Solutions:** 342

## Sections Overview

| # | Section | Folder | Completed | Total | Remaining |
|---:|---|---|---:|---:|---:|
| 1 | [Introductory Problems](#introductory-problems) | [`Introductory Prblm/`](./Introductory%20Prblm/) | 24 | 24 | 0 |
| 2 | [Sorting and Searching](#sorting-and-searching) | [`Sorting and Searching/`](./Sorting%20and%20Searching/) | 35 | 35 | 0 |
| 3 | [Dynamic Programming](#dynamic-programming) | [`DP/`](./DP/) | 23 | 23 | 0 |
| 4 | [Graph Algorithms](#graph-algorithms) | [`Graph Algo/`](./Graph%20Algo/) | 36 | 36 | 0 |
| 5 | [Range Queries](#range-queries) | [`Range Queries/`](./Range%20Queries/) | 25 | 25 | 0 |
| 6 | [Tree Algorithms](#tree-algorithms) | [`Tree Algo/`](./Tree%20Algo/) | 16 | 16 | 0 |
| 7 | [Mathematics](#mathematics) | [`Mathematics/`](./Mathematics/) | 37 | 37 | 0 |
| 8 | [String Algorithms](#string-algorithms) | [`String Algorithms/`](./String%20Algorithms/) | 21 | 21 | 0 |
| 9 | [Geometry](#geometry) | [`Geometry/`](./Geometry/) | 16 | 16 | 0 |
| 10 | [Advanced Techniques](#advanced-techniques) | [`Advanced Techniques/`](./Advanced%20Techniques/) | 25 | 25 | 0 |
| 11 | [Sliding Window Problems](#sliding-window-problems) | [`Sliding Window Problems/`](./Sliding%20Window%20Problems/) | 11 | 11 | 0 |
| 12 | [Interactive Problems](#interactive-problems) | [`Interactive Problems/`](./Interactive%20Problems/) | 6 | 6 | 0 |
| 13 | [Bitwise Operations](#bitwise-operations) | [`Bitwise Operations/`](./Bitwise%20Operations/) | 11 | 11 | 0 |
| 14 | [Construction Problems](#construction-problems) | [`Construction Problems/`](./Construction%20Problems/) | 8 | 8 | 0 |
| 15 | [Advanced Graph Problems](#advanced-graph-problems) | [`Advanced Graph Problems/`](./Advanced%20Graph%20Problems/) | 28 | 28 | 0 |
| 16 | [Counting Problems](#counting-problems) | [`Counting Problems/`](./Counting%20Problems/) | 18 | 18 | 0 |
| 17 | [Additional Problems I](#additional-problems-i) | [`Additional Problems I/`](./Additional%20Problems%20I/) | 30 | 30 | 0 |
| 18 | [Additional Problems II](#additional-problems-ii) | [`Additional Problems II/`](./Additional%20Problems%20II/) | 30 | 30 | 0 |

## Existing File Audit & Fixes

All 58 pre-existing non-empty `.cpp` files were preserved and compiled under `g++ -std=c++17 -O2`. The following real bugs were found and fixed:

| Problem | File | Issue Fixed |
|---|---|---|
| Subarray Sums I | [`Sorting and Searching/Subarray Sums I.cpp`](./Sorting%20and%20Searching/Subarray%20Sums%20I.cpp) | Out-of-bounds write (`VLL a(n)` accessed at `1..n`) fixed to `VLL a(n+1)`. |
| Exponentiation II | [`Mathematics/3.Exponentiation II.cpp`](./Mathematics/3.Exponentiation%20II.cpp) | `base %= mod` fixed to `base %= m` so calls with `m = mod - 1` reduce properly. |
| Divisor Analysis | [`Mathematics/7.Divisor Analysis.cpp`](./Mathematics/7.Divisor%20Analysis.cpp) | Added `+ mod` before `% mod` on `(exp(p, k+1) - 1)` and reduced `k*(k+1)/2` modulo `mod - 1`. |
| Distributing Apples | [`Mathematics/12.Distributing Apples.cpp`](./Mathematics/12.Distributing%20Apples.cpp) | Off-by-one loop bound `i <= maxval` fixed to `i < maxval`. |
| Christmas Party | [`Mathematics/13.Christmas.cpp`](./Mathematics/13.Christmas.cpp) | Out-of-bounds write to `D[2]` when `n == 1` fixed with early `n == 1` return. |
| Bracket Sequences II | [`Mathematics/15.Bracket Sequences II.cpp`](./Mathematics/15.Bracket%20Sequences%20II.cpp) | Previously ignored the prefix string `s` (computed Bracket Sequences I). Replaced with exact reflection-principle ballot formula. |

Minor notes on untouched existing files (kept intact per repository preferences):
- `Introductory Prblm/Missing Number.cpp`: allocates `x(n)` and loops `0..n-1` reading `n-1` inputs (relies on EOF leaving `x[n-1] == 0`).
- `Introductory Prblm/Apple Division.cpp`: initializes `ans = INT_MAX` (safe up to `2.1e9`; `LLONG_MAX` would be safer if constraints grew).
- `Mathematics/2.Exponentiation.cpp`: uses `base %= mod` instead of `base %= m` (works for `m == mod`).
- `Introductory Prblm/Grid_Path_Description.cpp`: includes horizontal/vertical split pruning; adding diagonal/dead-end pruning is optional for extra margin.

## Verification Notes

- All newly created `.cpp` files follow the required 5-line metadata header (`Problem`, `Problem Link`, `Approach`, `TC`, `SC`) and compile with `g++ -std=c++17 -O2 -Wall -Wextra` with 0 errors and 0 warnings.
- Non-interactive problems with unique outputs are tested directly against the official CSES sample test cases.
- Special-judge / multiple-valid-output problems (e.g., Construction Problems, Graph paths/cycles/matchings, 2-SAT, Knight's Tour, Subarray Sum Constraints, List of Sums, Coin Grid, Grid Puzzle I/II, Swap Round Sorting, Reversal Sorting, Same Sum Subsets, Two Stacks Sorting, Sum of Four Squares) are validated with custom output checkers.
- All 6 Interactive Problems are verified end-to-end against a local Python interactive judge enforcing CSES query limits.
- Solutions have not been submitted to the live CSES online judge from this environment.

## Problem Index

### Introductory Problems

Completed: **24 / 24** | Folder: [`Introductory Prblm/`](./Introductory%20Prblm/)

| # | ID | Problem | Solution | Status |
|---:|---:|---|---|---|
| 1 | 1068 | [Weird Algorithm](https://cses.fi/problemset/task/1068) | [`Weird Algorithm.cpp`](./Introductory%20Prblm/Weird%20Algorithm.cpp) | Existing (Compiled) |
| 2 | 1083 | [Missing Number](https://cses.fi/problemset/task/1083) | [`Missing Number.cpp`](./Introductory%20Prblm/Missing%20Number.cpp) | Existing (Compiled) |
| 3 | 1069 | [Repetitions](https://cses.fi/problemset/task/1069) | [`Repetitions.cpp`](./Introductory%20Prblm/Repetitions.cpp) | Existing (Compiled) |
| 4 | 1094 | [Increasing Array](https://cses.fi/problemset/task/1094) | [`Increasing Array.cpp`](./Introductory%20Prblm/Increasing%20Array.cpp) | Existing (Compiled) |
| 5 | 1070 | [Permutations](https://cses.fi/problemset/task/1070) | [`Permutations.cpp`](./Introductory%20Prblm/Permutations.cpp) | Existing (Compiled) |
| 6 | 1071 | [Number Spiral](https://cses.fi/problemset/task/1071) | [`Number Spiral.cpp`](./Introductory%20Prblm/Number%20Spiral.cpp) | Existing (Compiled) |
| 7 | 1072 | [Two Knights](https://cses.fi/problemset/task/1072) | [`Two Knights.cpp`](./Introductory%20Prblm/Two%20Knights.cpp) | Existing (Compiled) |
| 8 | 1092 | [Two Sets](https://cses.fi/problemset/task/1092) | [`Two_set.cpp`](./Introductory%20Prblm/Two_set.cpp) | Existing (Compiled) |
| 9 | 1617 | [Bit Strings](https://cses.fi/problemset/task/1617) | [`Bit Strings.cpp`](./Introductory%20Prblm/Bit%20Strings.cpp) | Existing (Compiled) |
| 10 | 1618 | [Trailing Zeros](https://cses.fi/problemset/task/1618) | [`Trailing_zeros.cpp`](./Introductory%20Prblm/Trailing_zeros.cpp) | Existing (Compiled) |
| 11 | 1754 | [Coin Piles](https://cses.fi/problemset/task/1754) | [`Coin_piles.cpp`](./Introductory%20Prblm/Coin_piles.cpp) | Existing (Compiled) |
| 12 | 1755 | [Palindrome Reorder](https://cses.fi/problemset/task/1755) | [`Palindrome_Reorder.cpp`](./Introductory%20Prblm/Palindrome_Reorder.cpp) | Existing (Compiled) |
| 13 | 2205 | [Gray Code](https://cses.fi/problemset/task/2205) | [`Gray_code.cpp`](./Introductory%20Prblm/Gray_code.cpp) | Existing (Compiled) |
| 14 | 2165 | [Tower of Hanoi](https://cses.fi/problemset/task/2165) | [`Tower of Hanoi.cpp`](./Introductory%20Prblm/Tower%20of%20Hanoi.cpp) | Existing (Compiled) |
| 15 | 1622 | [Creating Strings](https://cses.fi/problemset/task/1622) | [`Creating Strings.cpp`](./Introductory%20Prblm/Creating%20Strings.cpp) | Existing (Compiled) |
| 16 | 1623 | [Apple Division](https://cses.fi/problemset/task/1623) | [`Apple Division.cpp`](./Introductory%20Prblm/Apple%20Division.cpp) | Existing (Compiled) |
| 17 | 1624 | [Chessboard and Queens](https://cses.fi/problemset/task/1624) | [`Chessboard and Queens.cpp`](./Introductory%20Prblm/Chessboard%20and%20Queens.cpp) | Existing (Compiled) |
| 18 | 3399 | [Raab Game I](https://cses.fi/problemset/task/3399) | [`Raab Game I.cpp`](./Introductory%20Prblm/Raab%20Game%20I.cpp) | Existing (Compiled) |
| 19 | 3419 | [Mex Grid Construction](https://cses.fi/problemset/task/3419) | [`MEX_Grid_constructions.cpp`](./Introductory%20Prblm/MEX_Grid_constructions.cpp) | Existing (Compiled) |
| 20 | 3217 | [Knight Moves Grid](https://cses.fi/problemset/task/3217) | [`Knight_Moves_Grid.cpp`](./Introductory%20Prblm/Knight_Moves_Grid.cpp) | Existing (Compiled) |
| 21 | 3311 | [Grid Coloring I](https://cses.fi/problemset/task/3311) | [`Grid_Coloring_I.cpp`](./Introductory%20Prblm/Grid_Coloring_I.cpp) | Existing (Compiled) |
| 22 | 2431 | [Digit Queries](https://cses.fi/problemset/task/2431) | [`Digit_Queries.cpp`](./Introductory%20Prblm/Digit_Queries.cpp) | Existing (Compiled) |
| 23 | 1743 | [String Reorder](https://cses.fi/problemset/task/1743) | [`String_Reorder.cpp`](./Introductory%20Prblm/String_Reorder.cpp) | Existing (Compiled) |
| 24 | 1625 | [Grid Path Description](https://cses.fi/problemset/task/1625) | [`Grid_Path_Description.cpp`](./Introductory%20Prblm/Grid_Path_Description.cpp) | Existing (Compiled) |

### Sorting and Searching

Completed: **35 / 35** | Folder: [`Sorting and Searching/`](./Sorting%20and%20Searching/)

| # | ID | Problem | Solution | Status |
|---:|---:|---|---|---|
| 1 | 1621 | [Distinct Numbers](https://cses.fi/problemset/task/1621) | [`Distinct Numbers.cpp`](./Sorting%20and%20Searching/Distinct%20Numbers.cpp) | Existing (Compiled) |
| 2 | 1084 | [Apartments](https://cses.fi/problemset/task/1084) | [`Apartments.cpp`](./Sorting%20and%20Searching/Apartments.cpp) | Existing (Compiled) |
| 3 | 1090 | [Ferris Wheel](https://cses.fi/problemset/task/1090) | [`Ferris wheel.cpp`](./Sorting%20and%20Searching/Ferris%20wheel.cpp) | Existing (Compiled) |
| 4 | 1091 | [Concert Tickets](https://cses.fi/problemset/task/1091) | [`Concert Tickets.cpp`](./Sorting%20and%20Searching/Concert%20Tickets.cpp) | Existing (Compiled) |
| 5 | 1619 | [Restaurant Customers](https://cses.fi/problemset/task/1619) | [`Restaurant Customers.cpp`](./Sorting%20and%20Searching/Restaurant%20Customers.cpp) | Verified |
| 6 | 1629 | [Movie Festival](https://cses.fi/problemset/task/1629) | [`Movie Festival.cpp`](./Sorting%20and%20Searching/Movie%20Festival.cpp) | Existing (Compiled) |
| 7 | 1640 | [Sum of Two Values](https://cses.fi/problemset/task/1640) | [`Sum of Two Values.cpp`](./Sorting%20and%20Searching/Sum%20of%20Two%20Values.cpp) | Verified |
| 8 | 1643 | [Maximum Subarray Sum](https://cses.fi/problemset/task/1643) | [`Maximum Subarrays Sum.cpp`](./Sorting%20and%20Searching/Maximum%20Subarrays%20Sum.cpp) | Existing (Compiled) |
| 9 | 1074 | [Stick Lengths](https://cses.fi/problemset/task/1074) | [`Stick Lengths.cpp`](./Sorting%20and%20Searching/Stick%20Lengths.cpp) | Existing (Compiled) |
| 10 | 2183 | [Missing Coin Sum](https://cses.fi/problemset/task/2183) | [`Missing Coin Sum.cpp`](./Sorting%20and%20Searching/Missing%20Coin%20Sum.cpp) | Verified |
| 11 | 2216 | [Collecting Numbers](https://cses.fi/problemset/task/2216) | [`Collecting Numbers.cpp`](./Sorting%20and%20Searching/Collecting%20Numbers.cpp) | Verified |
| 12 | 2217 | [Collecting Numbers II](https://cses.fi/problemset/task/2217) | [`Collecting Numbers II.cpp`](./Sorting%20and%20Searching/Collecting%20Numbers%20II.cpp) | Verified |
| 13 | 1141 | [Playlist](https://cses.fi/problemset/task/1141) | [`Playlist.cpp`](./Sorting%20and%20Searching/Playlist.cpp) | Verified |
| 14 | 1073 | [Towers](https://cses.fi/problemset/task/1073) | [`Towers.cpp`](./Sorting%20and%20Searching/Towers.cpp) | Verified |
| 15 | 1163 | [Traffic Lights](https://cses.fi/problemset/task/1163) | [`Traffic Lights.cpp`](./Sorting%20and%20Searching/Traffic%20Lights.cpp) | Verified |
| 16 | 3420 | [Distinct Values Subarrays](https://cses.fi/problemset/task/3420) | [`Distinct Values Subarrays.cpp`](./Sorting%20and%20Searching/Distinct%20Values%20Subarrays.cpp) | Verified |
| 17 | 3421 | [Distinct Values Subsequences](https://cses.fi/problemset/task/3421) | [`Distinct Values Subsequences.cpp`](./Sorting%20and%20Searching/Distinct%20Values%20Subsequences.cpp) | Verified |
| 18 | 2162 | [Josephus Problem I](https://cses.fi/problemset/task/2162) | [`Josephus Problem I.cpp`](./Sorting%20and%20Searching/Josephus%20Problem%20I.cpp) | Verified |
| 19 | 2163 | [Josephus Problem II](https://cses.fi/problemset/task/2163) | [`Josephus Problem II.cpp`](./Sorting%20and%20Searching/Josephus%20Problem%20II.cpp) | Verified |
| 20 | 2168 | [Nested Ranges Check](https://cses.fi/problemset/task/2168) | [`Nested Ranges Check.cpp`](./Sorting%20and%20Searching/Nested%20Ranges%20Check.cpp) | Verified |
| 21 | 2169 | [Nested Ranges Count](https://cses.fi/problemset/task/2169) | [`Nested Ranges Count.cpp`](./Sorting%20and%20Searching/Nested%20Ranges%20Count.cpp) | Verified |
| 22 | 1164 | [Room Allocation](https://cses.fi/problemset/task/1164) | [`Room Allocation.cpp`](./Sorting%20and%20Searching/Room%20Allocation.cpp) | Verified |
| 23 | 1620 | [Factory Machines](https://cses.fi/problemset/task/1620) | [`Factory Machines.cpp`](./Sorting%20and%20Searching/Factory%20Machines.cpp) | Existing (Compiled) |
| 24 | 1630 | [Tasks and Deadlines](https://cses.fi/problemset/task/1630) | [`Tasks and Deadlines.cpp`](./Sorting%20and%20Searching/Tasks%20and%20Deadlines.cpp) | Verified |
| 25 | 1631 | [Reading Books](https://cses.fi/problemset/task/1631) | [`Reading Books.cpp`](./Sorting%20and%20Searching/Reading%20Books.cpp) | Verified |
| 26 | 1641 | [Sum of Three Values](https://cses.fi/problemset/task/1641) | [`Sum of Three Values.cpp`](./Sorting%20and%20Searching/Sum%20of%20Three%20Values.cpp) | Verified |
| 27 | 1642 | [Sum of Four Values](https://cses.fi/problemset/task/1642) | [`Sum of Four Values.cpp`](./Sorting%20and%20Searching/Sum%20of%20Four%20Values.cpp) | Verified |
| 28 | 1645 | [Nearest Smaller Values](https://cses.fi/problemset/task/1645) | [`Nearest Smaller Values.cpp`](./Sorting%20and%20Searching/Nearest%20Smaller%20Values.cpp) | Verified |
| 29 | 1660 | [Subarray Sums I](https://cses.fi/problemset/task/1660) | [`Subarray Sums I.cpp`](./Sorting%20and%20Searching/Subarray%20Sums%20I.cpp) | Fixed & Verified |
| 30 | 1661 | [Subarray Sums II](https://cses.fi/problemset/task/1661) | [`Subarray Sums II.cpp`](./Sorting%20and%20Searching/Subarray%20Sums%20II.cpp) | Existing (Compiled) |
| 31 | 1662 | [Subarray Divisibility](https://cses.fi/problemset/task/1662) | [`Subarray Divisibility.cpp`](./Sorting%20and%20Searching/Subarray%20Divisibility.cpp) | Existing (Compiled) |
| 32 | 2428 | [Distinct Values Subarrays II](https://cses.fi/problemset/task/2428) | [`Distinct Values Subarrays II.cpp`](./Sorting%20and%20Searching/Distinct%20Values%20Subarrays%20II.cpp) | Verified |
| 33 | 1085 | [Array Division](https://cses.fi/problemset/task/1085) | [`Array Division.cpp`](./Sorting%20and%20Searching/Array%20Division.cpp) | Verified |
| 34 | 1632 | [Movie Festival II](https://cses.fi/problemset/task/1632) | [`Movie Festival II.cpp`](./Sorting%20and%20Searching/Movie%20Festival%20II.cpp) | Verified |
| 35 | 1644 | [Maximum Subarray Sum II](https://cses.fi/problemset/task/1644) | [`Maximum Subarray Sum II.cpp`](./Sorting%20and%20Searching/Maximum%20Subarray%20Sum%20II.cpp) | Verified |

### Dynamic Programming

Completed: **23 / 23** | Folder: [`DP/`](./DP/)

| # | ID | Problem | Solution | Status |
|---:|---:|---|---|---|
| 1 | 1633 | [Dice Combinations](https://cses.fi/problemset/task/1633) | [`Dice Combinations.cpp`](./DP/Dice%20Combinations.cpp) | Existing (Compiled) |
| 2 | 1634 | [Minimizing Coins](https://cses.fi/problemset/task/1634) | [`Minimizing Coins.cpp`](./DP/Minimizing%20Coins.cpp) | Existing (Compiled) |
| 3 | 1635 | [Coin Combinations I](https://cses.fi/problemset/task/1635) | [`Coin Combinations I.cpp`](./DP/Coin%20Combinations%20I.cpp) | Existing (Compiled) |
| 4 | 1636 | [Coin Combinations II](https://cses.fi/problemset/task/1636) | [`Coin Combinations II.cpp`](./DP/Coin%20Combinations%20II.cpp) | Existing (Compiled) |
| 5 | 1637 | [Removing Digits](https://cses.fi/problemset/task/1637) | [`Removing Digits.cpp`](./DP/Removing%20Digits.cpp) | Existing (Compiled) |
| 6 | 1638 | [Grid Paths I](https://cses.fi/problemset/task/1638) | [`Grid Paths.cpp`](./DP/Grid%20Paths.cpp) | Existing (Compiled) |
| 7 | 1158 | [Book Shop](https://cses.fi/problemset/task/1158) | [`Book Shop.cpp`](./DP/Book%20Shop.cpp) | Existing (Compiled) |
| 8 | 1746 | [Array Description](https://cses.fi/problemset/task/1746) | [`Array Description.cpp`](./DP/Array%20Description.cpp) | Verified |
| 9 | 2413 | [Counting Towers](https://cses.fi/problemset/task/2413) | [`Counting Towers.cpp`](./DP/Counting%20Towers.cpp) | Verified |
| 10 | 1639 | [Edit Distance](https://cses.fi/problemset/task/1639) | [`Edit Distance.cpp`](./DP/Edit%20Distance.cpp) | Existing (Compiled) |
| 11 | 3403 | [Longest Common Subsequence](https://cses.fi/problemset/task/3403) | [`Longest Common Subsequence.cpp`](./DP/Longest%20Common%20Subsequence.cpp) | Verified |
| 12 | 1744 | [Rectangle Cutting](https://cses.fi/problemset/task/1744) | [`Rectangle Cutting.cpp`](./DP/Rectangle%20Cutting.cpp) | Verified |
| 13 | 3359 | [Minimal Grid Path](https://cses.fi/problemset/task/3359) | [`Minimal Grid Path.cpp`](./DP/Minimal%20Grid%20Path.cpp) | Verified |
| 14 | 1745 | [Money Sums](https://cses.fi/problemset/task/1745) | [`Money Sums.cpp`](./DP/Money%20Sums.cpp) | Verified |
| 15 | 1097 | [Removal Game](https://cses.fi/problemset/task/1097) | [`Removal Game.cpp`](./DP/Removal%20Game.cpp) | Verified |
| 16 | 1093 | [Two Sets II](https://cses.fi/problemset/task/1093) | [`Two Sets II.cpp`](./DP/Two%20Sets%20II.cpp) | Verified |
| 17 | 3314 | [Mountain Range](https://cses.fi/problemset/task/3314) | [`Mountain Range.cpp`](./DP/Mountain%20Range.cpp) | Verified |
| 18 | 1145 | [Increasing Subsequence](https://cses.fi/problemset/task/1145) | [`Increasing Subsequence.cpp`](./DP/Increasing%20Subsequence.cpp) | Verified |
| 19 | 1140 | [Projects](https://cses.fi/problemset/task/1140) | [`Projects.cpp`](./DP/Projects.cpp) | Verified |
| 20 | 1653 | [Elevator Rides](https://cses.fi/problemset/task/1653) | [`Elevator Rides.cpp`](./DP/Elevator%20Rides.cpp) | Verified |
| 21 | 2181 | [Counting Tilings](https://cses.fi/problemset/task/2181) | [`Counting Tilings.cpp`](./DP/Counting%20Tilings.cpp) | Verified |
| 22 | 2220 | [Counting Numbers](https://cses.fi/problemset/task/2220) | [`Counting Numbers.cpp`](./DP/Counting%20Numbers.cpp) | Verified |
| 23 | 1748 | [Increasing Subsequence II](https://cses.fi/problemset/task/1748) | [`Increasing Subsequence II.cpp`](./DP/Increasing%20Subsequence%20II.cpp) | Verified |

### Graph Algorithms

Completed: **36 / 36** | Folder: [`Graph Algo/`](./Graph%20Algo/)

| # | ID | Problem | Solution | Status |
|---:|---:|---|---|---|
| 1 | 1192 | [Counting Rooms](https://cses.fi/problemset/task/1192) | [`Counting Rooms.cpp`](./Graph%20Algo/Counting%20Rooms.cpp) | Verified |
| 2 | 1193 | [Labyrinth](https://cses.fi/problemset/task/1193) | [`Labyrinth.cpp`](./Graph%20Algo/Labyrinth.cpp) | Verified |
| 3 | 1666 | [Building Roads](https://cses.fi/problemset/task/1666) | [`Building Roads.cpp`](./Graph%20Algo/Building%20Roads.cpp) | Verified |
| 4 | 1667 | [Message Route](https://cses.fi/problemset/task/1667) | [`Message Route.cpp`](./Graph%20Algo/Message%20Route.cpp) | Verified |
| 5 | 1668 | [Building Teams](https://cses.fi/problemset/task/1668) | [`Building Teams.cpp`](./Graph%20Algo/Building%20Teams.cpp) | Verified |
| 6 | 1669 | [Round Trip](https://cses.fi/problemset/task/1669) | [`Round Trip.cpp`](./Graph%20Algo/Round%20Trip.cpp) | Verified |
| 7 | 1194 | [Monsters](https://cses.fi/problemset/task/1194) | [`Monsters.cpp`](./Graph%20Algo/Monsters.cpp) | Verified |
| 8 | 1671 | [Shortest Routes I](https://cses.fi/problemset/task/1671) | [`Shortest Routes I.cpp`](./Graph%20Algo/Shortest%20Routes%20I.cpp) | Verified |
| 9 | 1672 | [Shortest Routes II](https://cses.fi/problemset/task/1672) | [`Shortest Routes II.cpp`](./Graph%20Algo/Shortest%20Routes%20II.cpp) | Verified |
| 10 | 1673 | [High Score](https://cses.fi/problemset/task/1673) | [`High Score.cpp`](./Graph%20Algo/High%20Score.cpp) | Verified |
| 11 | 1195 | [Flight Discount](https://cses.fi/problemset/task/1195) | [`Flight Discount.cpp`](./Graph%20Algo/Flight%20Discount.cpp) | Verified |
| 12 | 1197 | [Cycle Finding](https://cses.fi/problemset/task/1197) | [`Cycle Finding.cpp`](./Graph%20Algo/Cycle%20Finding.cpp) | Verified |
| 13 | 1196 | [Flight Routes](https://cses.fi/problemset/task/1196) | [`Flight Routes.cpp`](./Graph%20Algo/Flight%20Routes.cpp) | Verified |
| 14 | 1678 | [Round Trip II](https://cses.fi/problemset/task/1678) | [`Round Trip II.cpp`](./Graph%20Algo/Round%20Trip%20II.cpp) | Verified |
| 15 | 1679 | [Course Schedule](https://cses.fi/problemset/task/1679) | [`Course schedule.cpp`](./Graph%20Algo/Course%20schedule.cpp) | Verified |
| 16 | 1680 | [Longest Flight Route](https://cses.fi/problemset/task/1680) | [`Longest Flight Route.cpp`](./Graph%20Algo/Longest%20Flight%20Route.cpp) | Verified |
| 17 | 1681 | [Game Routes](https://cses.fi/problemset/task/1681) | [`Game Routes.cpp`](./Graph%20Algo/Game%20Routes.cpp) | Verified |
| 18 | 1202 | [Investigation](https://cses.fi/problemset/task/1202) | [`Investigation.cpp`](./Graph%20Algo/Investigation.cpp) | Verified |
| 19 | 1750 | [Planets Queries I](https://cses.fi/problemset/task/1750) | [`Planets Queries I.cpp`](./Graph%20Algo/Planets%20Queries%20I.cpp) | Verified |
| 20 | 1160 | [Planets Queries II](https://cses.fi/problemset/task/1160) | [`Planets Queries II.cpp`](./Graph%20Algo/Planets%20Queries%20II.cpp) | Verified |
| 21 | 1751 | [Planets Cycles](https://cses.fi/problemset/task/1751) | [`Planets Cycles.cpp`](./Graph%20Algo/Planets%20Cycles.cpp) | Verified |
| 22 | 1675 | [Road Reparation](https://cses.fi/problemset/task/1675) | [`Road Reparation.cpp`](./Graph%20Algo/Road%20Reparation.cpp) | Verified |
| 23 | 1676 | [Road Construction](https://cses.fi/problemset/task/1676) | [`Road Construction.cpp`](./Graph%20Algo/Road%20Construction.cpp) | Verified |
| 24 | 1682 | [Flight Routes Check](https://cses.fi/problemset/task/1682) | [`Flight Routes Check.cpp`](./Graph%20Algo/Flight%20Routes%20Check.cpp) | Verified |
| 25 | 1683 | [Planets and Kingdoms](https://cses.fi/problemset/task/1683) | [`Planets and Kingdoms.cpp`](./Graph%20Algo/Planets%20and%20Kingdoms.cpp) | Verified |
| 26 | 1684 | [Giant Pizza](https://cses.fi/problemset/task/1684) | [`Giant Pizza.cpp`](./Graph%20Algo/Giant%20Pizza.cpp) | Verified |
| 27 | 1686 | [Coin Collector](https://cses.fi/problemset/task/1686) | [`Coin Collector.cpp`](./Graph%20Algo/Coin%20Collector.cpp) | Verified |
| 28 | 1691 | [Mail Delivery](https://cses.fi/problemset/task/1691) | [`Mail Delivery.cpp`](./Graph%20Algo/Mail%20Delivery.cpp) | Verified |
| 29 | 1692 | [De Bruijn Sequence](https://cses.fi/problemset/task/1692) | [`De Bruijn Sequence.cpp`](./Graph%20Algo/De%20Bruijn%20Sequence.cpp) | Verified |
| 30 | 1693 | [Teleporters Path](https://cses.fi/problemset/task/1693) | [`Teleporters Path.cpp`](./Graph%20Algo/Teleporters%20Path.cpp) | Verified |
| 31 | 1690 | [Hamiltonian Flights](https://cses.fi/problemset/task/1690) | [`Hamiltonian Flights.cpp`](./Graph%20Algo/Hamiltonian%20Flights.cpp) | Verified |
| 32 | 1689 | [Knight's Tour](https://cses.fi/problemset/task/1689) | [`Knight's Tour.cpp`](./Graph%20Algo/Knight%27s%20Tour.cpp) | Verified |
| 33 | 1694 | [Download Speed](https://cses.fi/problemset/task/1694) | [`Download Speed.cpp`](./Graph%20Algo/Download%20Speed.cpp) | Verified |
| 34 | 1695 | [Police Chase](https://cses.fi/problemset/task/1695) | [`Police Chase.cpp`](./Graph%20Algo/Police%20Chase.cpp) | Verified |
| 35 | 1696 | [School Dance](https://cses.fi/problemset/task/1696) | [`School Dance.cpp`](./Graph%20Algo/School%20Dance.cpp) | Verified |
| 36 | 1711 | [Distinct Routes](https://cses.fi/problemset/task/1711) | [`Distinct Routes.cpp`](./Graph%20Algo/Distinct%20Routes.cpp) | Verified |

### Range Queries

Completed: **25 / 25** | Folder: [`Range Queries/`](./Range%20Queries/)

| # | ID | Problem | Solution | Status |
|---:|---:|---|---|---|
| 1 | 1646 | [Static Range Sum Queries](https://cses.fi/problemset/task/1646) | [`Static Range Sum Queries.cpp`](./Range%20Queries/Static%20Range%20Sum%20Queries.cpp) | Verified |
| 2 | 1647 | [Static Range Minimum Queries](https://cses.fi/problemset/task/1647) | [`Static Range Minimum Queries.cpp`](./Range%20Queries/Static%20Range%20Minimum%20Queries.cpp) | Verified |
| 3 | 1648 | [Dynamic Range Sum Queries](https://cses.fi/problemset/task/1648) | [`Dynamic Range Sum Queries.cpp`](./Range%20Queries/Dynamic%20Range%20Sum%20Queries.cpp) | Verified |
| 4 | 1649 | [Dynamic Range Minimum Queries](https://cses.fi/problemset/task/1649) | [`Dynamic Range Minimum Queries.cpp`](./Range%20Queries/Dynamic%20Range%20Minimum%20Queries.cpp) | Verified |
| 5 | 1650 | [Range Xor Queries](https://cses.fi/problemset/task/1650) | [`Range Xor Queries.cpp`](./Range%20Queries/Range%20Xor%20Queries.cpp) | Verified |
| 6 | 1651 | [Range Update Queries](https://cses.fi/problemset/task/1651) | [`Range Update Queries.cpp`](./Range%20Queries/Range%20Update%20Queries.cpp) | Verified |
| 7 | 1652 | [Forest Queries](https://cses.fi/problemset/task/1652) | [`Forest Queries.cpp`](./Range%20Queries/Forest%20Queries.cpp) | Verified |
| 8 | 1143 | [Hotel Queries](https://cses.fi/problemset/task/1143) | [`Hotel Queries.cpp`](./Range%20Queries/Hotel%20Queries.cpp) | Verified |
| 9 | 1749 | [List Removals](https://cses.fi/problemset/task/1749) | [`List Removals.cpp`](./Range%20Queries/List%20Removals.cpp) | Verified |
| 10 | 1144 | [Salary Queries](https://cses.fi/problemset/task/1144) | [`Salary Queries.cpp`](./Range%20Queries/Salary%20Queries.cpp) | Verified |
| 11 | 2166 | [Prefix Sum Queries](https://cses.fi/problemset/task/2166) | [`Prefix Sum Queries.cpp`](./Range%20Queries/Prefix%20Sum%20Queries.cpp) | Verified |
| 12 | 2206 | [Pizzeria Queries](https://cses.fi/problemset/task/2206) | [`Pizzeria Queries.cpp`](./Range%20Queries/Pizzeria%20Queries.cpp) | Verified |
| 13 | 3304 | [Visible Buildings Queries](https://cses.fi/problemset/task/3304) | [`Visible Buildings Queries.cpp`](./Range%20Queries/Visible%20Buildings%20Queries.cpp) | Verified |
| 14 | 3163 | [Range Interval Queries](https://cses.fi/problemset/task/3163) | [`Range Interval Queries.cpp`](./Range%20Queries/Range%20Interval%20Queries.cpp) | Verified |
| 15 | 1190 | [Subarray Sum Queries](https://cses.fi/problemset/task/1190) | [`Subarray Sum Queries.cpp`](./Range%20Queries/Subarray%20Sum%20Queries.cpp) | Verified |
| 16 | 3226 | [Subarray Sum Queries II](https://cses.fi/problemset/task/3226) | [`Subarray Sum Queries II.cpp`](./Range%20Queries/Subarray%20Sum%20Queries%20II.cpp) | Verified |
| 17 | 1734 | [Distinct Values Queries](https://cses.fi/problemset/task/1734) | [`Distinct Values Queries.cpp`](./Range%20Queries/Distinct%20Values%20Queries.cpp) | Verified |
| 18 | 3356 | [Distinct Values Queries II](https://cses.fi/problemset/task/3356) | [`Distinct Values Queries II.cpp`](./Range%20Queries/Distinct%20Values%20Queries%20II.cpp) | Verified |
| 19 | 2416 | [Increasing Array Queries](https://cses.fi/problemset/task/2416) | [`Increasing Array Queries.cpp`](./Range%20Queries/Increasing%20Array%20Queries.cpp) | Verified |
| 20 | 1664 | [Movie Festival Queries](https://cses.fi/problemset/task/1664) | [`Movie Festival Queries.cpp`](./Range%20Queries/Movie%20Festival%20Queries.cpp) | Verified |
| 21 | 1739 | [Forest Queries II](https://cses.fi/problemset/task/1739) | [`Forest Queries II.cpp`](./Range%20Queries/Forest%20Queries%20II.cpp) | Verified |
| 22 | 1735 | [Range Updates and Sums](https://cses.fi/problemset/task/1735) | [`Range Updates and Sums.cpp`](./Range%20Queries/Range%20Updates%20and%20Sums.cpp) | Verified |
| 23 | 1736 | [Polynomial Queries](https://cses.fi/problemset/task/1736) | [`Polynomial Queries.cpp`](./Range%20Queries/Polynomial%20Queries.cpp) | Verified |
| 24 | 1737 | [Range Queries and Copies](https://cses.fi/problemset/task/1737) | [`Range Queries and Copies.cpp`](./Range%20Queries/Range%20Queries%20and%20Copies.cpp) | Verified |
| 25 | 2184 | [Missing Coin Sum Queries](https://cses.fi/problemset/task/2184) | [`Missing Coin Sum Queries.cpp`](./Range%20Queries/Missing%20Coin%20Sum%20Queries.cpp) | Verified |

### Tree Algorithms

Completed: **16 / 16** | Folder: [`Tree Algo/`](./Tree%20Algo/)

| # | ID | Problem | Solution | Status |
|---:|---:|---|---|---|
| 1 | 1674 | [Subordinates](https://cses.fi/problemset/task/1674) | [`Subordinates.cpp`](./Tree%20Algo/Subordinates.cpp) | Verified |
| 2 | 1130 | [Tree Matching](https://cses.fi/problemset/task/1130) | [`Tree Matching.cpp`](./Tree%20Algo/Tree%20Matching.cpp) | Verified |
| 3 | 1131 | [Tree Diameter](https://cses.fi/problemset/task/1131) | [`Tree Diameter.cpp`](./Tree%20Algo/Tree%20Diameter.cpp) | Verified |
| 4 | 1132 | [Tree Distances I](https://cses.fi/problemset/task/1132) | [`Tree Distances I.cpp`](./Tree%20Algo/Tree%20Distances%20I.cpp) | Verified |
| 5 | 1133 | [Tree Distances II](https://cses.fi/problemset/task/1133) | [`Tree Distances II.cpp`](./Tree%20Algo/Tree%20Distances%20II.cpp) | Verified |
| 6 | 1687 | [Company Queries I](https://cses.fi/problemset/task/1687) | [`Company Queries I.cpp`](./Tree%20Algo/Company%20Queries%20I.cpp) | Verified |
| 7 | 1688 | [Company Queries II](https://cses.fi/problemset/task/1688) | [`Company Queries II.cpp`](./Tree%20Algo/Company%20Queries%20II.cpp) | Verified |
| 8 | 1135 | [Distance Queries](https://cses.fi/problemset/task/1135) | [`Distance Queries.cpp`](./Tree%20Algo/Distance%20Queries.cpp) | Verified |
| 9 | 1136 | [Counting Paths](https://cses.fi/problemset/task/1136) | [`Counting Paths.cpp`](./Tree%20Algo/Counting%20Paths.cpp) | Verified |
| 10 | 1137 | [Subtree Queries](https://cses.fi/problemset/task/1137) | [`Subtree Queries.cpp`](./Tree%20Algo/Subtree%20Queries.cpp) | Verified |
| 11 | 1138 | [Path Queries](https://cses.fi/problemset/task/1138) | [`Path Queries.cpp`](./Tree%20Algo/Path%20Queries.cpp) | Verified |
| 12 | 2134 | [Path Queries II](https://cses.fi/problemset/task/2134) | [`Path Queries II.cpp`](./Tree%20Algo/Path%20Queries%20II.cpp) | Verified |
| 13 | 1139 | [Distinct Colors](https://cses.fi/problemset/task/1139) | [`Distinct Colors.cpp`](./Tree%20Algo/Distinct%20Colors.cpp) | Verified |
| 14 | 2079 | [Finding a Centroid](https://cses.fi/problemset/task/2079) | [`Finding a Centroid.cpp`](./Tree%20Algo/Finding%20a%20Centroid.cpp) | Verified |
| 15 | 2080 | [Fixed-Length Paths I](https://cses.fi/problemset/task/2080) | [`Fixed-Length Paths I.cpp`](./Tree%20Algo/Fixed-Length%20Paths%20I.cpp) | Verified |
| 16 | 2081 | [Fixed-Length Paths II](https://cses.fi/problemset/task/2081) | [`Fixed-Length Paths II.cpp`](./Tree%20Algo/Fixed-Length%20Paths%20II.cpp) | Verified |

### Mathematics

Completed: **37 / 37** | Folder: [`Mathematics/`](./Mathematics/)

| # | ID | Problem | Solution | Status |
|---:|---:|---|---|---|
| 1 | 2164 | [Josephus Queries](https://cses.fi/problemset/task/2164) | [`1.Josephus Queries.cpp`](./Mathematics/1.Josephus%20Queries.cpp) | Existing (Compiled) |
| 2 | 1095 | [Exponentiation](https://cses.fi/problemset/task/1095) | [`2.Exponentiation.cpp`](./Mathematics/2.Exponentiation.cpp) | Existing (Compiled) |
| 3 | 1712 | [Exponentiation II](https://cses.fi/problemset/task/1712) | [`3.Exponentiation II.cpp`](./Mathematics/3.Exponentiation%20II.cpp) | Fixed & Verified |
| 4 | 1713 | [Counting Divisors](https://cses.fi/problemset/task/1713) | [`4.Counting Divisors.cpp`](./Mathematics/4.Counting%20Divisors.cpp) | Existing (Compiled) |
| 5 | 1081 | [Common Divisors](https://cses.fi/problemset/task/1081) | [`5.Common Divisors.cpp`](./Mathematics/5.Common%20Divisors.cpp) | Existing (Compiled) |
| 6 | 1082 | [Sum of Divisors](https://cses.fi/problemset/task/1082) | [`6.Sum of Divisors.cpp`](./Mathematics/6.Sum%20of%20Divisors.cpp) | Existing (Compiled) |
| 7 | 2182 | [Divisor Analysis](https://cses.fi/problemset/task/2182) | [`7.Divisor Analysis.cpp`](./Mathematics/7.Divisor%20Analysis.cpp) | Fixed & Verified |
| 8 | 2185 | [Prime Multiples](https://cses.fi/problemset/task/2185) | [`8.Prime Multiples.cpp`](./Mathematics/8.Prime%20Multiples.cpp) | Existing (Compiled) |
| 9 | 2417 | [Counting Coprime Pairs](https://cses.fi/problemset/task/2417) | [`9.Counting Coprime.cpp`](./Mathematics/9.Counting%20Coprime.cpp) | Existing (Compiled) |
| 10 | 3396 | [Next Prime](https://cses.fi/problemset/task/3396) | [`Next Prime.cpp`](./Mathematics/Next%20Prime.cpp) | Verified |
| 11 | 1079 | [Binomial Coefficients](https://cses.fi/problemset/task/1079) | [`10.Binomial Coefficients.cpp`](./Mathematics/10.Binomial%20Coefficients.cpp) | Existing (Compiled) |
| 12 | 1715 | [Creating Strings II](https://cses.fi/problemset/task/1715) | [`11.Creating Strings II.cpp`](./Mathematics/11.Creating%20Strings%20II.cpp) | Existing (Compiled) |
| 13 | 1716 | [Distributing Apples](https://cses.fi/problemset/task/1716) | [`12.Distributing Apples.cpp`](./Mathematics/12.Distributing%20Apples.cpp) | Fixed & Verified |
| 14 | 1717 | [Christmas Party](https://cses.fi/problemset/task/1717) | [`13.Christmas.cpp`](./Mathematics/13.Christmas.cpp) | Fixed & Verified |
| 15 | 3397 | [Permutation Order](https://cses.fi/problemset/task/3397) | [`Permutation Order.cpp`](./Mathematics/Permutation%20Order.cpp) | Verified |
| 16 | 3398 | [Permutation Rounds](https://cses.fi/problemset/task/3398) | [`Permutation Rounds.cpp`](./Mathematics/Permutation%20Rounds.cpp) | Verified |
| 17 | 2064 | [Bracket Sequences I](https://cses.fi/problemset/task/2064) | [`14.Bracket Sequences I.cpp`](./Mathematics/14.Bracket%20Sequences%20I.cpp) | Existing (Compiled) |
| 18 | 2187 | [Bracket Sequences II](https://cses.fi/problemset/task/2187) | [`15.Bracket Sequences II.cpp`](./Mathematics/15.Bracket%20Sequences%20II.cpp) | Fixed & Verified |
| 19 | 2209 | [Counting Necklaces](https://cses.fi/problemset/task/2209) | [`Counting Necklaces.cpp`](./Mathematics/Counting%20Necklaces.cpp) | Verified |
| 20 | 2210 | [Counting Grids](https://cses.fi/problemset/task/2210) | [`Counting Grids.cpp`](./Mathematics/Counting%20Grids.cpp) | Verified |
| 21 | 1722 | [Fibonacci Numbers](https://cses.fi/problemset/task/1722) | [`Fibonacci Numbers.cpp`](./Mathematics/Fibonacci%20Numbers.cpp) | Verified |
| 22 | 1096 | [Throwing Dice](https://cses.fi/problemset/task/1096) | [`Throwing Dice.cpp`](./Mathematics/Throwing%20Dice.cpp) | Verified |
| 23 | 1723 | [Graph Paths I](https://cses.fi/problemset/task/1723) | [`Graph Paths I.cpp`](./Mathematics/Graph%20Paths%20I.cpp) | Verified |
| 24 | 1724 | [Graph Paths II](https://cses.fi/problemset/task/1724) | [`Graph Paths II.cpp`](./Mathematics/Graph%20Paths%20II.cpp) | Verified |
| 25 | 3154 | [System of Linear Equations](https://cses.fi/problemset/task/3154) | [`System of Linear Equations.cpp`](./Mathematics/System%20of%20Linear%20Equations.cpp) | Verified |
| 26 | 3355 | [Sum of Four Squares](https://cses.fi/problemset/task/3355) | [`Sum of Four Squares.cpp`](./Mathematics/Sum%20of%20Four%20Squares.cpp) | Verified |
| 27 | 3406 | [Triangle Number Sums](https://cses.fi/problemset/task/3406) | [`Triangle Number Sums.cpp`](./Mathematics/Triangle%20Number%20Sums.cpp) | Verified |
| 28 | 1725 | [Dice Probability](https://cses.fi/problemset/task/1725) | [`Dice Probability.cpp`](./Mathematics/Dice%20Probability.cpp) | Verified |
| 29 | 1726 | [Moving Robots](https://cses.fi/problemset/task/1726) | [`Moving Robots.cpp`](./Mathematics/Moving%20Robots.cpp) | Verified |
| 30 | 1727 | [Candy Lottery](https://cses.fi/problemset/task/1727) | [`Candy Lottery.cpp`](./Mathematics/Candy%20Lottery.cpp) | Verified |
| 31 | 1728 | [Inversion Probability](https://cses.fi/problemset/task/1728) | [`Inversion Probability.cpp`](./Mathematics/Inversion%20Probability.cpp) | Verified |
| 32 | 1729 | [Stick Game](https://cses.fi/problemset/task/1729) | [`Stick Game.cpp`](./Mathematics/Stick%20Game.cpp) | Verified |
| 33 | 1730 | [Nim Game I](https://cses.fi/problemset/task/1730) | [`Nim Game I.cpp`](./Mathematics/Nim%20Game%20I.cpp) | Verified |
| 34 | 1098 | [Nim Game II](https://cses.fi/problemset/task/1098) | [`Nim Game II.cpp`](./Mathematics/Nim%20Game%20II.cpp) | Verified |
| 35 | 1099 | [Stair Game](https://cses.fi/problemset/task/1099) | [`Stair Game.cpp`](./Mathematics/Stair%20Game.cpp) | Verified |
| 36 | 2207 | [Grundy's Game](https://cses.fi/problemset/task/2207) | [`Grundy's Game.cpp`](./Mathematics/Grundy%27s%20Game.cpp) | Verified |
| 37 | 2208 | [Another Game](https://cses.fi/problemset/task/2208) | [`Another Game.cpp`](./Mathematics/Another%20Game.cpp) | Verified |

### String Algorithms

Completed: **21 / 21** | Folder: [`String Algorithms/`](./String%20Algorithms/)

| # | ID | Problem | Solution | Status |
|---:|---:|---|---|---|
| 1 | 1731 | [Word Combinations](https://cses.fi/problemset/task/1731) | [`Word Combinations.cpp`](./String%20Algorithms/Word%20Combinations.cpp) | Verified |
| 2 | 1753 | [String Matching](https://cses.fi/problemset/task/1753) | [`String Matching.cpp`](./String%20Algorithms/String%20Matching.cpp) | Verified |
| 3 | 1732 | [Finding Borders](https://cses.fi/problemset/task/1732) | [`Finding Borders.cpp`](./String%20Algorithms/Finding%20Borders.cpp) | Verified |
| 4 | 1733 | [Finding Periods](https://cses.fi/problemset/task/1733) | [`Finding Periods.cpp`](./String%20Algorithms/Finding%20Periods.cpp) | Verified |
| 5 | 1110 | [Minimal Rotation](https://cses.fi/problemset/task/1110) | [`Minimal Rotation.cpp`](./String%20Algorithms/Minimal%20Rotation.cpp) | Verified |
| 6 | 1111 | [Longest Palindrome](https://cses.fi/problemset/task/1111) | [`Longest Palindrome.cpp`](./String%20Algorithms/Longest%20Palindrome.cpp) | Verified |
| 7 | 3138 | [All Palindromes](https://cses.fi/problemset/task/3138) | [`All Palindromes.cpp`](./String%20Algorithms/All%20Palindromes.cpp) | Verified |
| 8 | 1112 | [Required Substring](https://cses.fi/problemset/task/1112) | [`Required Substring.cpp`](./String%20Algorithms/Required%20Substring.cpp) | Verified |
| 9 | 2420 | [Palindrome Queries](https://cses.fi/problemset/task/2420) | [`Palindrome Queries.cpp`](./String%20Algorithms/Palindrome%20Queries.cpp) | Verified |
| 10 | 2102 | [Finding Patterns](https://cses.fi/problemset/task/2102) | [`Finding Patterns.cpp`](./String%20Algorithms/Finding%20Patterns.cpp) | Verified |
| 11 | 2103 | [Counting Patterns](https://cses.fi/problemset/task/2103) | [`Counting Patterns.cpp`](./String%20Algorithms/Counting%20Patterns.cpp) | Verified |
| 12 | 2104 | [Pattern Positions](https://cses.fi/problemset/task/2104) | [`Pattern Positions.cpp`](./String%20Algorithms/Pattern%20Positions.cpp) | Verified |
| 13 | 2105 | [Distinct Substrings](https://cses.fi/problemset/task/2105) | [`Distinct Substrings.cpp`](./String%20Algorithms/Distinct%20Substrings.cpp) | Verified |
| 14 | 1149 | [Distinct Subsequences](https://cses.fi/problemset/task/1149) | [`Distinct Subsequences.cpp`](./String%20Algorithms/Distinct%20Subsequences.cpp) | Verified |
| 15 | 2106 | [Repeating Substring](https://cses.fi/problemset/task/2106) | [`Repeating Substring.cpp`](./String%20Algorithms/Repeating%20Substring.cpp) | Verified |
| 16 | 2107 | [String Functions](https://cses.fi/problemset/task/2107) | [`String Functions.cpp`](./String%20Algorithms/String%20Functions.cpp) | Verified |
| 17 | 3225 | [Inverse Suffix Array](https://cses.fi/problemset/task/3225) | [`Inverse Suffix Array.cpp`](./String%20Algorithms/Inverse%20Suffix%20Array.cpp) | Verified |
| 18 | 1113 | [String Transform](https://cses.fi/problemset/task/1113) | [`String Transform.cpp`](./String%20Algorithms/String%20Transform.cpp) | Verified |
| 19 | 2108 | [Substring Order I](https://cses.fi/problemset/task/2108) | [`Substring Order I.cpp`](./String%20Algorithms/Substring%20Order%20I.cpp) | Verified |
| 20 | 2109 | [Substring Order II](https://cses.fi/problemset/task/2109) | [`Substring Order II.cpp`](./String%20Algorithms/Substring%20Order%20II.cpp) | Verified |
| 21 | 2110 | [Substring Distribution](https://cses.fi/problemset/task/2110) | [`Substring Distribution.cpp`](./String%20Algorithms/Substring%20Distribution.cpp) | Verified |

### Geometry

Completed: **16 / 16** | Folder: [`Geometry/`](./Geometry/)

| # | ID | Problem | Solution | Status |
|---:|---:|---|---|---|
| 1 | 2189 | [Point Location Test](https://cses.fi/problemset/task/2189) | [`Point Location Test.cpp`](./Geometry/Point%20Location%20Test.cpp) | Verified |
| 2 | 2190 | [Line Segment Intersection](https://cses.fi/problemset/task/2190) | [`Line Segment Intersection.cpp`](./Geometry/Line%20Segment%20Intersection.cpp) | Verified |
| 3 | 2191 | [Polygon Area](https://cses.fi/problemset/task/2191) | [`Polygon Area.cpp`](./Geometry/Polygon%20Area.cpp) | Verified |
| 4 | 2192 | [Point in Polygon](https://cses.fi/problemset/task/2192) | [`Point in Polygon.cpp`](./Geometry/Point%20in%20Polygon.cpp) | Verified |
| 5 | 2193 | [Polygon Lattice Points](https://cses.fi/problemset/task/2193) | [`Polygon Lattice Points.cpp`](./Geometry/Polygon%20Lattice%20Points.cpp) | Verified |
| 6 | 2194 | [Minimum Euclidean Distance](https://cses.fi/problemset/task/2194) | [`Minimum Euclidean Distance.cpp`](./Geometry/Minimum%20Euclidean%20Distance.cpp) | Verified |
| 7 | 2195 | [Convex Hull](https://cses.fi/problemset/task/2195) | [`Convex Hull.cpp`](./Geometry/Convex%20Hull.cpp) | Verified |
| 8 | 3410 | [Maximum Manhattan Distances](https://cses.fi/problemset/task/3410) | [`Maximum Manhattan Distances.cpp`](./Geometry/Maximum%20Manhattan%20Distances.cpp) | Verified |
| 9 | 3411 | [All Manhattan Distances](https://cses.fi/problemset/task/3411) | [`All Manhattan Distances.cpp`](./Geometry/All%20Manhattan%20Distances.cpp) | Verified |
| 10 | 1740 | [Intersection Points](https://cses.fi/problemset/task/1740) | [`Intersection Points.cpp`](./Geometry/Intersection%20Points.cpp) | Verified |
| 11 | 3427 | [Line Segments Trace I](https://cses.fi/problemset/task/3427) | [`Line Segments Trace I.cpp`](./Geometry/Line%20Segments%20Trace%20I.cpp) | Verified |
| 12 | 3428 | [Line Segments Trace II](https://cses.fi/problemset/task/3428) | [`Line Segments Trace II.cpp`](./Geometry/Line%20Segments%20Trace%20II.cpp) | Verified |
| 13 | 3429 | [Lines and Queries I](https://cses.fi/problemset/task/3429) | [`Lines and Queries I.cpp`](./Geometry/Lines%20and%20Queries%20I.cpp) | Verified |
| 14 | 3430 | [Lines and Queries II](https://cses.fi/problemset/task/3430) | [`Lines and Queries II.cpp`](./Geometry/Lines%20and%20Queries%20II.cpp) | Verified |
| 15 | 1741 | [Area of Rectangles](https://cses.fi/problemset/task/1741) | [`Area of Rectangles.cpp`](./Geometry/Area%20of%20Rectangles.cpp) | Verified |
| 16 | 1742 | [Robot Path](https://cses.fi/problemset/task/1742) | [`Robot Path.cpp`](./Geometry/Robot%20Path.cpp) | Verified |

### Advanced Techniques

Completed: **25 / 25** | Folder: [`Advanced Techniques/`](./Advanced%20Techniques/)

| # | ID | Problem | Solution | Status |
|---:|---:|---|---|---|
| 1 | 1628 | [Meet in the Middle](https://cses.fi/problemset/task/1628) | [`Meet in the Middle.cpp`](./Advanced%20Techniques/Meet%20in%20the%20Middle.cpp) | Verified |
| 2 | 2136 | [Hamming Distance](https://cses.fi/problemset/task/2136) | [`Hamming Distance.cpp`](./Advanced%20Techniques/Hamming%20Distance.cpp) | Verified |
| 3 | 3360 | [Corner Subgrid Check](https://cses.fi/problemset/task/3360) | [`Corner Subgrid Check.cpp`](./Advanced%20Techniques/Corner%20Subgrid%20Check.cpp) | Verified |
| 4 | 2137 | [Corner Subgrid Count](https://cses.fi/problemset/task/2137) | [`Corner Subgrid Count.cpp`](./Advanced%20Techniques/Corner%20Subgrid%20Count.cpp) | Verified |
| 5 | 2138 | [Reachable Nodes](https://cses.fi/problemset/task/2138) | [`Reachable Nodes.cpp`](./Advanced%20Techniques/Reachable%20Nodes.cpp) | Verified |
| 6 | 2143 | [Reachability Queries](https://cses.fi/problemset/task/2143) | [`Reachability Queries.cpp`](./Advanced%20Techniques/Reachability%20Queries.cpp) | Verified |
| 7 | 2072 | [Cut and Paste](https://cses.fi/problemset/task/2072) | [`Cut and Paste.cpp`](./Advanced%20Techniques/Cut%20and%20Paste.cpp) | Verified |
| 8 | 2073 | [Substring Reversals](https://cses.fi/problemset/task/2073) | [`Substring Reversals.cpp`](./Advanced%20Techniques/Substring%20Reversals.cpp) | Verified |
| 9 | 2074 | [Reversals and Sums](https://cses.fi/problemset/task/2074) | [`Reversals and Sums.cpp`](./Advanced%20Techniques/Reversals%20and%20Sums.cpp) | Verified |
| 10 | 2076 | [Necessary Roads](https://cses.fi/problemset/task/2076) | [`Necessary Roads.cpp`](./Advanced%20Techniques/Necessary%20Roads.cpp) | Verified |
| 11 | 2077 | [Necessary Cities](https://cses.fi/problemset/task/2077) | [`Necessary Cities.cpp`](./Advanced%20Techniques/Necessary%20Cities.cpp) | Verified |
| 12 | 2078 | [Eulerian Subgraphs](https://cses.fi/problemset/task/2078) | [`Eulerian Subgraphs.cpp`](./Advanced%20Techniques/Eulerian%20Subgraphs.cpp) | Verified |
| 13 | 2084 | [Monster Game I](https://cses.fi/problemset/task/2084) | [`Monster Game I.cpp`](./Advanced%20Techniques/Monster%20Game%20I.cpp) | Verified |
| 14 | 2085 | [Monster Game II](https://cses.fi/problemset/task/2085) | [`Monster Game II.cpp`](./Advanced%20Techniques/Monster%20Game%20II.cpp) | Verified |
| 15 | 2086 | [Subarray Squares](https://cses.fi/problemset/task/2086) | [`Subarray Squares.cpp`](./Advanced%20Techniques/Subarray%20Squares.cpp) | Verified |
| 16 | 2087 | [Houses and Schools](https://cses.fi/problemset/task/2087) | [`Houses and Schools.cpp`](./Advanced%20Techniques/Houses%20and%20Schools.cpp) | Verified |
| 17 | 2088 | [Knuth Division](https://cses.fi/problemset/task/2088) | [`Knuth Division.cpp`](./Advanced%20Techniques/Knuth%20Division.cpp) | Verified |
| 18 | 2111 | [Apples and Bananas](https://cses.fi/problemset/task/2111) | [`Apples and Bananas.cpp`](./Advanced%20Techniques/Apples%20and%20Bananas.cpp) | Verified |
| 19 | 2112 | [One Bit Positions](https://cses.fi/problemset/task/2112) | [`One Bit Positions.cpp`](./Advanced%20Techniques/One%20Bit%20Positions.cpp) | Verified |
| 20 | 2113 | [Signal Processing](https://cses.fi/problemset/task/2113) | [`Signal Processing.cpp`](./Advanced%20Techniques/Signal%20Processing.cpp) | Verified |
| 21 | 2101 | [New Roads Queries](https://cses.fi/problemset/task/2101) | [`New Roads Queries.cpp`](./Advanced%20Techniques/New%20Roads%20Queries.cpp) | Verified |
| 22 | 2133 | [Dynamic Connectivity](https://cses.fi/problemset/task/2133) | [`Dynamic Connectivity.cpp`](./Advanced%20Techniques/Dynamic%20Connectivity.cpp) | Verified |
| 23 | 2121 | [Parcel Delivery](https://cses.fi/problemset/task/2121) | [`Parcel Delivery.cpp`](./Advanced%20Techniques/Parcel%20Delivery.cpp) | Verified |
| 24 | 2129 | [Task Assignment](https://cses.fi/problemset/task/2129) | [`Task Assignment.cpp`](./Advanced%20Techniques/Task%20Assignment.cpp) | Verified |
| 25 | 2130 | [Distinct Routes II](https://cses.fi/problemset/task/2130) | [`Distinct Routes II.cpp`](./Advanced%20Techniques/Distinct%20Routes%20II.cpp) | Verified |

### Sliding Window Problems

Completed: **11 / 11** | Folder: [`Sliding Window Problems/`](./Sliding%20Window%20Problems/)

| # | ID | Problem | Solution | Status |
|---:|---:|---|---|---|
| 1 | 3220 | [Sliding Window Sum](https://cses.fi/problemset/task/3220) | [`Sliding Window Sum.cpp`](./Sliding%20Window%20Problems/Sliding%20Window%20Sum.cpp) | Verified |
| 2 | 3221 | [Sliding Window Minimum](https://cses.fi/problemset/task/3221) | [`Sliding Window Minimum.cpp`](./Sliding%20Window%20Problems/Sliding%20Window%20Minimum.cpp) | Verified |
| 3 | 3426 | [Sliding Window Xor](https://cses.fi/problemset/task/3426) | [`Sliding Window Xor.cpp`](./Sliding%20Window%20Problems/Sliding%20Window%20Xor.cpp) | Verified |
| 4 | 3405 | [Sliding Window Or](https://cses.fi/problemset/task/3405) | [`Sliding Window Or.cpp`](./Sliding%20Window%20Problems/Sliding%20Window%20Or.cpp) | Verified |
| 5 | 3222 | [Sliding Window Distinct Values](https://cses.fi/problemset/task/3222) | [`Sliding Window Distinct Values.cpp`](./Sliding%20Window%20Problems/Sliding%20Window%20Distinct%20Values.cpp) | Verified |
| 6 | 3224 | [Sliding Window Mode](https://cses.fi/problemset/task/3224) | [`Sliding Window Mode.cpp`](./Sliding%20Window%20Problems/Sliding%20Window%20Mode.cpp) | Verified |
| 7 | 3219 | [Sliding Window Mex](https://cses.fi/problemset/task/3219) | [`Sliding Window Mex.cpp`](./Sliding%20Window%20Problems/Sliding%20Window%20Mex.cpp) | Verified |
| 8 | 1076 | [Sliding Window Median](https://cses.fi/problemset/task/1076) | [`Sliding Window Median.cpp`](./Sliding%20Window%20Problems/Sliding%20Window%20Median.cpp) | Verified |
| 9 | 1077 | [Sliding Window Cost](https://cses.fi/problemset/task/1077) | [`Sliding Window Cost.cpp`](./Sliding%20Window%20Problems/Sliding%20Window%20Cost.cpp) | Verified |
| 10 | 3223 | [Sliding Window Inversions](https://cses.fi/problemset/task/3223) | [`Sliding Window Inversions.cpp`](./Sliding%20Window%20Problems/Sliding%20Window%20Inversions.cpp) | Verified |
| 11 | 3227 | [Sliding Window Advertisement](https://cses.fi/problemset/task/3227) | [`Sliding Window Advertisement.cpp`](./Sliding%20Window%20Problems/Sliding%20Window%20Advertisement.cpp) | Verified |

### Interactive Problems

Completed: **6 / 6** | Folder: [`Interactive Problems/`](./Interactive%20Problems/)

| # | ID | Problem | Solution | Status |
|---:|---:|---|---|---|
| 1 | 3112 | [Hidden Integer](https://cses.fi/problemset/task/3112) | [`Hidden Integer.cpp`](./Interactive%20Problems/Hidden%20Integer.cpp) | Verified (Interactive Judge) |
| 2 | 3139 | [Hidden Permutation](https://cses.fi/problemset/task/3139) | [`Hidden Permutation.cpp`](./Interactive%20Problems/Hidden%20Permutation.cpp) | Verified (Interactive Judge) |
| 3 | 3305 | [K-th Highest Score](https://cses.fi/problemset/task/3305) | [`K-th Highest Score.cpp`](./Interactive%20Problems/K-th%20Highest%20Score.cpp) | Verified (Interactive Judge) |
| 4 | 3228 | [Permuted Binary Strings](https://cses.fi/problemset/task/3228) | [`Permuted Binary Strings.cpp`](./Interactive%20Problems/Permuted%20Binary%20Strings.cpp) | Verified (Interactive Judge) |
| 5 | 3273 | [Colored Chairs](https://cses.fi/problemset/task/3273) | [`Colored Chairs.cpp`](./Interactive%20Problems/Colored%20Chairs.cpp) | Verified (Interactive Judge) |
| 6 | 3140 | [Inversion Sorting](https://cses.fi/problemset/task/3140) | [`Inversion Sorting.cpp`](./Interactive%20Problems/Inversion%20Sorting.cpp) | Verified (Interactive Judge) |

### Bitwise Operations

Completed: **11 / 11** | Folder: [`Bitwise Operations/`](./Bitwise%20Operations/)

| # | ID | Problem | Solution | Status |
|---:|---:|---|---|---|
| 1 | 1146 | [Counting Bits](https://cses.fi/problemset/task/1146) | [`Counting Bits.cpp`](./Bitwise%20Operations/Counting%20Bits.cpp) | Verified |
| 2 | 1655 | [Maximum Xor Subarray](https://cses.fi/problemset/task/1655) | [`Maximum Xor Subarray.cpp`](./Bitwise%20Operations/Maximum%20Xor%20Subarray.cpp) | Verified |
| 3 | 3191 | [Maximum Xor Subset](https://cses.fi/problemset/task/3191) | [`Maximum Xor Subset.cpp`](./Bitwise%20Operations/Maximum%20Xor%20Subset.cpp) | Verified |
| 4 | 3211 | [Number of Subset Xors](https://cses.fi/problemset/task/3211) | [`Number of Subset Xors.cpp`](./Bitwise%20Operations/Number%20of%20Subset%20Xors.cpp) | Verified |
| 5 | 3192 | [K Subset Xors](https://cses.fi/problemset/task/3192) | [`K Subset Xors.cpp`](./Bitwise%20Operations/K%20Subset%20Xors.cpp) | Verified |
| 6 | 3233 | [All Subarray Xors](https://cses.fi/problemset/task/3233) | [`All Subarray Xors.cpp`](./Bitwise%20Operations/All%20Subarray%20Xors.cpp) | Verified |
| 7 | 2419 | [Xor Pyramid Peak](https://cses.fi/problemset/task/2419) | [`Xor Pyramid Peak.cpp`](./Bitwise%20Operations/Xor%20Pyramid%20Peak.cpp) | Verified |
| 8 | 3194 | [Xor Pyramid Diagonal](https://cses.fi/problemset/task/3194) | [`Xor Pyramid Diagonal.cpp`](./Bitwise%20Operations/Xor%20Pyramid%20Diagonal.cpp) | Verified |
| 9 | 3195 | [Xor Pyramid Row](https://cses.fi/problemset/task/3195) | [`Xor Pyramid Row.cpp`](./Bitwise%20Operations/Xor%20Pyramid%20Row.cpp) | Verified |
| 10 | 1654 | [SOS Bit Problem](https://cses.fi/problemset/task/1654) | [`SOS Bit Problem.cpp`](./Bitwise%20Operations/SOS%20Bit%20Problem.cpp) | Verified |
| 11 | 3141 | [And Subset Count](https://cses.fi/problemset/task/3141) | [`And Subset Count.cpp`](./Bitwise%20Operations/And%20Subset%20Count.cpp) | Verified |

### Construction Problems

Completed: **8 / 8** | Folder: [`Construction Problems/`](./Construction%20Problems/)

| # | ID | Problem | Solution | Status |
|---:|---:|---|---|---|
| 1 | 2214 | [Inverse Inversions](https://cses.fi/problemset/task/2214) | [`Inverse Inversions.cpp`](./Construction%20Problems/Inverse%20Inversions.cpp) | Verified |
| 2 | 2215 | [Monotone Subsequences](https://cses.fi/problemset/task/2215) | [`Monotone Subsequences.cpp`](./Construction%20Problems/Monotone%20Subsequences.cpp) | Verified |
| 3 | 3422 | [Third Permutation](https://cses.fi/problemset/task/3422) | [`Third Permutation.cpp`](./Construction%20Problems/Third%20Permutation.cpp) | Verified |
| 4 | 3423 | [Permutation Prime Sums](https://cses.fi/problemset/task/3423) | [`Permutation Prime Sums.cpp`](./Construction%20Problems/Permutation%20Prime%20Sums.cpp) | Verified |
| 5 | 1697 | [Chess Tournament](https://cses.fi/problemset/task/1697) | [`Chess Tournament.cpp`](./Construction%20Problems/Chess%20Tournament.cpp) | Verified |
| 6 | 3424 | [Distinct Sums Grid](https://cses.fi/problemset/task/3424) | [`Distinct Sums Grid.cpp`](./Construction%20Problems/Distinct%20Sums%20Grid.cpp) | Verified |
| 7 | 2423 | [Filling Trominos](https://cses.fi/problemset/task/2423) | [`Filling Trominos.cpp`](./Construction%20Problems/Filling%20Trominos.cpp) | Verified |
| 8 | 2418 | [Grid Path Construction](https://cses.fi/problemset/task/2418) | [`Grid Path Construction.cpp`](./Construction%20Problems/Grid%20Path%20Construction.cpp) | Verified |

### Advanced Graph Problems

Completed: **28 / 28** | Folder: [`Advanced Graph Problems/`](./Advanced%20Graph%20Problems/)

| # | ID | Problem | Solution | Status |
|---:|---:|---|---|---|
| 1 | 3303 | [Nearest Shops](https://cses.fi/problemset/task/3303) | [`Nearest Shops.cpp`](./Advanced%20Graph%20Problems/Nearest%20Shops.cpp) | Verified |
| 2 | 1134 | [Prüfer Code](https://cses.fi/problemset/task/1134) | [`Prufer Code.cpp`](./Advanced%20Graph%20Problems/Prufer%20Code.cpp) | Verified |
| 3 | 1702 | [Tree Traversals](https://cses.fi/problemset/task/1702) | [`Tree Traversals.cpp`](./Advanced%20Graph%20Problems/Tree%20Traversals.cpp) | Verified |
| 4 | 1757 | [Course Schedule II](https://cses.fi/problemset/task/1757) | [`Course Schedule II.cpp`](./Advanced%20Graph%20Problems/Course%20Schedule%20II.cpp) | Verified |
| 5 | 1756 | [Acyclic Graph Edges](https://cses.fi/problemset/task/1756) | [`Acyclic Graph Edges.cpp`](./Advanced%20Graph%20Problems/Acyclic%20Graph%20Edges.cpp) | Verified |
| 6 | 2177 | [Strongly Connected Edges](https://cses.fi/problemset/task/2177) | [`Strongly Connected Edges.cpp`](./Advanced%20Graph%20Problems/Strongly%20Connected%20Edges.cpp) | Verified |
| 7 | 2179 | [Even Outdegree Edges](https://cses.fi/problemset/task/2179) | [`Even Outdegree Edges.cpp`](./Advanced%20Graph%20Problems/Even%20Outdegree%20Edges.cpp) | Verified |
| 8 | 1707 | [Graph Girth](https://cses.fi/problemset/task/1707) | [`Graph Girth.cpp`](./Advanced%20Graph%20Problems/Graph%20Girth.cpp) | Verified |
| 9 | 3357 | [Fixed Length Walk Queries](https://cses.fi/problemset/task/3357) | [`Fixed Length Walk Queries.cpp`](./Advanced%20Graph%20Problems/Fixed%20Length%20Walk%20Queries.cpp) | Verified |
| 10 | 3111 | [Transfer Speeds Sum](https://cses.fi/problemset/task/3111) | [`Transfer Speeds Sum.cpp`](./Advanced%20Graph%20Problems/Transfer%20Speeds%20Sum.cpp) | Verified |
| 11 | 3407 | [MST Edge Check](https://cses.fi/problemset/task/3407) | [`MST Edge Check.cpp`](./Advanced%20Graph%20Problems/MST%20Edge%20Check.cpp) | Verified |
| 12 | 3408 | [MST Edge Set Check](https://cses.fi/problemset/task/3408) | [`MST Edge Set Check.cpp`](./Advanced%20Graph%20Problems/MST%20Edge%20Set%20Check.cpp) | Verified |
| 13 | 3409 | [MST Edge Cost](https://cses.fi/problemset/task/3409) | [`MST Edge Cost.cpp`](./Advanced%20Graph%20Problems/MST%20Edge%20Cost.cpp) | Verified |
| 14 | 1677 | [Network Breakdown](https://cses.fi/problemset/task/1677) | [`Network Breakdown.cpp`](./Advanced%20Graph%20Problems/Network%20Breakdown.cpp) | Verified |
| 15 | 3114 | [Tree Coin Collecting I](https://cses.fi/problemset/task/3114) | [`Tree Coin Collecting I.cpp`](./Advanced%20Graph%20Problems/Tree%20Coin%20Collecting%20I.cpp) | Verified |
| 16 | 3149 | [Tree Coin Collecting II](https://cses.fi/problemset/task/3149) | [`Tree Coin Collecting II.cpp`](./Advanced%20Graph%20Problems/Tree%20Coin%20Collecting%20II.cpp) | Verified |
| 17 | 1700 | [Tree Isomorphism I](https://cses.fi/problemset/task/1700) | [`Tree Isomorphism I.cpp`](./Advanced%20Graph%20Problems/Tree%20Isomorphism%20I.cpp) | Verified |
| 18 | 1701 | [Tree Isomorphism II](https://cses.fi/problemset/task/1701) | [`Tree Isomorphism II.cpp`](./Advanced%20Graph%20Problems/Tree%20Isomorphism%20II.cpp) | Verified |
| 19 | 1699 | [Flight Route Requests](https://cses.fi/problemset/task/1699) | [`Flight Route Requests.cpp`](./Advanced%20Graph%20Problems/Flight%20Route%20Requests.cpp) | Verified |
| 20 | 1703 | [Critical Cities](https://cses.fi/problemset/task/1703) | [`Critical Cities.cpp`](./Advanced%20Graph%20Problems/Critical%20Cities.cpp) | Verified |
| 21 | 1203 | [Visiting Cities](https://cses.fi/problemset/task/1203) | [`Visiting Cities.cpp`](./Advanced%20Graph%20Problems/Visiting%20Cities.cpp) | Verified |
| 22 | 3308 | [Graph Coloring](https://cses.fi/problemset/task/3308) | [`Graph Coloring.cpp`](./Advanced%20Graph%20Problems/Graph%20Coloring.cpp) | Verified |
| 23 | 3158 | [Bus Companies](https://cses.fi/problemset/task/3158) | [`Bus Companies.cpp`](./Advanced%20Graph%20Problems/Bus%20Companies.cpp) | Verified |
| 24 | 3358 | [Split into Two Paths](https://cses.fi/problemset/task/3358) | [`Split into Two Paths.cpp`](./Advanced%20Graph%20Problems/Split%20into%20Two%20Paths.cpp) | Verified |
| 25 | 1704 | [Network Renovation](https://cses.fi/problemset/task/1704) | [`Network Renovation.cpp`](./Advanced%20Graph%20Problems/Network%20Renovation.cpp) | Verified |
| 26 | 1705 | [Forbidden Cities](https://cses.fi/problemset/task/1705) | [`Forbidden Cities.cpp`](./Advanced%20Graph%20Problems/Forbidden%20Cities.cpp) | Verified |
| 27 | 1752 | [Creating Offices](https://cses.fi/problemset/task/1752) | [`Creating Offices.cpp`](./Advanced%20Graph%20Problems/Creating%20Offices.cpp) | Verified |
| 28 | 1685 | [New Flight Routes](https://cses.fi/problemset/task/1685) | [`New Flight Routes.cpp`](./Advanced%20Graph%20Problems/New%20Flight%20Routes.cpp) | Verified |

### Counting Problems

Completed: **18 / 18** | Folder: [`Counting Problems/`](./Counting%20Problems/)

| # | ID | Problem | Solution | Status |
|---:|---:|---|---|---|
| 1 | 3413 | [Filled Subgrid Count I](https://cses.fi/problemset/task/3413) | [`Filled Subgrid Count I.cpp`](./Counting%20Problems/Filled%20Subgrid%20Count%20I.cpp) | Verified |
| 2 | 3414 | [Filled Subgrid Count II](https://cses.fi/problemset/task/3414) | [`Filled Subgrid Count II.cpp`](./Counting%20Problems/Filled%20Subgrid%20Count%20II.cpp) | Verified |
| 3 | 3415 | [All Letter Subgrid Count I](https://cses.fi/problemset/task/3415) | [`All Letter Subgrid Count I.cpp`](./Counting%20Problems/All%20Letter%20Subgrid%20Count%20I.cpp) | Verified |
| 4 | 3416 | [All Letter Subgrid Count II](https://cses.fi/problemset/task/3416) | [`All Letter Subgrid Count II.cpp`](./Counting%20Problems/All%20Letter%20Subgrid%20Count%20II.cpp) | Verified |
| 5 | 3417 | [Border Subgrid Count I](https://cses.fi/problemset/task/3417) | [`Border Subgrid Count I.cpp`](./Counting%20Problems/Border%20Subgrid%20Count%20I.cpp) | Verified |
| 6 | 3418 | [Border Subgrid Count II](https://cses.fi/problemset/task/3418) | [`Border Subgrid Count II.cpp`](./Counting%20Problems/Border%20Subgrid%20Count%20II.cpp) | Verified |
| 7 | 3400 | [Raab Game II](https://cses.fi/problemset/task/3400) | [`Raab Game II.cpp`](./Counting%20Problems/Raab%20Game%20II.cpp) | Verified |
| 8 | 1080 | [Empty String](https://cses.fi/problemset/task/1080) | [`Empty String.cpp`](./Counting%20Problems/Empty%20String.cpp) | Verified |
| 9 | 2229 | [Permutation Inversions](https://cses.fi/problemset/task/2229) | [`Permutation Inversions.cpp`](./Counting%20Problems/Permutation%20Inversions.cpp) | Verified |
| 10 | 2176 | [Counting Bishops](https://cses.fi/problemset/task/2176) | [`Counting Bishops.cpp`](./Counting%20Problems/Counting%20Bishops.cpp) | Verified |
| 11 | 2228 | [Counting Sequences](https://cses.fi/problemset/task/2228) | [`Counting Sequences.cpp`](./Counting%20Problems/Counting%20Sequences.cpp) | Verified |
| 12 | 1078 | [Grid Paths II](https://cses.fi/problemset/task/1078) | [`Grid Paths II.cpp`](./Counting%20Problems/Grid%20Paths%20II.cpp) | Verified |
| 13 | 1075 | [Counting Permutations](https://cses.fi/problemset/task/1075) | [`Counting Permutations.cpp`](./Counting%20Problems/Counting%20Permutations.cpp) | Verified |
| 14 | 2429 | [Grid Completion](https://cses.fi/problemset/task/2429) | [`Grid Completion.cpp`](./Counting%20Problems/Grid%20Completion.cpp) | Verified |
| 15 | 2421 | [Counting Reorders](https://cses.fi/problemset/task/2421) | [`Counting Reorders.cpp`](./Counting%20Problems/Counting%20Reorders.cpp) | Verified |
| 16 | 3232 | [Tournament Graph Distribution](https://cses.fi/problemset/task/3232) | [`Tournament Graph Distribution.cpp`](./Counting%20Problems/Tournament%20Graph%20Distribution.cpp) | Verified |
| 17 | 3157 | [Collecting Numbers Distribution](https://cses.fi/problemset/task/3157) | [`Collecting Numbers Distribution.cpp`](./Counting%20Problems/Collecting%20Numbers%20Distribution.cpp) | Verified |
| 18 | 2415 | [Functional Graph Distribution](https://cses.fi/problemset/task/2415) | [`Functional Graph Distribution.cpp`](./Counting%20Problems/Functional%20Graph%20Distribution.cpp) | Verified |

### Additional Problems I

Completed: **30 / 30** | Folder: [`Additional Problems I/`](./Additional%20Problems%20I/)

| # | ID | Problem | Solution | Status |
|---:|---:|---|---|---|
| 1 | 1087 | [Shortest Subsequence](https://cses.fi/problemset/task/1087) | [`Shortest Subsequence.cpp`](./Additional%20Problems%20I/Shortest%20Subsequence.cpp) | Verified |
| 2 | 3150 | [Distinct Values Sum](https://cses.fi/problemset/task/3150) | [`Distinct Values Sum.cpp`](./Additional%20Problems%20I/Distinct%20Values%20Sum.cpp) | Verified |
| 3 | 3190 | [Distinct Values Splits](https://cses.fi/problemset/task/3190) | [`Distinct Values Splits.cpp`](./Additional%20Problems%20I/Distinct%20Values%20Splits.cpp) | Verified |
| 4 | 1670 | [Swap Game](https://cses.fi/problemset/task/1670) | [`Swap Game.cpp`](./Additional%20Problems%20I/Swap%20Game.cpp) | Verified |
| 5 | 3175 | [Beautiful Permutation II](https://cses.fi/problemset/task/3175) | [`Beautiful Permutation II.cpp`](./Additional%20Problems%20I/Beautiful%20Permutation%20II.cpp) | Verified |
| 6 | 2422 | [Multiplication Table](https://cses.fi/problemset/task/2422) | [`Multiplication Table.cpp`](./Additional%20Problems%20I/Multiplication%20Table.cpp) | Verified |
| 7 | 3151 | [Bubble Sort Rounds I](https://cses.fi/problemset/task/3151) | [`Bubble Sort Rounds I.cpp`](./Additional%20Problems%20I/Bubble%20Sort%20Rounds%20I.cpp) | Verified |
| 8 | 3152 | [Bubble Sort Rounds II](https://cses.fi/problemset/task/3152) | [`Bubble Sort Rounds II.cpp`](./Additional%20Problems%20I/Bubble%20Sort%20Rounds%20II.cpp) | Verified |
| 9 | 3306 | [Nearest Campsites I](https://cses.fi/problemset/task/3306) | [`Nearest Campsites I.cpp`](./Additional%20Problems%20I/Nearest%20Campsites%20I.cpp) | Verified |
| 10 | 3307 | [Nearest Campsites II](https://cses.fi/problemset/task/3307) | [`Nearest Campsites II.cpp`](./Additional%20Problems%20I/Nearest%20Campsites%20II.cpp) | Verified |
| 11 | 1142 | [Advertisement](https://cses.fi/problemset/task/1142) | [`Advertisement.cpp`](./Additional%20Problems%20I/Advertisement.cpp) | Verified |
| 12 | 2186 | [Special Substrings](https://cses.fi/problemset/task/2186) | [`Special Substrings.cpp`](./Additional%20Problems%20I/Special%20Substrings.cpp) | Verified |
| 13 | 3169 | [Counting LCM Arrays](https://cses.fi/problemset/task/3169) | [`Counting LCM Arrays.cpp`](./Additional%20Problems%20I/Counting%20LCM%20Arrays.cpp) | Verified |
| 14 | 3193 | [Square Subsets](https://cses.fi/problemset/task/3193) | [`Square Subsets.cpp`](./Additional%20Problems%20I/Square%20Subsets.cpp) | Verified |
| 15 | 3294 | [Subarray Sum Constraints](https://cses.fi/problemset/task/3294) | [`Subarray Sum Constraints.cpp`](./Additional%20Problems%20I/Subarray%20Sum%20Constraints.cpp) | Verified |
| 16 | 3213 | [Water Containers Moves](https://cses.fi/problemset/task/3213) | [`Water Containers Moves.cpp`](./Additional%20Problems%20I/Water%20Containers%20Moves.cpp) | Verified |
| 17 | 3214 | [Water Containers Queries](https://cses.fi/problemset/task/3214) | [`Water Containers Queries.cpp`](./Additional%20Problems%20I/Water%20Containers%20Queries.cpp) | Verified |
| 18 | 2425 | [Stack Weights](https://cses.fi/problemset/task/2425) | [`Stack Weights.cpp`](./Additional%20Problems%20I/Stack%20Weights.cpp) | Verified |
| 19 | 3301 | [Maximum Average Subarrays](https://cses.fi/problemset/task/3301) | [`Maximum Average Subarrays.cpp`](./Additional%20Problems%20I/Maximum%20Average%20Subarrays.cpp) | Verified |
| 20 | 3302 | [Subsets with Fixed Average](https://cses.fi/problemset/task/3302) | [`Subsets with Fixed Average.cpp`](./Additional%20Problems%20I/Subsets%20with%20Fixed%20Average.cpp) | Verified |
| 21 | 3361 | [Two Array Average](https://cses.fi/problemset/task/3361) | [`Two Array Average.cpp`](./Additional%20Problems%20I/Two%20Array%20Average.cpp) | Verified |
| 22 | 1747 | [Pyramid Array](https://cses.fi/problemset/task/1747) | [`Pyramid Array.cpp`](./Additional%20Problems%20I/Pyramid%20Array.cpp) | Verified |
| 23 | 3404 | [Permutation Subsequence](https://cses.fi/problemset/task/3404) | [`Permutation Subsequence.cpp`](./Additional%20Problems%20I/Permutation%20Subsequence.cpp) | Verified |
| 24 | 1188 | [Bit Inversions](https://cses.fi/problemset/task/1188) | [`Bit Inversions.cpp`](./Additional%20Problems%20I/Bit%20Inversions.cpp) | Verified |
| 25 | 1086 | [Writing Numbers](https://cses.fi/problemset/task/1086) | [`Writing Numbers.cpp`](./Additional%20Problems%20I/Writing%20Numbers.cpp) | Verified |
| 26 | 2427 | [Letter Pair Move Game](https://cses.fi/problemset/task/2427) | [`Letter Pair Move Game.cpp`](./Additional%20Problems%20I/Letter%20Pair%20Move%20Game.cpp) | Verified |
| 27 | 1147 | [Maximum Building I](https://cses.fi/problemset/task/1147) | [`Maximum Building I.cpp`](./Additional%20Problems%20I/Maximum%20Building%20I.cpp) | Verified |
| 28 | 1162 | [Sorting Methods](https://cses.fi/problemset/task/1162) | [`Sorting Methods.cpp`](./Additional%20Problems%20I/Sorting%20Methods.cpp) | Verified |
| 29 | 1191 | [Cyclic Array](https://cses.fi/problemset/task/1191) | [`Cyclic Array.cpp`](./Additional%20Problems%20I/Cyclic%20Array.cpp) | Verified |
| 30 | 2414 | [List of Sums](https://cses.fi/problemset/task/2414) | [`List of Sums.cpp`](./Additional%20Problems%20I/List%20of%20Sums.cpp) | Verified |

### Additional Problems II

Completed: **30 / 30** | Folder: [`Additional Problems II/`](./Additional%20Problems%20II/)

| # | ID | Problem | Solution | Status |
|---:|---:|---|---|---|
| 1 | 3215 | [Bouncing Ball Steps](https://cses.fi/problemset/task/3215) | [`Bouncing Ball Steps.cpp`](./Additional%20Problems%20II/Bouncing%20Ball%20Steps.cpp) | Verified |
| 2 | 3216 | [Bouncing Ball Cycle](https://cses.fi/problemset/task/3216) | [`Bouncing Ball Cycle.cpp`](./Additional%20Problems%20II/Bouncing%20Ball%20Cycle.cpp) | Verified |
| 3 | 3218 | [Knight Moves Queries](https://cses.fi/problemset/task/3218) | [`Knight Moves Queries.cpp`](./Additional%20Problems%20II/Knight%20Moves%20Queries.cpp) | Verified |
| 4 | 3108 | [K Subset Sums I](https://cses.fi/problemset/task/3108) | [`K Subset Sums I.cpp`](./Additional%20Problems%20II/K%20Subset%20Sums%20I.cpp) | Verified |
| 5 | 3109 | [K Subset Sums II](https://cses.fi/problemset/task/3109) | [`K Subset Sums II.cpp`](./Additional%20Problems%20II/K%20Subset%20Sums%20II.cpp) | Verified |
| 6 | 2132 | [Increasing Array II](https://cses.fi/problemset/task/2132) | [`Increasing Array II.cpp`](./Additional%20Problems%20II/Increasing%20Array%20II.cpp) | Verified |
| 7 | 1189 | [Food Division](https://cses.fi/problemset/task/1189) | [`Food Division.cpp`](./Additional%20Problems%20II/Food%20Division.cpp) | Verified |
| 8 | 1698 | [Swap Round Sorting](https://cses.fi/problemset/task/1698) | [`Swap Round Sorting.cpp`](./Additional%20Problems%20II/Swap%20Round%20Sorting.cpp) | Verified |
| 9 | 2430 | [Binary Subsequences](https://cses.fi/problemset/task/2430) | [`Binary Subsequences.cpp`](./Additional%20Problems%20II/Binary%20Subsequences.cpp) | Verified |
| 10 | 1706 | [School Excursion](https://cses.fi/problemset/task/1706) | [`School Excursion.cpp`](./Additional%20Problems%20II/School%20Excursion.cpp) | Verified |
| 11 | 1709 | [Coin Grid](https://cses.fi/problemset/task/1709) | [`Coin Grid.cpp`](./Additional%20Problems%20II/Coin%20Grid.cpp) | Verified |
| 12 | 3312 | [Grid Coloring II](https://cses.fi/problemset/task/3312) | [`Grid Coloring II.cpp`](./Additional%20Problems%20II/Grid%20Coloring%20II.cpp) | Verified |
| 13 | 2426 | [Programmers and Artists](https://cses.fi/problemset/task/2426) | [`Programmers and Artists.cpp`](./Additional%20Problems%20II/Programmers%20and%20Artists.cpp) | Verified |
| 14 | 2174 | [Removing Digits II](https://cses.fi/problemset/task/2174) | [`Removing Digits II.cpp`](./Additional%20Problems%20II/Removing%20Digits%20II.cpp) | Verified |
| 15 | 2180 | [Coin Arrangement](https://cses.fi/problemset/task/2180) | [`Coin Arrangement.cpp`](./Additional%20Problems%20II/Coin%20Arrangement.cpp) | Verified |
| 16 | 3159 | [Replace with Difference](https://cses.fi/problemset/task/3159) | [`Replace with Difference.cpp`](./Additional%20Problems%20II/Replace%20with%20Difference.cpp) | Verified |
| 17 | 2432 | [Grid Puzzle I](https://cses.fi/problemset/task/2432) | [`Grid Puzzle I.cpp`](./Additional%20Problems%20II/Grid%20Puzzle%20I.cpp) | Verified |
| 18 | 2131 | [Grid Puzzle II](https://cses.fi/problemset/task/2131) | [`Grid Puzzle II.cpp`](./Additional%20Problems%20II/Grid%20Puzzle%20II.cpp) | Verified |
| 19 | 2115 | [Bit Substrings](https://cses.fi/problemset/task/2115) | [`Bit Substrings.cpp`](./Additional%20Problems%20II/Bit%20Substrings.cpp) | Verified |
| 20 | 2075 | [Reversal Sorting](https://cses.fi/problemset/task/2075) | [`Reversal Sorting.cpp`](./Additional%20Problems%20II/Reversal%20Sorting.cpp) | Verified |
| 21 | 1159 | [Book Shop II](https://cses.fi/problemset/task/1159) | [`Book Shop II.cpp`](./Additional%20Problems%20II/Book%20Shop%20II.cpp) | Verified |
| 22 | 3161 | [GCD Subsets](https://cses.fi/problemset/task/3161) | [`GCD Subsets.cpp`](./Additional%20Problems%20II/GCD%20Subsets.cpp) | Verified |
| 23 | 3402 | [Minimum Cost Pairs](https://cses.fi/problemset/task/3402) | [`Minimum Cost Pairs.cpp`](./Additional%20Problems%20II/Minimum%20Cost%20Pairs.cpp) | Verified |
| 24 | 3425 | [Same Sum Subsets](https://cses.fi/problemset/task/3425) | [`Same Sum Subsets.cpp`](./Additional%20Problems%20II/Same%20Sum%20Subsets.cpp) | Verified |
| 25 | 1157 | [Mex Grid Queries](https://cses.fi/problemset/task/1157) | [`Mex Grid Queries.cpp`](./Additional%20Problems%20II/Mex%20Grid%20Queries.cpp) | Verified |
| 26 | 1148 | [Maximum Building II](https://cses.fi/problemset/task/1148) | [`Maximum Building II.cpp`](./Additional%20Problems%20II/Maximum%20Building%20II.cpp) | Verified |
| 27 | 1161 | [Stick Divisions](https://cses.fi/problemset/task/1161) | [`Stick Divisions.cpp`](./Additional%20Problems%20II/Stick%20Divisions.cpp) | Verified |
| 28 | 3401 | [Stick Difference](https://cses.fi/problemset/task/3401) | [`Stick Difference.cpp`](./Additional%20Problems%20II/Stick%20Difference.cpp) | Verified |
| 29 | 1665 | [Coding Company](https://cses.fi/problemset/task/1665) | [`Coding Company.cpp`](./Additional%20Problems%20II/Coding%20Company.cpp) | Verified |
| 30 | 2402 | [Two Stacks Sorting](https://cses.fi/problemset/task/2402) | [`Two Stacks Sorting.cpp`](./Additional%20Problems%20II/Two%20Stacks%20Sorting.cpp) | Verified |
