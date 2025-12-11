#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#include "helper.h"
#include "matrix.h"
#include "list.h"

int DIMENSION;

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

    NodeCoord *testeAdiciona = (NodeCoord*)malloc(sizeof(NodeCoord));
    
    displayAdjMatrix(adjMatrix);
    
    // chama a funcao de adicionar o nodo e seta coluna inicial como 0 pra ele ter que calcular a distancia para todos nodes ja presentes
    printf("Adicionando cidade (212, 169) à matriz");
    nodeCoordArray = (NodeCoord**)realloc(nodeCoordArray, (DIMENSION + 1) * sizeof(NodeCoord*));
    nodeCoordArray[DIMENSION] = testeAdiciona; 
    testeAdiciona->nodeId = DIMENSION;
    testeAdiciona->x = 212;
    testeAdiciona->y = 169;
    addNodeToMatrix(adjMatrix, nodeCoordArray, testeAdiciona, -1);
    
    displayAdjMatrix(adjMatrix);

    printf("\nRemovendo cidade 4 da matriz...");
    removeNodeFromMatrix(adjMatrix, 3);

    displayAdjMatrix(adjMatrix);

    printf("\nBuscando adjacencia entre cidade 3 e 4 da matriz...");
    buscarPesoArestaMatriz(adjMatrix, 2, 3);

    printf("\nEditando adjacencia entre ciadade 3 e 4 da matriz para 20...");
    alterarPesoArestaMatriz(adjMatrix, 2, 3, 20);

    printf("\nBuscando adjacencia entre cidade 3 e 4 para provar a funcionalidade da edição...");
    buscarPesoArestaMatriz(adjMatrix, 2, 3);

    //Lista

    Lista* adjLista = createLista(DIMENSION);

    fillListaAdj(adjLista, nodeCoordArray);

    displayAdjList(adjLista);

    freeAdjMatrix(adjMatrix);
    freeNodeCoordArray(nodeCoordArray, DIMENSION);
}