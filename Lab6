#include <stdio.h>
#include <stdlib.h>
#include <time.h>

void genereazaAleator(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = rand() % 100000;
    }
}

void genereazaCrescator(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = i;
    }
}

void genereazaDescrescator(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        arr[i] = n - i;
    }
}

void afisareTablou(int *arr, int n) {
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

void insertionSort(int *arr, int n, unsigned long long *comparatii, unsigned long long *deplasari) {
    *comparatii = 0;
    *deplasari = 0;
    int i, key, j;
    
    for (i = 1; i < n; i++) {
        key = arr[i];
        (*deplasari)++; 
        j = i - 1;
        
        while (j >= 0) {
            (*comparatii)++;
            if (arr[j] > key) {
                arr[j + 1] = arr[j];
                (*deplasari)++;
                j = j - 1;
            } else {
                break;
            }
        }
        arr[j + 1] = key;
        (*deplasari)++; 
    }
}

int compareQsort(const void *a, const void *b) {
    return (*(int*)a - *(int*)b);
}

void analizeazaSortare(int tip_generare, int n) {
    int *arr = (int *)malloc(n * sizeof(int));
    if (arr == NULL) {
        printf("Eroare la alocarea memoriei!\n");
        return;
    }

    if (tip_generare == 1) genereazaAleator(arr, n);
    else if (tip_generare == 2) genereazaCrescator(arr, n);
    else if (tip_generare == 3) genereazaDescrescator(arr, n);

    unsigned long long comparatii = 0, deplasari = 0;
    
    clock_t start = clock();
    insertionSort(arr, n, &comparatii, &deplasari);
    clock_t end = clock();
    
    double timp = ((double)(end - start)) / CLOCKS_PER_SEC;
    
    printf("--- Rezultate Insertion Sort (n = %d) ---\n", n);
    printf("Timp executie: %f secunde\n", timp);
    printf("Comparatii: %llu\n", comparatii);
    printf("Deplasari: %llu\n", deplasari);
    
    free(arr);
}

void analizeazaQsort(int tip_generare, int n) {
    int *arr = (int *)malloc(n * sizeof(int));
    if (arr == NULL) {
        printf("Eroare la alocarea memoriei!\n");
        return;
    }

    if (tip_generare == 1) genereazaAleator(arr, n);
    else if (tip_generare == 2) genereazaCrescator(arr, n);
    else if (tip_generare == 3) genereazaDescrescator(arr, n);

    clock_t start = clock();
    qsort(arr, n, sizeof(int), compareQsort);
    clock_t end = clock();
    
    double timp = ((double)(end - start)) / CLOCKS_PER_SEC;
    
    printf("--- Rezultate qsort() (n = %d) ---\n", n);
    printf("Timp executie: %f secunde\n", timp);
    
    free(arr);
}

void executaScenarii(int op) {
    int tip = (op == 2) ? 1 : ((op == 3) ? 2 : 3);
    analizeazaSortare(tip, 10000);
    analizeazaSortare(tip, 100000);
    printf("Avertisment: Pentru n=1000000 algoritmul O(n^2) va dura considerabil!\n");
}

int main() {
    int optiune, n;
    srand(time(NULL));

    do {
        printf("\n========== MENIU ==========\n");
        printf("1. Tabloul demonstrativ de n elemente (5<= n <=20)\n");
        printf("2. Tabloul cu valori aleatorii (n=10k, 100k, 1M)\n");
        printf("3. Tabloul sortat crescator (n=10k, 100k, 1M)\n");
        printf("4. Tabloul sortat descrescator (n=10k, 100k, 1M)\n");
        printf("5. Analiza empirica a functiei qsort() din stdlib.h\n");
        printf("0. Iesire din program\n");
        printf("Alegeti o optiune: ");
        scanf("%d", &optiune);

        switch (optiune) {
            case 1:
                printf("Introduceti n (intre 5 si 20): ");
                scanf("%d", &n);
                if (n >= 5 && n <= 20) {
                    int *arrDemo = (int *)malloc(n * sizeof(int));
                    genereazaAleator(arrDemo, n);
                    printf("Tablou initial: ");
                    afisareTablou(arrDemo, n);
                    
                    unsigned long long comp = 0, depl = 0;
                    insertionSort(arrDemo, n, &comp, &depl);
                    
                    printf("Tablou sortat: ");
                    afisareTablou(arrDemo, n);
                    printf("Comparatii: %llu, Deplasari: %llu\n", comp, depl);
                    free(arrDemo);
                } else {
                    printf("Valoare invalida!\n");
                }
                break;
            case 2:
            case 3:
            case 4:
                executaScenarii(optiune);
                break;
            case 5:
                printf("--- Analiza qsort pe tablouri Aleatorii ---\n");
                analizeazaQsort(1, 10000);
                analizeazaQsort(1, 100000);
                analizeazaQsort(1, 1000000);
                break;
            case 0:
                printf("Iesire din program...\n");
                break;
            default:
                printf("Optiune invalida!\n");
        }
    } while (optiune != 0);

    return 0;
}