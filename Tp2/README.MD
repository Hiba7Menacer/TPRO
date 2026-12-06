TP2: Traveling Salesman Problem (TSP)

Exact brute-force method vs Bellman-Held-Karp dynamic programming, with a web interface.

1. The problem

We have n cities, all connected to each other (complete graph), with a distance between every pair. Starting from city A (city 0), the salesman must visit every city exactly once and return to the start, while minimizing the total distance. In graph terms, this is a minimum-length Hamiltonian cycle. The problem is NP-complete.

2. What was asked
Implement the TSP with an exact method (complexity O(n!)): enumerate all Hamiltonian cycles, compute the cost of each, keep the minimum.
Implement the TSP with the Bellman-Held-Karp algorithm (dynamic programming, complexity O(n² · 2ⁿ)).
Test both with various values of n, compare their execution times, and present the results in a table.

3. Methods
3.1 Brute force (backtracking), O(n!)

City 0 is fixed as the start, and the other n-1 cities are arranged in every possible order, which gives (n-1)! cycles. The path is built one city at a time while the cost is carried along. A visited[] array marks cities already on the current path, and it is unmarked after each recursive call (backtracking). When all cities are placed, the cycle is closed with d[last][0] and compared with the best cost found so far.

3.2 Bellman-Held-Karp, O(n² · 2ⁿ)

A subset of cities is stored as a bitmask (bit i is 1 if city i is in the subset). We define:

C[S][j] = minimum cost to start at city 0, visit exactly the cities in S, and end at city j

Recurrence:

C[S][j] = min over i in S, i != j of ( C[S \ {j}][i] + d(i, j) )

Initialization: C[{0, j}][j] = d(0, j).

Final answer: min over j != 0 of ( C[full][j] + d(j, 0) ), where full = (1 << n) - 1.

Subsets are processed in increasing numeric order, so S \ {j} is always computed before S.

Complexity: 2ⁿ subsets × n choices of j × n choices of i = O(n² · 2ⁿ) time, and O(n · 2ⁿ) memory for the table C.

4. Files
File	Description
main.c	Native version (compile with gcc). Both algorithms, timing with clock(), and a comparison table for several values of n.
Tsp_interface.c	The same algorithms without scanf/printf, exposing functions to JavaScript (compile with emcc).
index.html	Web interface: choose n and a seed, or enter your own matrix, run both algorithms, see costs, times and the optimal path drawn on a graph.
tsp.js, tsp.wasm	Compiled output of Tsp_interface.c (WebAssembly), so the page runs without rebuilding.
5. How to build and run
Native version
gcc -O2 main.c -o tsp
./tsp            (Linux/macOS)
.\tsp            (Windows)

The program asks for n repeatedly (enter 0 to stop) and prints a comparison table at the end. Brute force is skipped for n > 13 because it takes too long.

Web version

Rebuild (only needed if Tsp_interface.c changes):

emcc Tsp_interface.c -O2 -o tsp.js -sALLOW_MEMORY_GROWTH=1 -sEXPORTED_RUNTIME_METHODS=cwrap

Serve the folder (browsers cannot load .wasm from a file:// address):

python -m http.server 8000

Then open http://localhost:8000 in a browser.

In the interface:

Choose n (3 to 18) and a seed (the same seed always gives the same random matrix), or
tick Use my own matrix and type a symmetric matrix, one row per line (zero diagonal).
The optimal path (red) is drawn when brute force runs (n <= 12).


7. Observations
Both algorithms always return the same minimum cost (checked for every tested n), but they may return different paths when several cycles tie. A cycle and its reverse have the same cost.
Brute force grows like (n-1)!: each extra city multiplies the time by about n. It becomes impractical around n = 13.
Held-Karp is also exponential, but 2ⁿ grows much more slowly than n!. For n = 12 it is about 2500 times faster.
Held-Karp's limit is memory, not time: the table C has 2ⁿ × n integers (about 80 MB for n = 20, several GB for n = 25).
Timings from the web version are indicative only (WebAssembly and browser timers are less precise); use the native table as the reference.
