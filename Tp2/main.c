#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX 20
#define INF 1000000000

int C[1 << MAX][MAX];   
#define MAX_TESTS 20
int    tab_n[MAX_TESTS];
double tab_t1[MAX_TESTS], tab_t2[MAX_TESTS];//les tables de temps d'excution 
int    nb_tests = 0;

int d[MAX][MAX];
int visited[MAX];
int path[MAX], best_path[MAX];
int best;
int calls=0;
void fill_random(int n) {
    for (int i = 0; i < n; i++) {
        d[i][i] = 0;
        for (int j = i + 1; j < n; j++) {
            d[i][j] = rand() % 99 + 1;
            d[j][i] = d[i][j];
        }
    }
}

void print_matrix(int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf("%4d", d[i][j]);
        printf("\n");
    }
}
void brute(int n, int current, int count, int cost) {
    if (count == n) {
        int total = cost + d[current][0];   // return to city 0
        calls++;
        if (total < best){
            best = total;
            for (int i = 0; i < n; i++)
                best_path[i] = path[i];
        }
        return;
    }
    for (int next = 1; next < n; next++) {
        if (!visited[next]) {
            visited[next] = 1;
             path[count] = next;
            brute(n, next, count + 1, cost + d[current][next]);
            visited[next] = 0;              // backtrack
        }
    }
}

int tsp_brute(int n) {
    for (int i = 0; i < n; i++) visited[i] = 0;
    visited[0] = 1;          // we start at city 0
    best = 1000000000;       // "infinity"
    path[0] = 0;
    brute(n, 0, 1, 0);       // at city 0, 1 city visited, cost 0
    return best;
}
int tsp_dp(int n) {
    int full = (1 << n) - 1;

    // 1) fill everything with INF
    for (int S = 0; S <= full; S++)
        for (int j = 0; j < n; j++)
            C[S][j] = INF;

    // 2) initialization
    for (int j = 1; j < n; j++)
        C[1 | (1 << j)][j] = d[0][j];

    // 3) main loops
    for (int S = 1; S <= full; S++) {
        if (!(S & 1)) continue;                 // S must contain city 0
        for (int j = 1; j < n; j++) {
            if (!(S & (1 << j))) continue;      // j must be in S
            if (S == (1 | (1 << j))) continue;  // already initialized
            int prev = S & ~(1 << j);           // S without j
            for (int i = 1; i < n; i++) {
                if (!(prev & (1 << i))) continue;  // i must be in prev
                int cand = C[prev][i] + d[i][j];
                if (cand < C[S][j])
                    C[S][j] = cand;
            }
        }
    }

    // 4) close the cycle
    int res = INF;
    for (int j = 1; j < n; j++) {
        int cand = C[full][j] + d[j][0];
        if (cand < res) res = cand;
    }
    return res;
}
void run_test(int n) {
    srand(42);                 // la même graine, donc matrice reproductible pour chaque n
    fill_random(n);
    if (n <= 10) print_matrix(n);

    // Force brute : seulement si n <= 13 (au-delà, c'est trop long)
    double t1 = -1;
    int r1 = -1;
    if (n <= 13) {
        calls = 0;                          // à remettre à zéro à chaque test
        clock_t s1 = clock();
        r1 = tsp_brute(n);
        clock_t e1 = clock();
        t1 = (double)(e1 - s1) / CLOCKS_PER_SEC;       // quelle constante divise ici ?
    }

    // Held-Karp
    clock_t s2 = clock();
    int r2 = tsp_dp(n);
    clock_t e2 = clock();
    double t2 = (double)(e2 - s2) / CLOCKS_PER_SEC;

    printf("n = %d | Brute: %d | Held-Karp: %d | %s\n", n, r1, r2,
           (n > 13) ? "brute force skipped" : (r1 == r2 ? "OK" : "BUG"));

    if (nb_tests < MAX_TESTS) {
        tab_n[nb_tests]  = n;
        tab_t1[nb_tests] = t1;
        tab_t2[nb_tests] = t2;
        nb_tests++;
    }
}
//Afficher le tableau de comparaison des differnts tests de 2 algorithmes
void print_table() {
    printf("\n n  | Brute force (s) | Held-Karp (s)\n");
    printf("----+-----------------+--------------\n");
    for (int k = 0; k < nb_tests; k++) {
        printf("%3d | ", tab_n[k]);
        if (tab_t1[k] < 0) printf("%-15s | ", "too long");
        else               printf("%-15.6f | ", tab_t1[k]);
        printf("%.6f\n", tab_t2[k]);
    }
}
   int main() {
    int n;
    while (1) {
        printf("Enter n (2 to %d, 0 to stop): ", MAX);
        scanf("%d", &n);
        if (n == 0) break;
        if (n < 2 || n > MAX) {
            printf("Invalid n\n");
            continue;
        }
        run_test(n);
    }
    print_table();
    return 0;
}
 
