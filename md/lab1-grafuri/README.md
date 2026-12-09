# Sistem de Gestiune Grafuri în C

## Descriere
Program complet în C pentru gestionarea grafurilor orientate și neorientate cu suport pentru trei forme de reprezentare:
- **Matrice de adiacență**
- **Listă de adiacență**
- **Matrice de incidență**

## Caracteristici

### 1. Introducere Graf
- Permite introducerea grafului în oricare dintre cele 3 forme
- Validare completă a datelor:
  - Verificare noduri valide (0 până la n-1)
  - Verificare muchii duplicate
  - Validare număr de noduri și muchii

### 2. Afișare Graf
- Afișare în oricare dintre cele 3 forme
- Conversie automată între forme pentru afișare
- Opțiune de afișare în toate formele simultan

### 3. Transformări între Forme
Toate conversiile posibile între:
- Matrice de adiacență ↔ Listă de adiacență
- Matrice de adiacență ↔ Matrice de incidență
- Listă de adiacență ↔ Matrice de incidență

### 4. Operații cu Fișiere
- **Salvare**: Salvează graful în format listă de adiacență
- **Încărcare**: Încarcă graful din fișier și reconstruiește structura

### 5. Gestionare Memorie
- Alocare dinamică pentru toate structurile
- Eliberare corectă la ieșire și la schimbarea formei
- Fără memory leaks

## Compilare și Rulare

### Compilare (Linux/macOS)
```bash
gcc -o graf graf_main.c graf_functii.c -Wall -Wextra
```

### Compilare (Windows - MinGW)
```bash
gcc -o graf.exe graf_main.c graf_functii.c -Wall -Wextra
```

### Compilare în VS Code
Folosește task-ul de build predefinit sau compilează manual din terminal integrat.

### Rulare
```bash
./graf           # Linux/macOS
graf.exe         # Windows
```

## Structura Fișierelor

```
graf.h           - Header cu toate declarațiile, structurile și prototipurile
graf_functii.c   - Implementarea tuturor funcțiilor pentru grafuri
graf_main.c      - Programul principal cu meniul și logica de control
README.md        - Această documentație
```

## Utilizare

### Meniu Principal
```
1. Introducere graf
2. Afișare graf
3. Transformare între forme
4. Salvare graf în fișier
5. Încărcare graf din fișier
6. Informații despre graf curent
0. Ieșire
```

### Exemplu de Utilizare

**1. Introducere graf (Matrice de adiacență)**
```
Numar de noduri: 4
Graf orientat? (1=Da, 0=Nu): 0
Numar de muchii: 4
Muchia 1: 0 1
Muchia 2: 1 2
Muchia 3: 2 3
Muchia 4: 3 0
```

**2. Afișare în toate formele**
- Selectează opțiunea 4 pentru a vedea toate reprezentările

**3. Salvare în fișier**
```
Numele fisierului: graf.txt
```

**4. Transformare**
- Conversie automată între forme cu păstrarea datelor

## Structuri de Date

### Matrice de Adiacență
```c
int matrix[MAX_NODES][MAX_NODES]
- matrix[i][j] = 1 dacă există muchie de la i la j
- matrix[i][j] = 0 altfel
```

### Listă de Adiacență
```c
Node* array[numVertices]
- array[i] = listă înlănțuită cu vecinii nodului i
```

### Matrice de Incidență
```c
int matrix[MAX_NODES][MAX_EDGES]
- Pentru graf orientat: -1 (start) și +1 (end)
- Pentru graf neorientat: 1 pentru ambele capete
```

## Validări Implementate

✓ Verificare noduri în intervalul valid [0, n-1]  
✓ Prevenire muchii duplicate  
✓ Verificare existență graf înainte de operații  
✓ Validare input utilizator  
✓ Gestionare erori la operații cu fișiere  

## Limitări

- Maximum 100 de noduri (definit în `MAX_NODES`)
- Poate fi modificat în `graf.h`

## Funcționalități Avansate

### Conversii Automate
Toate conversiile se fac transparent:
- `adjListToAdjMatrix()` - Listă → Matrice Adiacență
- `adjMatrixToIncMatrix()` - Matrice Adiacență → Matrice Incidență
- `incMatrixToAdjList()` - Matrice Incidență → Listă
- Și toate celelalte combinații

### Format Fișier
```
4 0                 # numVertices isDirected
0: 1 3             # Nod 0: vecini 1 și 3
1: 0 2             # Nod 1: vecini 0 și 2
2: 1 3             # Nod 2: vecini 1 și 3
3: 0 2             # Nod 3: vecini 0 și 2
```

## Autor
Laborator 1 - Păstrarea și Gestionarea Grafurilor în Memoria Calculatorului

## Licență
Program educațional pentru studiul structurilor de date și grafuri
