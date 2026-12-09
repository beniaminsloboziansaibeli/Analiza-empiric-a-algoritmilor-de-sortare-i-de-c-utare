#ifndef ANTET_H
#define ANTET_H

#define NAME_LEN 50
#define ADDR_LEN 80
#define PHONE_LEN 24
#define HOURS_LEN 32

typedef struct {
    char denumire[NAME_LEN];
    char adresa[ADDR_LEN];
    char telefon[PHONE_LEN];
    char ore_lucru[HOURS_LEN];
    double volum_vanzari;
} Supermarket;

typedef struct Nod {
    Supermarket info;
    struct Nod *next;
} Nod;

void creare_lista(Nod **cap);
void citeste_supermarket(Supermarket *s);
void introducere_elemente(Nod **cap, int n);
void afisare_lista(const Nod *cap);
Nod *cauta_element(Nod *cap, const char *denumire);
int modifica_element(Nod *cap, const char *denumire);
Nod *ultimul_element(Nod *cap);
int lungime_lista(Nod *cap);
int interschimba_elemente(Nod **cap, int poz1, int poz2);
void sorteaza_lista(Nod *cap);
int adauga_la_sfarsit(Nod **cap, Supermarket s);
int adauga_la_inceput(Nod **cap, Supermarket s);
int insereaza_dupa(Nod *cap, const char *denumire, Supermarket s);
int insereaza_inainte(Nod **cap, const char *denumire, Supermarket s);
int sterge_element(Nod **cap, const char *denumire);
int divizeaza_lista(Nod **lista1, Nod **lista2, int pozitie);
void concateneaza_liste(Nod **lista1, Nod **lista2);
int salveaza_in_fisier(const Nod *cap, const char *nume_fisier);
int citeste_din_fisier(Nod **cap, const char *nume_fisier);
void elibereaza_lista(Nod **cap);

#endif
