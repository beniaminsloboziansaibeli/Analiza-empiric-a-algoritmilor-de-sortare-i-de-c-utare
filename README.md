# UTM Labs — Computer Science & Networks

Code from my labs at the **Technical University of Moldova** (UTM), Faculty of Computers, Informatics and Microelectronics (FCIM).

| Course | Lab | What it does |
|---|---|---|
| Data Structures & Algorithms (SDA) | [lab4-arbore-binar](sda/lab4-arbore-binar) | Binary tree with a menu: insert, pre/in/post-order traversal, search, update |
| SDA | [lab6-analiza-algoritmi](sda/lab6-analiza-algoritmi) | Empirical analysis of sorting and searching algorithms (run time on random data) |
| Discrete Mathematics (MD) | [lab1-grafuri](md/lab1-grafuri) | Graph management: adjacency matrix, adjacency list, incidence matrix, conversions |
| MD | [lab2-parcurgere-graf](md/lab2-parcurgere-graf) | Depth-first (DFS) and breadth-first (BFS) traversal with a hand-written stack and queue |
| MD | [lab3-drum-minim](md/lab3-drum-minim) | Shortest and longest paths: Ford and Bellman–Kalaba algorithms |
| MD | [lab4-flux-maxim](md/lab4-flux-maxim) | Maximum flow in a transport network |
| Computer Graphics (GC) | [lab4-scena-3d](gc/lab4-scena-3d) | Animated underwater 3D scene in p5.js with OBJ models |
| Programming | [python-baza](python-baza) | Python basics: prime numbers, factorial, saving to a file |

## Running
```bash
cd sda/lab4-arbore-binar && gcc *.c -o lab && ./lab
cd md/lab1-grafuri && make && ./graf
```
The 3D scene (`gc/lab4-scena-3d`) needs the `.obj` models used in the lab; they are not included here because they are third-party downloads.

The program output and comments are in Romanian.

## License

Code: MIT, see [LICENSE](LICENSE). See [NOTICE](NOTICE) for the course material, which is not covered.
