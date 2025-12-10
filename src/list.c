#include "list.h"

Lista* createLista(int dimension){
    Lista *newLista = (Lista*)malloc(sizeof(Lista));
    newLista->vertices = dimension;

    newLista->adj = (Vertice*)malloc(dimension * sizeof(Vertice));

    return newLista;
}

void fillListaAdj(Lista* lista, NodeCoord** nodeCoordArray){
    for(int i = 0; i < lista->vertices; i++){
        NodeLista* anterior = NULL;
        for(int j = 0; j < lista->vertices; j++){
            NodeLista *newNodeLista = (NodeLista*)malloc(sizeof(NodeLista));

            lista->adj[i].head = newNodeLista; // Entra na head (O1)
            newNodeLista->prox = anterior;
            newNodeLista->vertice = j;
            newNodeLista->pesoAresta = calculaDistanciaEuclidiana(nodeCoordArray[i], nodeCoordArray[j]);
            anterior = newNodeLista;
        }
    }
}

void displayAdjList(Lista* lista){
    printf("Adjacency List:");

    for(int i = 0; i < lista->vertices; ++i){
        printf("\nVertice %d --> ", i+1);
        NodeLista *nodoAtual = lista->adj[i].head;
        for(int j = 0; j < lista->vertices; ++j){
            printf("[%d, %d] -> ", nodoAtual->vertice, nodoAtual->pesoAresta);
            nodoAtual = nodoAtual->prox;
        }
        printf("NULL");
    }
}