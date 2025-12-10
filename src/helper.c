#include "helper.h"


// Funcao para alocar a lista de todos nodes
// Será utilizada para gerar a matriz de adjacencia a partir do calculo da distancia euclidiana
NodeCoord** createNodeCoordArray(int dimension){
    NodeCoord** nodeCoordArray = (NodeCoord**)malloc(dimension * sizeof(NodeCoord*)); // aloca um array para armazenar todos nodeCoords
    return nodeCoordArray;
}

// Funcao para calcular a distancia euclidiana entre dois pontos
// Será usada para gerar o peso da aresta entre dois nodos
PESO calculaDistanciaEuclidiana(NodeCoord* nodePai, NodeCoord* nodeFilho){
    PESO pesoAresta = 0;

    pesoAresta = sqrt((nodeFilho->x - nodePai->x) * (nodeFilho->x - nodePai->x)  
                    + (nodeFilho->y - nodePai->y) * (nodeFilho->y - nodePai->y));

    return pesoAresta;
}

// Funcao para liberar array de coordenadas
void freeNodeCoordArray(NodeCoord** nodeCoordArray, int dimension){
    printf("Liberando Array das coordenadas...");
    for(int i = 0; i < dimension; i++){
        free(nodeCoordArray[i]);
    }

    free(nodeCoordArray);
}