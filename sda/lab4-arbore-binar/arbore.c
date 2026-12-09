#include "arbore.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Functie interna (ascunsa in c) pentru a crea un nod simplu si rapid
NodArbore* creeaza_nod() {
    NodArbore *nou = (NodArbore*)malloc(sizeof(NodArbore));
    printf("Denumire: "); scanf(" %[^\n]", nou->info.denumire);
    printf("Adresa: ");   scanf(" %[^\n]", nou->info.adresa);
    printf("Telefon: ");  scanf(" %[^\n]", nou->info.telefon);
    printf("Ore: ");      scanf(" %[^\n]", nou->info.ore_lucru);
    printf("Vanzari: ");  scanf("%lf", &nou->info.volum_vanzari);
    
    nou->st = NULL;
    nou->dr = NULL;
    return nou;
}

// 1. Adaugare mult simplificata
void adauga_nod(NodArbore **rad) {
    printf("\nDate nod nou:\n");
    NodArbore *nou = creeaza_nod();

    if (*rad == NULL) {
        *rad = nou; // Daca e gol, devine radacina
        return;
    }

    char nume_parinte[50], optiune;
    printf("Nume parinte unde se adauga: "); scanf(" %[^\n]", nume_parinte);
    
    NodArbore *parinte = cauta_nod(*rad, nume_parinte);
    if (parinte == NULL) { 
        printf("Parintele nu exista!\n"); free(nou); return; 
    }

    printf("Adaugi in Stanga (s) sau Dreapta (d)? "); scanf(" %c", &optiune);
    
    if ((optiune == 's' || optiune == 'S') && parinte->st == NULL) parinte->st = nou;
    else if ((optiune == 'd' || optiune == 'D') && parinte->dr == NULL) parinte->dr = nou;
    else { printf("Eroare: Nodul exista deja sau optiune invalida!\n"); free(nou); }
}

// 2. Afisari recursive (cate 3 randuri logice)
void afiseaza_nod(NodArbore *n) {
    if (!n) return;
    printf("Adr: %p | St: %p | Dr: %p | Denumire: %s\n", n, n->st, n->dr, n->info.denumire);
}

void afisare_preordine(NodArbore *rad) { // RSD
    if (!rad) return;
    afiseaza_nod(rad);
    afisare_preordine(rad->st);
    afisare_preordine(rad->dr);
}

void afisare_inordine(NodArbore *rad) { // SRD
    if (!rad) return;
    afisare_inordine(rad->st);
    afiseaza_nod(rad);
    afisare_inordine(rad->dr);
}

void afisare_postordine(NodArbore *rad) { // SDR
    if (!rad) return;
    afisare_postordine(rad->st);
    afisare_postordine(rad->dr);
    afiseaza_nod(rad);
}

// 3. Cautare (simpla, cate o ramura pe rand)
NodArbore* cauta_nod(NodArbore *rad, const char *nume) {
    if (rad == NULL) return NULL;
    if (strcmp(rad->info.denumire, nume) == 0) return rad;
    
    NodArbore *gasit_stanga = cauta_nod(rad->st, nume);
    if (gasit_stanga != NULL) return gasit_stanga;
    
    return cauta_nod(rad->dr, nume);
}

// 4. Modificare
void modifica_nod(NodArbore *rad, const char *nume) {
    NodArbore *n = cauta_nod(rad, nume);
    if (n != NULL) {
        printf("Introdu Vanzari noi: "); 
        scanf("%lf", &n->info.volum_vanzari);
        printf("Modificat!\n");
    } else {
        printf("Nu am gasit nodul.\n");
    }
}

// 5. Numarare (matematica pura: 1 + stanga + dreapta)
int numara_noduri(NodArbore *rad) {
    if (rad == NULL) return 0;
    return 1 + numara_noduri(rad->st) + numara_noduri(rad->dr);
}

// 6. Inaltime (1 + max(stanga, dreapta))
int inaltime(NodArbore *rad) {
    if (rad == NULL) return 0;
    int h_st = inaltime(rad->st);
    int h_dr = inaltime(rad->dr);
    return 1 + (h_st > h_dr ? h_st : h_dr);
}

// 7. Eliberare (SDR obligatoriu)
void elibereaza_arbore(NodArbore **rad) {
    if (*rad == NULL) return;
    elibereaza_arbore(&((*rad)->st));
    elibereaza_arbore(&((*rad)->dr));
    free(*rad);
    *rad = NULL;
}