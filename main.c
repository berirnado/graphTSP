#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef int PESO;

typedef struct{
    int nodeId;
    int x;
    int y;
} NodeCoord;

// Estrutura para armazenar a matrix de adjacencia
typedef struct{ 
    int vertices;
    PESO **adjMatrix;
} Matrix;

// Funcao para alocar a matriz de adjacencia
Matrix* createMatrix(int dimension){ //dimension = numero de vertices
    Matrix *newMatrix = (Matrix*)malloc(sizeof(Matrix));
    newMatrix->vertices = dimension;

    newMatrix->adjMatrix = (PESO**)malloc(dimension * sizeof(PESO*)); //aloca espaço para cada peso de aresta
    for(int i = 0; i < dimension; i++) {
        newMatrix->adjMatrix[i] = (PESO*)calloc(dimension, sizeof(PESO));
    } 

    return newMatrix;
}

//Funcao para ler o arquivo tsp e criar a matriz e lista de adjacencia
void readTSP(FILE* fptr, Matrix* adjMatrix){
    char line[50];
    int tspDimension = 0;

    while(strcmp(fgets(line, 50, fptr), "NODE_COORD_SECTION\n") != 0){
        char* tokPtr = strtok(line, ":");
        if(strcmp(tokPtr, "DIMENSION") == 0){ //Encontra dimensao do tsp file
            tokPtr = strtok(NULL, ":");
            tspDimension = atoi(tokPtr);
            // printf("Dimension: %d", tspDimension);
        }
    } //Termina o while no inicio da seção NODE_COORD_SECTION

    adjMatrix = createMatrix(tspDimension);

    while(strcmp(fgets(line, 50, fptr), "EOF\n")){
        char *tokPtr = strtok(line, " ");
        int tokCtr = 0;

        NodeCoord *newNode = malloc(sizeof(NodeCoord));
        while(tokPtr != NULL){
            switch(tokCtr){
                case 0:
                    //node id
                    // printf("\nNode id: %s", tokPtr);
                    newNode->nodeId = atoi(tokPtr);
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
    }
}

void main(){
    FILE* tspFile = fopen("a280.tsp", "r");

    Matrix* adjMatrix;
    
    readTSP(tspFile, adjMatrix);
}