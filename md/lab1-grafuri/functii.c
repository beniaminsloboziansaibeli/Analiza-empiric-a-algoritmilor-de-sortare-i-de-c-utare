#include "antet.h"

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

static void citeste_linie(char *buf, int dim) {
    if (fgets(buf, dim, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    buf[strcspn(buf, "\n")] = '\0';
}

static void curata_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static Nod *creeaza_nod(Supermarket s) {
    Nod *nou = (Nod *)malloc(sizeof(Nod));
    if (nou == NULL) {
        return NULL;
    }
    nou->info = s;
    nou->next = NULL;
    return nou;
}

void creare_lista(Nod **cap) {
    elibereaza_lista(cap);
    *cap = NULL;
    printf("Lista a fost creata.\n");
}

void citeste_supermarket(Supermarket *s) {
    printf("Denumire: ");
    citeste_linie(s->denumire, NAME_LEN);

    printf("Adresa: ");
    citeste_linie(s->adresa, ADDR_LEN);

    printf("Telefon: ");
    citeste_linie(s->telefon, PHONE_LEN);

    printf("Ore de lucru: ");
    citeste_linie(s->ore_lucru, HOURS_LEN);

    printf("Volum vanzari: ");
    while (scanf("%lf", &s->volum_vanzari) != 1) {
        printf("Valoare invalida. Reintroduceti: ");
        curata_buffer();
    }
    curata_buffer();
}

int adauga_la_sfarsit(Nod **cap, Supermarket s) {
    Nod *nou = creeaza_nod(s);
    if (nou == NULL) {
        printf("Eroare la alocarea memoriei.\n");
        return 0;
    }

    if (*cap == NULL) {
        *cap = nou;
        return 1;
    }

    Nod *p = *cap;
    while (p->next != NULL) {
        p = p->next;
    }
    p->next = nou;
    return 1;
}

int adauga_la_inceput(Nod **cap, Supermarket s) {
    Nod *nou = creeaza_nod(s);
    if (nou == NULL) {
        printf("Eroare la alocarea memoriei.\n");
        return 0;
    }

    nou->next = *cap;
    *cap = nou;
    return 1;
}

void introducere_elemente(Nod **cap, int n) {
    for (int i = 0; i < n; i++) {
        Supermarket s;
        printf("\nElementul %d:\n", i + 1);
        citeste_supermarket(&s);
        adauga_la_sfarsit(cap, s);
    }
}

void afisare_lista(const Nod *cap) {
    if (cap == NULL) {
        printf("Lista este goala.\n");
        return;
    }

    int i = 0;
    printf("\n====================================================================================================================\n");
    printf("%-3s | %-15s | %-18s | %-14s | %-15s | %-10s | %-18s | %-18s\n",
           "Nr", "Denumire", "Adresa", "Telefon", "Ore lucru", "Vanzari", "Adresa curenta", "Adresa urm.");
    printf("====================================================================================================================\n");

    while (cap != NULL) {
        printf("%-3d | %-15s | %-18s | %-14s | %-15s | %-10.2f | %-18p | %-18p\n",
               i + 1,
               cap->info.denumire,
               cap->info.adresa,
               cap->info.telefon,
               cap->info.ore_lucru,
               cap->info.volum_vanzari,
               (void *)cap,
               (void *)cap->next);
        cap = cap->next;
        i++;
    }

    printf("====================================================================================================================\n");
}

Nod *cauta_element(Nod *cap, const char *denumire) {
    while (cap != NULL) {
        if (strcmp(cap->info.denumire, denumire) == 0) {
            return cap;
        }
        cap = cap->next;
    }
    return NULL;
}

int modifica_element(Nod *cap, const char *denumire) {
    Nod *gasit = cauta_element(cap, denumire);
    if (gasit == NULL) {
        return 0;
    }

    printf("Introdu noile date pentru elementul gasit:\n");
    citeste_supermarket(&gasit->info);
    return 1;
}

Nod *ultimul_element(Nod *cap) {
    if (cap == NULL) {
        return NULL;
    }

    while (cap->next != NULL) {
        cap = cap->next;
    }
    return cap;
}

int lungime_lista(Nod *cap) {
    int cnt = 0;
    while (cap != NULL) {
        cnt++;
        cap = cap->next;
    }
    return cnt;
}

int interschimba_elemente(Nod **cap, int poz1, int poz2) {
    if (*cap == NULL || poz1 < 1 || poz2 < 1) {
        return 0;
    }

    if (poz1 == poz2) {
        return 1;
    }

    Nod *p1 = *cap;
    Nod *p2 = *cap;
    int i;

    for (i = 1; p1 != NULL && i < poz1; i++) {
        p1 = p1->next;
    }
    for (i = 1; p2 != NULL && i < poz2; i++) {
        p2 = p2->next;
    }

    if (p1 == NULL || p2 == NULL) {
        return 0;
    }

    Supermarket temp = p1->info;
    p1->info = p2->info;
    p2->info = temp;
    return 1;
}

void sorteaza_lista(Nod *cap) {
    if (cap == NULL) {
        return;
    }

    int schimbat;
    do {
        schimbat = 0;
        Nod *p = cap;

        while (p->next != NULL) {
            if (p->info.volum_vanzari > p->next->info.volum_vanzari) {
                Supermarket temp = p->info;
                p->info = p->next->info;
                p->next->info = temp;
                schimbat = 1;
            }
            p = p->next;
        }
    } while (schimbat);
}

int insereaza_dupa(Nod *cap, const char *denumire, Supermarket s) {
    Nod *gasit = cauta_element(cap, denumire);
    if (gasit == NULL) {
        return 0;
    }

    Nod *nou = creeaza_nod(s);
    if (nou == NULL) {
        printf("Eroare la alocarea memoriei.\n");
        return 0;
    }

    nou->next = gasit->next;
    gasit->next = nou;
    return 1;
}

int insereaza_inainte(Nod **cap, const char *denumire, Supermarket s) {
    if (*cap == NULL) {
        return 0;
    }

    if (strcmp((*cap)->info.denumire, denumire) == 0) {
        return adauga_la_inceput(cap, s);
    }

    Nod *prev = *cap;
    Nod *curent = (*cap)->next;

    while (curent != NULL && strcmp(curent->info.denumire, denumire) != 0) {
        prev = curent;
        curent = curent->next;
    }

    if (curent == NULL) {
        return 0;
    }

    Nod *nou = creeaza_nod(s);
    if (nou == NULL) {
        printf("Eroare la alocarea memoriei.\n");
        return 0;
    }

    prev->next = nou;
    nou->next = curent;
    return 1;
}

int sterge_element(Nod **cap, const char *denumire) {
    if (*cap == NULL) {
        return 0;
    }

    if (strcmp((*cap)->info.denumire, denumire) == 0) {
        Nod *temp = *cap;
        *cap = (*cap)->next;
        free(temp);
        return 1;
    }

    Nod *prev = *cap;
    Nod *curent = (*cap)->next;

    while (curent != NULL && strcmp(curent->info.denumire, denumire) != 0) {
        prev = curent;
        curent = curent->next;
    }

    if (curent == NULL) {
        return 0;
    }

    prev->next = curent->next;
    free(curent);
    return 1;
}

int divizeaza_lista(Nod **lista1, Nod **lista2, int pozitie) {
    if (*lista1 == NULL || pozitie < 1) {
        return 0;
    }

    elibereaza_lista(lista2);

    Nod *p = *lista1;
    int i = 1;
    while (p != NULL && i < pozitie) {
        p = p->next;
        i++;
    }

    if (p == NULL) {
        return 0;
    }

    *lista2 = p->next;
    p->next = NULL;
    return 1;
}

void concateneaza_liste(Nod **lista1, Nod **lista2) {
    if (*lista2 == NULL) {
        return;
    }

    if (*lista1 == NULL) {
        *lista1 = *lista2;
        *lista2 = NULL;
        return;
    }

    Nod *ultim = ultimul_element(*lista1);
    ultim->next = *lista2;
    *lista2 = NULL;
}

int salveaza_in_fisier(const Nod *cap, const char *nume_fisier) {
    FILE *f = fopen(nume_fisier, "w");
    if (f == NULL) {
        return 0;
    }

    while (cap != NULL) {
        fprintf(f, "%s|%s|%s|%s|%.2f\n",
                cap->info.denumire,
                cap->info.adresa,
                cap->info.telefon,
                cap->info.ore_lucru,
                cap->info.volum_vanzari);
        cap = cap->next;
    }

    fclose(f);
    return 1;
}

int citeste_din_fisier(Nod **cap, const char *nume_fisier) {
    FILE *f = fopen(nume_fisier, "r");
    if (f == NULL) {
        return 0;
    }

    elibereaza_lista(cap);

    char linie[300];
    while (fgets(linie, sizeof(linie), f) != NULL) {
        Supermarket s;
        if (sscanf(linie, "%49[^|]|%79[^|]|%23[^|]|%31[^|]|%lf",
                   s.denumire,
                   s.adresa,
                   s.telefon,
                   s.ore_lucru,
                   &s.volum_vanzari) == 5) {
            adauga_la_sfarsit(cap, s);
        }
    }

    fclose(f);
    return 1;
}

void elibereaza_lista(Nod **cap) {
    Nod *p = *cap;
    while (p != NULL) {
        Nod *temp = p;
        p = p->next;
        free(temp);
    }
    *cap = NULL;
}
