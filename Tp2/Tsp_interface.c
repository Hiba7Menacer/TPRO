#include <stdlib.h>
#include <emscripten.h>

#define MAX 18
#define INF 1000000000

int d[MAX][MAX];
int visited[MAX], path[MAX], best_path[MAX];
int best;
int C[1 << MAX][MAX];

/* ---------- brute force ---------- */
static void brute(int n, int current, int count, int cost) {
    if (count == n) {
        int total = cost + d[current][0];
        if (total < best) {
            best = total;
            for (int i = 0; i < n; i++) best_path[i] = path[i];
        }
        return;
    }
    for (int next = 1; next < n; next++) {
        if (!visited[next]) {
            visited[next] = 1;
            path[count] = next;
            brute(n, next, count + 1, cost + d[current][next]);
            visited[next] = 0;
        }
    }
}

/* ---------- Held-Karp ---------- */
static int tsp_dp(int n) {
    int full = (1 << n) - 1;
    for (int S = 0; S <= full; S++)
        for (int j = 0; j < n; j++) C[S][j] = INF;

    for (int j = 1; j < n; j++) C[1 | (1 << j)][j] = d[0][j];

    for (int S = 1; S <= full; S++) {
        if (!(S & 1)) continue;
        for (int j = 1; j < n; j++) {
            if (!(S & (1 << j))) continue;
            if (S == (1 | (1 << j))) continue;
            int prev = S & ~(1 << j);
            for (int i = 1; i < n; i++) {
                if (!(prev & (1 << i))) continue;
                int cand = C[prev][i] + d[i][j];
                if (cand < C[S][j]) C[S][j] = cand;
            }
        }
    }
    int res = INF;
    for (int j = 1; j < n; j++) {
        int cand = C[full][j] + d[j][0];
        if (cand < res) res = cand;
    }
    return res;
}

/* ---------- functions callable from JavaScript ---------- */
EMSCRIPTEN_KEEPALIVE void gen(int n, int seed) {
    srand(seed);
    for (int i = 0; i < n; i++) {
        d[i][i] = 0;
        for (int j = i + 1; j < n; j++) {
            d[i][j] = rand() % 99 + 1;
            d[j][i] = d[i][j];
        }
    }
}

EMSCRIPTEN_KEEPALIVE int solve_brute(int n) {
    for (int i = 0; i < n; i++) visited[i] = 0;
    visited[0] = 1;
    path[0] = 0;
    best = INF;
    brute(n, 0, 1, 0);
    return best;
}

EMSCRIPTEN_KEEPALIVE int solve_dp(int n) { return tsp_dp(n); }
EMSCRIPTEN_KEEPALIVE int get_path(int i) { return best_path[i]; }
EMSCRIPTEN_KEEPALIVE int get_dist(int i, int j) { return d[i][j]; }
EMSCRIPTEN_KEEPALIVE void set_dist(int i, int j, int v) { d[i][j] = v; }