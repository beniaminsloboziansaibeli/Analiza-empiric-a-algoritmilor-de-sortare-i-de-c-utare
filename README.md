# Laboratoare UTM — Calculatoare și Rețele

Codul laboratoarelor mele de la **Universitatea Tehnică a Moldovei**, Facultatea Calculatoare, Informatică și Microelectronică (FCIM).

| Disciplina | Laborator | Ce face |
|---|---|---|
| Structuri de date și algoritmi (SDA) | [lab4-arbore-binar](sda/lab4-arbore-binar) | Arbore binar cu meniu: adăugare, parcurgeri RSD/SRD/SDR, căutare, modificare |
| SDA | [lab6-analiza-algoritmi](sda/lab6-analiza-algoritmi) | Analiza empirică a algoritmilor de sortare și căutare (timp de execuție pe date aleatoare) |
| Matematică discretă (MD) | [lab1-grafuri](md/lab1-grafuri) | Gestiune grafuri: matrice de adiacență, listă de adiacență, matrice de incidență, conversii |
| MD | [lab2-parcurgere-graf](md/lab2-parcurgere-graf) | Parcurgere în adâncime (DFS) și în lățime (BFS) cu stivă și coadă proprii |
| MD | [lab3-drum-minim](md/lab3-drum-minim) | Drum minim și maxim: algoritmii Ford și Bellman–Kalaba |
| MD | [lab4-flux-maxim](md/lab4-flux-maxim) | Fluxul maxim într-o rețea de transport |
| Grafică pe calculator (GC) | [lab4-scena-3d](gc/lab4-scena-3d) | Scenă subacvatică 3D în p5.js cu modele OBJ animate |
| Programare | [python-baza](python-baza) | Funcții de bază în Python: numere prime, factorial, salvare în fișier |

## Rulare
```bash
cd sda/lab4-arbore-binar && gcc *.c -o lab && ./lab
cd md/lab1-grafuri && make && ./graf
```
Scena 3D (`gc/lab4-scena-3d`) are nevoie de modelele `.obj` folosite la laborator; nu sunt incluse aici, pentru că sunt modele descărcate de la terți.
