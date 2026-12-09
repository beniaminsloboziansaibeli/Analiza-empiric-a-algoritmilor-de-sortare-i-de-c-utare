#ifndef GRAF_H
#define GRAF_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NODES 100

// Structura pentru un nod din lista de adiacenta
typedef struct Node {
    int vertex;
    struct Node* next;
} Node;

// Structura pentru lista de adiacenta
typedef struct {
    Node** array;
    int numVertices;
} AdjList;

// Structura pentru matrice de adiacenta
typedef struct {
    int matrix[MAX_NODES][MAX_NODES];
    int numVertices;
    int isDirected;
} AdjMatrix;

// Structura pentru matrice de incidenta
typedef struct {
    int matrix[MAX_NODES][MAX_NODES * 2];
    int numVertices;
    int numEdges;
    int isDirected;
} IncMatrix;

// Structura pentru muchie
typedef struct {
    int start;
    int end;
} Edge;

// Functii pentru lista de adiacenta
AdjList* createAdjList(int vertices);
void addEdgeToAdjList(AdjList* graph, int src, int dest, int isDirected);
void displayAdjList(AdjList* graph);
void freeAdjList(AdjList* graph);

// Functii pentru matrice de adiacenta
AdjMatrix* createAdjMatrix(int vertices, int isDirected);
void addEdgeToAdjMatrix(AdjMatrix* graph, int src, int dest);
void displayAdjMatrix(AdjMatrix* graph);

// Functii pentru matrice de incidenta
IncMatrix* createIncMatrix(int vertices, int edges, int isDirected);
void addEdgeToIncMatrix(IncMatrix* graph, int edgeIndex, int src, int dest);
void displayIncMatrix(IncMatrix* graph);

// Functii de conversie
AdjMatrix* adjListToAdjMatrix(AdjList* adjList, int isDirected);
AdjList* adjMatrixToAdjList(AdjMatrix* adjMatrix);
IncMatrix* adjMatrixToIncMatrix(AdjMatrix* adjMatrix);
AdjMatrix* incMatrixToAdjMatrix(IncMatrix* incMatrix);
AdjList* incMatrixToAdjList(IncMatrix* incMatrix);
IncMatrix* adjListToIncMatrix(AdjList* adjList, int isDirected);

// Functii pentru fisiere
int saveGraphToFile(AdjList* graph, const char* filename, int isDirected);
AdjList* loadGraphFromFile(const char* filename, int* isDirected);

// Functii de validare
int isValidVertex(int vertex, int numVertices);
int edgeExists(AdjMatrix* graph, int src, int dest);

// Functii de utilitate
void clearInputBuffer();
int getEdgeCount(AdjMatrix* graph);

#endif
