#ifndef ARBORE_H
#define ARBORE_H

typedef struct {
    char denumire[50];
    char adresa[80];
    char telefon[24];
    char ore_lucru[32];
    double volum_vanzari;
} Supermarket;

typedef struct NodArbore {
    Supermarket info;
    struct NodArbore *st, *dr;
} NodArbore;

void adauga_nod(NodArbore **rad);
void afisare_preordine(NodArbore *rad);
void afisare_inordine(NodArbore *rad);
void afisare_postordine(NodArbore *rad);
NodArbore* cauta_nod(NodArbore *rad, const char *nume);
void modifica_nod(NodArbore *rad, const char *nume);
int numara_noduri(NodArbore *rad);
int inaltime(NodArbore *rad);
void elibereaza_arbore(NodArbore **rad);

#endif