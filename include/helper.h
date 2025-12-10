#include <stdio.h>
#include <math.h>
#include <stdlib.h>

#ifndef HELPER_H
#define HELPER_H

typedef struct{
    int nodeId;
    int x;
    int y;
} NodeCoord;

typedef int PESO;

NodeCoord** createNodeCoordArray(int dimension);

PESO calculaDistanciaEuclidiana(NodeCoord* nodePai, NodeCoord* nodeFilho);

// Funcao para liberar array de coordenadas
void freeNodeCoordArray(NodeCoord** nodeCoordArray, int dimension);

#endif