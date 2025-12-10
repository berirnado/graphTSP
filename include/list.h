#include "helper.h"

#ifndef LIST_H
#define LIST_H

// Estutura para armazenar a aresta da lista
typedef struct NodeLista{
    int vertice;
    PESO pesoAresta;
    struct NodeLista* prox;
} NodeLista;

// Estrutura que armazena o vértice da lista
typedef struct{
    struct NodeLista* head;
} Vertice;

// Estrutura para armazenar a Lista de Adjacência
typedef struct{
    int vertices;
    Vertice *adj;
} Lista;

Lista* createLista(int dimension);
void fillListaAdj(Lista* lista, NodeCoord** nodeCoordArray);
void displayAdjList(Lista* lista);

#endif