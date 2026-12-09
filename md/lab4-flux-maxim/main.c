#include <stdio.h>
#include <stdbool.h>
#include <limits.h>

#define MAX_NODES 100

typedef struct {
    int n;          
    int s;         
    int t;          
    int cap[MAX_NODES][MAX_NODES]; 
    int flux[MAX_NODES][MAX_NODES]; 
} Retea;

bool bfs(Retea *r, int parinte[]) {
    bool vizitat[MAX_NODES] = {false};
    int coada[MAX_NODES];
    int head = 0, tail = 0;

    coada[tail++] = r->s;
    vizitat[r->s] = true;
    parinte[r->s] = -1;

    while (head < tail) {
        int u = coada[head++];
        for (int v = 1; v <= r->n; v++) {
            
            if (!vizitat[v] && (r->cap[u][v] - r->flux[u][v] > 0)) {
                parinte[v] = u;
                if (v == r->t) return true;
                vizitat[v] = true;
                coada[tail++] = v;
            }
        }
    }
    return false;
}

int determinaFluxMaxim(Retea *r) {
    int parinte[MAX_NODES];
    int flux_total = 0;

    for (int i = 1; i <= r->n; i++)
        for (int j = 1; j <= r->n; j++) r->flux[i][j] = 0;

    while (bfs(r, parinte)) {
        int flux_drum = INT_MAX;

        for (int v = r->t; v != r->s; v = parinte[v]) {
            int u = parinte[v];
            int rezidual = r->cap[u][v] - r->flux[u][v];
            if (rezidual < flux_drum) flux_drum = rezidual;
        }

        for (int v = r->t; v != r->s; v = parinte[v]) {
            int u = parinte[v];
            r->flux[u][v] += flux_drum;
            r->flux[v][u] -= flux_drum;
        }
        flux_total += flux_drum;
    }
    return flux_total;
}

int main() {
    Retea r;
    int m, u, v, c;

    printf("=== Determinarea Fluxului Maxim  ===\n");
    printf("Introduceti numarul total de noduri: ");
    if (scanf("%d", &r.n) != 1 || r.n < 2) {
        printf("Eroare: Numar invalid de noduri.\n");
        return 1;
    }

    r.s = 1;
    r.t = r.n;
    printf("Sursa setata automat: x1\n");
    printf("Destinatia setata automata: x%d\n", r.n);

    for (int i = 1; i <= r.n; i++)
        for (int j = 1; j <= r.n; j++) r.cap[i][j] = 0;

    printf("\nIntroduceti numarul de arce (M): ");
    scanf("%d", &m);

    printf("Introduceti arcele sub forma (Nod_Plecare Nod_Sosire Capacitate):\n");
    for (int i = 0; i < m; i++) {
        if (scanf("%d %d %d", &u, &v, &c) == 3) {
            if (u >= 1 && u <= r.n && v >= 1 && v <= r.n) {
                r.cap[u][v] = c;
            } else {
                printf("Arcul (%d, %d) a fost ignorat: Noduri invalide.\n", u, v);
            }
        }
    }

    int rezultat = determinaFluxMaxim(&r);

    printf("\n--------------------------------------------\n");
    printf("REZULTAT FINAL: Fluxul Maxim = %d\n", rezultat);
    printf("--------------------------------------------\n");

    return 0;
}