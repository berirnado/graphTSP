#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#include "helper.h"

#ifndef MATRIX_H
#define MATRIX_H

// Estrutura para armazenar a Matrix de Adjacencia
typedef struct{ 
    int vertices;
    PESO **adjMatrix;
} Matrix;

// Funcao para alocar a matriz de adjacencia
Matrix* createMatrix(int dimension);

// Funcao para adicionar um nodo a matriz de adjacência
void addNodeToMatrix(Matrix *matrix, NodeCoord** nodeCoordArray, NodeCoord* newNode, int colunaAtual);

// Funcao para preencher a matriz com o array de coordenadas
void fillAdjMatrix(Matrix *matrix, NodeCoord** nodeCoordArray);

// Function to display the adjacency matrix
void displayAdjMatrix(Matrix* matrix);

void increaseMatrix(Matrix* matrix);
void removeNodeFromMatrix(Matrix* matrix, int nodeId);
void buscarPesoArestaMatriz(Matrix* matrix, int x, int y);
void alterarPesoArestaMatriz(Matrix* matrix, int x, int y, PESO novoPeso);

void freeAdjMatrix(Matrix* matrix);

#endif 