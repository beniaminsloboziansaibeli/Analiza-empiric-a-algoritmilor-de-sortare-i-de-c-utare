#include <stdio.h>
#include <stdlib.h>

#define MAX_VARFURI 50
#define INFINIT 1000000

typedef struct {
    int sursa, destinatie, cost;
} Muchie;


int n, m;
int matrice_ponderi[MAX_VARFURI + 1][MAX_VARFURI + 1];
int exista_arc[MAX_VARFURI + 1][MAX_VARFURI + 1];
Muchie lista_muchii[MAX_VARFURI * MAX_VARFURI];



void initializare_graf() {
    for (int i = 1; i <= MAX_VARFURI; i++) {
        for (int j = 1; j <= MAX_VARFURI; j++) {
            matrice_ponderi[i][j] = INFINIT;
            exista_arc[i][j] = 0;
        }
    }
}

void citeste_graf() {
    int ok, u, v, w;
    initializare_graf();

    printf("\n--- Introducerea Grafului ---\n");
    do {
        printf("Numar de varfuri (1-%d): ", MAX_VARFURI);
        ok = scanf("%d", &n);
        while (getchar() != '\n'); 
    } while (ok != 1 || n < 1 || n > MAX_VARFURI);

    printf("Numar de arce: ");
    scanf("%d", &m);

    for (int i = 0; i < m; i++) {
        printf("Arc %d (start final pondere): ", i + 1);
        if (scanf("%d %d %d", &u, &v, &w) != 3) {
            printf("Eroare sintactica! Reintroduceti arcul.\n");
            i--; continue;
        }
        if (u < 1 || u > n || v < 1 || v > n) {
            printf("Eroare semantica! Varfuri inexistente.\n");
            i--; continue;
        }
        exista_arc[u][v] = 1;
        matrice_ponderi[u][v] = w;
        lista_muchii[i] = (Muchie){u, v, w};
    }
}


void algoritm_ford(int s, int t, int este_minim) {
    int dist[MAX_VARFURI + 1], parinte[MAX_VARFURI + 1];
    
    for (int i = 1; i <= n; i++) {
        dist[i] = este_minim ? INFINIT : -INFINIT;
        parinte[i] = -1;
    }
    dist[s] = 0;

    for (int k = 1; k < n; k++) {
        for (int i = 0; i < m; i++) {
            int u = lista_muchii[i].sursa;
            int v = lista_muchii[i].destinatie;
            int w = lista_muchii[i].cost;

            if (dist[u] != INFINIT && dist[u] != -INFINIT) {
                if (este_minim ? (dist[u] + w < dist[v]) : (dist[u] + w > dist[v])) {
                    dist[v] = dist[u] + w;
                    parinte[v] = u;
                }
            }
        }
    }

    printf("\nRezultat Ford (%s): ", este_minim ? "Minim" : "Maxim");
    if (dist[t] == INFINIT || dist[t] == -INFINIT) {
        printf("Nu exista drum.\n");
    } else {
        printf("Valoare = %d\nDrum: ", dist[t]);
        int cale[MAX_VARFURI], len = 0, curr = t;
        while (curr != -1) { cale[len++] = curr; curr = parinte[curr]; }
        for (int i = len - 1; i >= 0; i--) printf("%d%s", cale[i], i > 0 ? " -> " : "");
        printf("\n");
    }
}


void algoritm_bellman_kalaba(int s, int t, int este_minim) {
    int h[MAX_VARFURI + 1], urmator[MAX_VARFURI + 1];

    for (int i = 1; i <= n; i++) {
        h[i] = este_minim ? INFINIT : -INFINIT;
        urmator[i] = -1;
    }
    h[t] = 0;

    for (int k = 1; k < n; k++) {
        for (int i = 1; i <= n; i++) {
            if (i == t) continue;
            for (int j = 1; j <= n; j++) {
                if (exista_arc[i][j] && h[j] != (este_minim ? INFINIT : -INFINIT)) {
                    int val = matrice_ponderi[i][j] + h[j];
                    if (este_minim ? (val < h[i]) : (val > h[i])) {
                        h[i] = val;
                        urmator[i] = j;
                    }
                }
            }
        }
    }

    printf("\nRezultat Bellman-Kalaba (%s): ", este_minim ? "Minim" : "Maxim");
    if (h[s] == INFINIT || h[s] == -INFINIT) {
        printf("Nu exista drum.\n");
    } else {
        printf("Valoare = %d\nDrum: %d", h[s], s);
        int curr = s;
        while (curr != t && curr != -1) {
            curr = urmator[curr];
            printf(" -> %d", curr);
        }
        printf("\n");
    }
}

// --- MENIU PRINCIPAL ---

int main() {
    int optiune, s, t;
    
    citeste_graf();

    while (1) {
        printf("\n======= MENIU SELECTIE =======\n");
        printf("1. Determina MINIM (Ford)\n");
        printf("2. Determina MAXIM (Ford)\n");
        printf("3. Determina MINIM (Bellman-Kalaba)\n");
        printf("4. Determina MAXIM (Bellman-Kalaba)\n");
        printf("5. Schimba datele grafului\n");
        printf("0. Iesire\n");
        printf("Alegerea dvs: ");
        scanf("%d", &optiune);

        if (optiune == 0) break;
        if (optiune == 5) { citeste_graf(); continue; }

        printf("Nod sursa: "); scanf("%d", &s);
        printf("Nod destinatie: "); scanf("%d", &t);

        switch (optiune) {
            case 1: algoritm_ford(s, t, 1); break;
            case 2: algoritm_ford(s, t, 0); break;
            case 3: algoritm_bellman_kalaba(s, t, 1); break;
            case 4: algoritm_bellman_kalaba(s, t, 0); break;
            default: printf("Optiune invalida!\n");
        }
    }

    return 0;
}