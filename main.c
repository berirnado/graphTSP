#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "helper.h"
#include "matrix.h"

int DIMENSION;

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

Lista* createLista(){
    Lista *newLista = (Lista*)malloc(sizeof(Lista));
    newLista->vertices = DIMENSION;

    newLista->adj = (Vertice*)malloc(DIMENSION * sizeof(Vertice));

    return newLista;
}

void fillListaAdj(Lista* lista, NodeCoord** nodeCoordArray){
    for(int i = 0; i < lista->vertices; i++){
        NodeLista* anterior = NULL;
        for(int j = 0; j < DIMENSION; j++){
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
        for(int j = 0; j < DIMENSION; ++j){
            printf("[%d, %d] -> ", nodoAtual->vertice, nodoAtual->pesoAresta);
            nodoAtual = nodoAtual->prox;
        }
        printf("NULL");
    }
}

//Funcao para ler o arquivo tsp e criar a matriz e lista de adjacencia
NodeCoord** readTSP(FILE* fptr){
    char line[50];

    while(strcmp(fgets(line, 50, fptr), "NODE_COORD_SECTION\n") != 0){
        char* tokPtr = strtok(line, ":");
        if(strcmp(tokPtr, "DIMENSION") == 0){ //Encontra dimensao do tsp file
            tokPtr = strtok(NULL, ":");
            DIMENSION = atoi(tokPtr);
            // printf("Dimension: %d", tspDimension);
        }
    } //Termina o while no inicio da seção NODE_COORD_SECTION

    NodeCoord** nodeCoordArray = createNodeCoordArray(DIMENSION);

    int arrayIndex = 0;
    while(strcmp(fgets(line, 50, fptr), "EOF\n")){
        char *tokPtr = strtok(line, " ");
        int tokCtr = 0;

        NodeCoord *newNode = (NodeCoord*)malloc(sizeof(NodeCoord));
        while(tokPtr != NULL){
            switch(tokCtr){
                case 0:
                    //node id
                    // printf("\nNode id: %s", tokPtr);
                    newNode->nodeId = atoi(tokPtr) - 1; // -1 para começar em 0 (facilita na hora de preencher a matriz)
                    break;
                case 1:
                    //coord x
                    // printf("; x coord: %s", tokPtr);
                    newNode->x = atoi(tokPtr);
                    break;
                case 2: 
                    //coord y
                    // printf("; y coord: %s", tokPtr);
                    newNode->y = atoi(tokPtr);
                    break;
            }
            ++tokCtr;
            tokPtr = strtok(NULL, " ");
        }
        nodeCoordArray[arrayIndex] = newNode; // armazena o nodeCoord no array
        ++arrayIndex;
    }

    return nodeCoordArray;
}

void main(){
    FILE* tspFile = fopen("a280.tsp", "r");

    Matrix* adjMatrix;

    NodeCoord** nodeCoordArray =  readTSP(tspFile); // volta com o nodeCoordArray preenchido para realizar as inserções

    // Matriz
    adjMatrix = createMatrix(DIMENSION); // calcula o tamanho do arquivo a partir do tamanho do array gerado para armazenar as coord

    fillAdjMatrix(adjMatrix, nodeCoordArray);

    displayAdjMatrix(adjMatrix);

    //Lista

    Lista* adjLista = createLista();

    fillListaAdj(adjLista, nodeCoordArray);

    displayAdjList(adjLista);

    freeAdjMatrix(adjMatrix);
    freeNodeCoordArray(nodeCoordArray, DIMENSION);
}