#include "helper.h"
#include "matrix.h"

typedef int PESO;
// Funcao para realocar matriz de adjacência no caso de uma nova inserção
// Precisa percorrer cada linha para fazer a realocação dela, portanto o custo é O(n)
void increaseMatrix(Matrix* matrix){
    int oldDim = matrix->vertices;
    int newDim = oldDim + 1;

    matrix->adjMatrix = (PESO**)realloc(matrix->adjMatrix, newDim * sizeof(PESO*));

    for(int i = 0; i < oldDim; ++i){
        matrix->adjMatrix[i] = (PESO*)realloc(matrix->adjMatrix[i], newDim * sizeof(PESO));
        matrix->adjMatrix[i][oldDim] = 0;
    }
    matrix->adjMatrix[oldDim] = (PESO*)calloc(newDim, sizeof(PESO));

    matrix->vertices = newDim; // atualiza a quantidade de vertices da matriz
}


// Funcao para remover nodo da matriz de adjacência
// Essa função é chata de implementar pq tem que mover todos os elementos da matriz
// por conta disso a complexidade de tempo dela é bem alta O(n²)
// pois percorre a matriz toda pra remover apenas um elemento
void removeNodeFromMatrix(Matrix* matrix, int nodeId){
    int newDim = matrix->vertices - 1;
    int removeIndex = nodeId - 1;

    free(matrix->adjMatrix[removeIndex]); // libera a linha do id

    //faz o shift de todas linhas subsequentes a linha excluída
    for (int i = removeIndex; i < newDim; ++i) {
        matrix->adjMatrix[i] = matrix->adjMatrix[i + 1];
    }

    for(int i = 0; i < newDim; ++i){
        // faz o shift das colunas
        for(int j = removeIndex; j < newDim; ++j){ 
            matrix->adjMatrix[i][j] = matrix->adjMatrix[i][j+1];
        }

        // realoca o tamanho de cada linha
        matrix->adjMatrix[i] = (PESO*)realloc(matrix->adjMatrix[i], (newDim * sizeof(PESO)));
        
        // verifica erro na realocacao
        if(matrix->adjMatrix[i] == NULL){
            printf("Erro na diminuição da matriz");
            exit(EXIT_FAILURE);    
        }
    }

    matrix->adjMatrix = (PESO**)realloc(matrix->adjMatrix, newDim * sizeof(PESO*));
    matrix->vertices--;
}

// Funcao para buscar o peso da aresta entre duas cidades
// na matriz de adjacência essa função é muito simples pq é literalmente só usar as cidades como indices da matriz
// portanto é uma operação O(1)
void buscarPesoArestaMatriz(Matrix* matrix, int x, int y){
    PESO pesoAresta = matrix->adjMatrix[x][y];
    if(pesoAresta > 0){
        printf("\nExiste aresta. Distancia: %d", pesoAresta);
    }else{
        printf("\nNão existe aresta.");
    }
}

// Funcao para alterar o peso da aresta entre duas cidades
// recebe as duas cidades como parametro e modifica sua distancia e o novo peso a ser adicionado
// assim como a funcao de buscar é O(1) pois vai direto na adjacencia informada pelos parametros
void alterarPesoArestaMatriz(Matrix* matrix, int x, int y, PESO novoPeso){
    matrix->adjMatrix[x][y] = novoPeso;
    matrix->adjMatrix[y][x] = novoPeso;
}

void addNodeToMatrix(Matrix *matrix, NodeCoord** nodeCoordArray, NodeCoord* newNode, int colunaAtual){
    int row = newNode->nodeId;
    //Caso estejamos adicionando um novo ponto, que nao está ainda na matriz, devemos realocar o tamanho da matriz
    if(row >= matrix->vertices){
        // a dimensao ja foi incrementada para gerar o id do novo 
        increaseMatrix(matrix);
    }

    PESO arestaAtual;
    // gambiarra pra funcao funcionar na insercao de novo nodo
    // o novo nodo precisa calcular todas as colunas novamente portanto sua colunaAtual será negativa para começar em 0 no loop
    if(colunaAtual < 0){
        matrix->adjMatrix[row][row] = 0;
    }else{
        matrix->adjMatrix[row][colunaAtual] = 0; // self adjacencia
    }

    for(int i = ++colunaAtual; i < matrix->vertices; i++){ //itera sobre cada nodo de nodeArray começa na proxima coluna para nao calcular a distancia dele pra ele mesmo
        //calcular distancia euclidiana
        arestaAtual = calculaDistanciaEuclidiana(newNode, nodeCoordArray[i]);
        //salvar na matriz de adjacencia
        matrix->adjMatrix[row][i] = arestaAtual;
        //salvar para a a outra direção
        matrix->adjMatrix[i][row] = arestaAtual;
    }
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
        free(matrix->adjMatrix[i]);
    }

    free(matrix->adjMatrix);

    free(matrix); //libera struct da matriz
}