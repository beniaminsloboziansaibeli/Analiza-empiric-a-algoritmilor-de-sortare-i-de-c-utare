#include "arbore.h"
#include <stdio.h>

int main() {
    NodArbore *rad = NULL;
    int optiune;
    char nume[50];

    do {
        printf("\n--- MENIU ARBORE BINAR ---\n");
        printf("1. Adauga nod\n2. Afisare Preordine (RSD)\n3. Afisare Inordine (SRD)\n");
        printf("4. Afisare Postordine (SDR)\n5. Cauta nod\n6. Modifica nod\n");
        printf("7. Numara noduri\n8. Inaltime arbore\n9. Sterge arbore\n0. Iesire\n");
        printf("Alege: ");
        scanf("%d", &optiune);

        switch (optiune) {
            case 1: adauga_nod(&rad); break;
            case 2: afisare_preordine(rad); break;
            case 3: afisare_inordine(rad); break;
            case 4: afisare_postordine(rad); break;
            case 5:
                printf("Nume de cautat: "); scanf(" %[^\n]", nume);
                if (cauta_nod(rad, nume)) printf("Nodul a fost gasit in memorie!\n");
                else printf("Nodul nu exista.\n");
                break;
            case 6:
                printf("Nume nod de modificat: "); scanf(" %[^\n]", nume);
                modifica_nod(rad, nume);
                break;
            case 7: 
                printf("Total noduri: %d\n", numara_noduri(rad)); 
                break;
            case 8: 
                printf("Inaltime: %d\n", inaltime(rad)); 
                break;
            case 9: 
                elibereaza_arbore(&rad); printf("Arborele a fost sters.\n"); 
                break;
            case 0: 
                elibereaza_arbore(&rad); printf("La revedere!\n"); 
                break;
            default: 
                printf("Optiune invalida!\n");
        }
    } while (optiune != 0);

    return 0;
}