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

// Funcao para alocar a lista de todos nodes
// Será utilizada para gerar a matriz de adjacencia a partir do calculo da distancia euclidiana
NodeCoord* createNodeCoordArray(int dimension){
    NodeCoord* nodeCoordArray = (NodeCoord*)malloc(sizeof(dimension * sizeof(NodeCoord))); // aloca um array para armazenar todos nodeCoords
    return nodeCoordArray;
}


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

void addNodeToMatrix(Matrix *matrix, NodeCoord newNode){
    for(int i = 0; i < matrix->vertices; i++){ //itera sobre cada nodo 

    }
}

//Funcao para ler o arquivo tsp e criar a matriz e lista de adjacencia
void readTSP(FILE* fptr, NodeCoord *nodeCoordArray){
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

    nodeCoordArray = createNodeCoordArray(tspDimension);

    int arrayIndex = 0;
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
            nodeCoordArray[arrayIndex] = *newNode; // armazena o nodeCoord no array
            ++arrayIndex;
        }
    }
}

void main(){
    FILE* tspFile = fopen("a280.tsp", "r");

    Matrix* adjMatrix;
    NodeCoord* nodeCoordArray;
    
    readTSP(tspFile, nodeCoordArray); // volta com o nodeCoordArray preenchido para realizar as inserções
}