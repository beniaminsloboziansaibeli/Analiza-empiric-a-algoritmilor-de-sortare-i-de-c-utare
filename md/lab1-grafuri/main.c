#include "antet.h"

#include <stdio.h>
#include <string.h>

static void meniu(void) {
    printf("\n================ MENIU ================\n");
    printf("1. Crearea listei in memoria dinamica\n");
    printf("2. Introducerea informatiei despre elementele listei de la tastatura\n");
    printf("3. Afisarea informatiei despre elementele listei la ecran\n");
    printf("4. Cautarea elementului in lista\n");
    printf("5. Modificarea campurilor unui element din lista\n");
    printf("6. Determinarea adresei ultimului element din lista\n");
    printf("7. Determinarea lungimii listei\n");
    printf("8. Interschimbarea a doua elemente indicate din lista\n");
    printf("9. Sortarea listei\n");
    printf("10. Adaugarea unui element nou la sfarsitul listei\n");
    printf("11. Adaugarea unui element nou la inceputul listei\n");
    printf("12. Inserarea unui element nou dupa elementul indicat\n");
    printf("13. Inserarea unui element nou inaintea elementului indicat\n");
    printf("14. Stergerea elementului indicat din lista\n");
    printf("15. Divizarea listei in doua liste\n");
    printf("16. Concatenarea a doua liste\n");
    printf("17. Salvarea informatiei despre elementele listei in fisier\n");
    printf("18. Citirea informatiei despre elementele listei din fisier\n");
    printf("19. Eliberarea memoriei alocate pentru lista\n");
    printf("0. Iesire din program\n");
    printf("Alegeti optiunea: ");
}

static void curata_buffer(void) {
    int ch;
    while ((ch = getchar()) != '\n' && ch != EOF) {
    }
}

static void citeste_text(char *buf, int dim) {
    if (fgets(buf, dim, stdin) == NULL) {
        buf[0] = '\0';
        return;
    }
    buf[strcspn(buf, "\n")] = '\0';
}

static Nod **alege_lista(Nod **lista1, Nod **lista2) {
    int opt;
    printf("Alegeti lista (1 - principala, 2 - auxiliara): ");
    if (scanf("%d", &opt) != 1) {
        curata_buffer();
        printf("Selectie invalida. Se foloseste lista 1.\n");
        return lista1;
    }
    curata_buffer();

    if (opt == 2) {
        return lista2;
    }
    return lista1;
}

int main(void) {
    Nod *lista1 = NULL;
    Nod *lista2 = NULL;
    int optiune;

    do {
        meniu();

        if (scanf("%d", &optiune) != 1) {
            curata_buffer();
            printf("Optiune invalida.\n");
            continue;
        }
        curata_buffer();

        switch (optiune) {
            case 1: {
                Nod **lista = alege_lista(&lista1, &lista2);
                creare_lista(lista);
                break;
            }

            case 2: {
                int n;
                Nod **lista = alege_lista(&lista1, &lista2);
                printf("Numarul de elemente de introdus: ");
                if (scanf("%d", &n) != 1) {
                    curata_buffer();
                    printf("Numar invalid.\n");
                    break;
                }
                curata_buffer();

                if (n > 0) {
                    introducere_elemente(lista, n);
                } else {
                    printf("Numar invalid.\n");
                }
                break;
            }

            case 3: {
                Nod **lista = alege_lista(&lista1, &lista2);
                afisare_lista(*lista);
                break;
            }

            case 4: {
                char denumire[NAME_LEN];
                Nod **lista = alege_lista(&lista1, &lista2);
                Nod *gasit;

                printf("Introdu denumirea cautata: ");
                citeste_text(denumire, NAME_LEN);

                gasit = cauta_element(*lista, denumire);
                if (gasit != NULL) {
                    printf("Element gasit:\n");
                    printf("Denumire: %s\n", gasit->info.denumire);
                    printf("Adresa: %s\n", gasit->info.adresa);
                    printf("Telefon: %s\n", gasit->info.telefon);
                    printf("Ore de lucru: %s\n", gasit->info.ore_lucru);
                    printf("Volum vanzari: %.2f\n", gasit->info.volum_vanzari);
                    printf("Adresa nodului: %p\n", (void *)gasit);
                    printf("Adresa nodului urmator: %p\n", (void *)gasit->next);
                } else {
                    printf("Elementul nu a fost gasit.\n");
                }
                break;
            }

            case 5: {
                char denumire[NAME_LEN];
                Nod **lista = alege_lista(&lista1, &lista2);
                printf("Introdu denumirea elementului care trebuie modificat: ");
                citeste_text(denumire, NAME_LEN);

                if (modifica_element(*lista, denumire)) {
                    printf("Modificare realizata cu succes.\n");
                } else {
                    printf("Elementul nu a fost gasit.\n");
                }
                break;
            }

            case 6: {
                Nod **lista = alege_lista(&lista1, &lista2);
                Nod *ultim = ultimul_element(*lista);
                if (ultim != NULL) {
                    printf("Adresa ultimului element: %p\n", (void *)ultim);
                    printf("Denumire: %s\n", ultim->info.denumire);
                } else {
                    printf("Lista este goala.\n");
                }
                break;
            }

            case 7: {
                Nod **lista = alege_lista(&lista1, &lista2);
                printf("Lungimea listei este: %d\n", lungime_lista(*lista));
                break;
            }

            case 8: {
                int poz1, poz2;
                Nod **lista = alege_lista(&lista1, &lista2);
                printf("Introdu prima pozitie: ");
                scanf("%d", &poz1);
                printf("Introdu a doua pozitie: ");
                scanf("%d", &poz2);
                curata_buffer();

                if (interschimba_elemente(lista, poz1, poz2)) {
                    printf("Elementele au fost interschimbate.\n");
                } else {
                    printf("Pozitii invalide sau lista insuficienta.\n");
                }
                break;
            }

            case 9: {
                Nod **lista = alege_lista(&lista1, &lista2);
                sorteaza_lista(*lista);
                printf("Lista a fost sortata dupa volumul vanzarilor.\n");
                break;
            }

            case 10: {
                Supermarket s;
                Nod **lista = alege_lista(&lista1, &lista2);
                printf("Introduceti datele noului element:\n");
                citeste_supermarket(&s);
                if (adauga_la_sfarsit(lista, s)) {
                    printf("Elementul a fost adaugat la sfarsit.\n");
                }
                break;
            }

            case 11: {
                Supermarket s;
                Nod **lista = alege_lista(&lista1, &lista2);
                printf("Introduceti datele noului element:\n");
                citeste_supermarket(&s);
                if (adauga_la_inceput(lista, s)) {
                    printf("Elementul a fost adaugat la inceput.\n");
                }
                break;
            }

            case 12: {
                char denumire[NAME_LEN];
                Supermarket s;
                Nod **lista = alege_lista(&lista1, &lista2);
                printf("Introdu denumirea elementului dupa care se insereaza: ");
                citeste_text(denumire, NAME_LEN);
                printf("Introduceti datele noului element:\n");
                citeste_supermarket(&s);

                if (insereaza_dupa(*lista, denumire, s)) {
                    printf("Element inserat cu succes.\n");
                } else {
                    printf("Elementul indicat nu a fost gasit.\n");
                }
                break;
            }

            case 13: {
                char denumire[NAME_LEN];
                Supermarket s;
                Nod **lista = alege_lista(&lista1, &lista2);
                printf("Introdu denumirea elementului inaintea caruia se insereaza: ");
                citeste_text(denumire, NAME_LEN);
                printf("Introduceti datele noului element:\n");
                citeste_supermarket(&s);

                if (insereaza_inainte(lista, denumire, s)) {
                    printf("Element inserat cu succes.\n");
                } else {
                    printf("Elementul indicat nu a fost gasit.\n");
                }
                break;
            }

            case 14: {
                char denumire[NAME_LEN];
                Nod **lista = alege_lista(&lista1, &lista2);
                printf("Introdu denumirea elementului care trebuie sters: ");
                citeste_text(denumire, NAME_LEN);

                if (sterge_element(lista, denumire)) {
                    printf("Elementul a fost sters.\n");
                } else {
                    printf("Elementul nu a fost gasit.\n");
                }
                break;
            }

            case 15: {
                int pozitie;
                printf("Divizarea se face pentru lista 1; lista 2 va contine partea a doua.\n");
                printf("Introdu pozitia dupa care se face divizarea: ");
                if (scanf("%d", &pozitie) != 1) {
                    curata_buffer();
                    printf("Pozitie invalida.\n");
                    break;
                }
                curata_buffer();

                if (divizeaza_lista(&lista1, &lista2, pozitie)) {
                    printf("Lista a fost divizata cu succes.\n");
                    printf("Lista 1:\n");
                    afisare_lista(lista1);
                    printf("Lista 2:\n");
                    afisare_lista(lista2);
                } else {
                    printf("Divizarea nu a putut fi realizata.\n");
                }
                break;
            }

            case 16: {
                concateneaza_liste(&lista1, &lista2);
                printf("Listele au fost concatenate in lista 1.\n");
                break;
            }

            case 17: {
                char nume_fisier[100];
                Nod **lista = alege_lista(&lista1, &lista2);
                printf("Introdu numele fisierului: ");
                citeste_text(nume_fisier, 100);

                if (salveaza_in_fisier(*lista, nume_fisier)) {
                    printf("Datele au fost salvate in fisier.\n");
                } else {
                    printf("Eroare la salvarea in fisier.\n");
                }
                break;
            }

            case 18: {
                char nume_fisier[100];
                Nod **lista = alege_lista(&lista1, &lista2);
                printf("Introdu numele fisierului: ");
                citeste_text(nume_fisier, 100);

                if (citeste_din_fisier(lista, nume_fisier)) {
                    printf("Datele au fost citite din fisier.\n");
                } else {
                    printf("Eroare la citirea din fisier.\n");
                }
                break;
            }

            case 19: {
                int opt;
                printf("Ce doriti sa eliberati? (1 - lista 1, 2 - lista 2, 3 - ambele): ");
                if (scanf("%d", &opt) != 1) {
                    curata_buffer();
                    printf("Optiune invalida.\n");
                    break;
                }
                curata_buffer();

                if (opt == 1) {
                    elibereaza_lista(&lista1);
                    printf("Lista 1 a fost eliberata.\n");
                } else if (opt == 2) {
                    elibereaza_lista(&lista2);
                    printf("Lista 2 a fost eliberata.\n");
                } else if (opt == 3) {
                    elibereaza_lista(&lista1);
                    elibereaza_lista(&lista2);
                    printf("Ambele liste au fost eliberate.\n");
                } else {
                    printf("Optiune invalida.\n");
                }
                break;
            }

            case 0: {
                elibereaza_lista(&lista1);
                elibereaza_lista(&lista2);
                printf("Program terminat.\n");
                break;
            }

            default: {
                printf("Optiune invalida.\n");
            }
        }

    } while (optiune != 0);

    return 0;
}

//gcc main.c functii.c -o lab1    ./lab1