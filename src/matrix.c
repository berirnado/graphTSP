#include "helper.h"
#include "matrix.h"

typedef int PESO;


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

void addNodeToMatrix(Matrix *matrix, NodeCoord** nodeCoordArray, NodeCoord* newNode, int colunaAtual){
    int row = newNode->nodeId;
    PESO arestaAtual;
    matrix->adjMatrix[row][colunaAtual] = 0; // self adjacencia
    for(int i = ++colunaAtual; i < matrix->vertices; i++){ //itera sobre cada nodo de nodeArray começa em 1 para nao calcular a distancia dele pra ele mesmo
        //calcular distancia euclidiana
        arestaAtual = calculaDistanciaEuclidiana(newNode, nodeCoordArray[i]);
        //salvar na matriz de adjacencia
        matrix->adjMatrix[row][i] = arestaAtual;
        //salvar para a a outra direção
        matrix->adjMatrix[i][row] = arestaAtual;
    }
}


void fillAdjMatrix(Matrix *matrix, NodeCoord** nodeCoordArray){
    for(int i = 0; i < matrix->vertices; i++){
        addNodeToMatrix(matrix, nodeCoordArray, nodeCoordArray[i], i);
    }
}

void displayAdjMatrix(Matrix* matrix)
{
    printf("Adjacency Matrix:\n");
    for (int i = 0; i < matrix->vertices; i++) {
        for (int j = 0; j < matrix->vertices; j++) {
            printf("%d ", matrix->adjMatrix[i][j]);
        }
        printf("\n");
    }
}

void freeAdjMatrix(Matrix* matrix){
    printf("\nLiberando memoria da matriz de adjacencia...");
    for(int i = 0; i<matrix->vertices; i++){
        for(int j = 0; j < matrix->vertices; j ++){
            free(&matrix->adjMatrix[i][j]); // libera cada vertice
        }
    }

    free(matrix); //libera struct da matriz
}