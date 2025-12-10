#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef int PESO;

int DIMENSION;

typedef struct{
    int nodeId;
    int x;
    int y;
} NodeCoord;

// Estrutura para armazenar a Matrix de Adjacencia
typedef struct{ 
    int vertices;
    PESO **adjMatrix;
} Matrix;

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

// Funcao para alocar a lista de todos nodes
// Será utilizada para gerar a matriz de adjacencia a partir do calculo da distancia euclidiana
NodeCoord** createNodeCoordArray(){
    NodeCoord** nodeCoordArray = (NodeCoord**)malloc(DIMENSION * sizeof(NodeCoord*)); // aloca um array para armazenar todos nodeCoords
    return nodeCoordArray;
}

// Funcao para liberar array de coordenadas
void freeNodeCoordArray(NodeCoord** nodeCoordArray){
    printf("Liberando Array das coordenadas...");
    for(int i = 0; i < DIMENSION; i++){
        free(nodeCoordArray[i]);
    }

    free(nodeCoordArray);
}

// Funcao para alocar a matriz de adjacencia
Matrix* createMatrix(){ //dimension = numero de vertices
    Matrix *newMatrix = (Matrix*)malloc(sizeof(Matrix));
    newMatrix->vertices = DIMENSION;

    newMatrix->adjMatrix = (PESO**)malloc(DIMENSION * sizeof(PESO*)); //aloca espaço para cada peso de aresta
    for(int i = 0; i < DIMENSION; i++) {
        newMatrix->adjMatrix[i] = (PESO*)calloc(DIMENSION, sizeof(PESO));
    } 

    return newMatrix;
}

Lista* createLista(){
    Lista *newLista = (Lista*)malloc(sizeof(Lista));
    newLista->vertices = DIMENSION;

    newLista->adj = (Vertice*)malloc(DIMENSION * sizeof(Vertice));

    return newLista;
}

PESO calculaDistanciaEuclidiana(NodeCoord* nodePai, NodeCoord* nodeFilho){
    PESO pesoAresta = 0;

    pesoAresta = sqrt((nodeFilho->x - nodePai->x) * (nodeFilho->x - nodePai->x)  
                    + (nodeFilho->y - nodePai->y) * (nodeFilho->y - nodePai->y));

    return pesoAresta;
}

// Função para adicionar aresta a matriz
// Recebe a coluna atual para fazer apenas a parte superior e espelhar para a diagonal inferior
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

// Function to display the adjacency matrix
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
    printf("Liberando memória da matriz de adjacência...");
    for(int i = 0; i<matrix->vertices; i++){
        for(int j = 0; j < matrix->vertices; j ++){
            free(&matrix->adjMatrix[i][j]); // libera cada vertice
        }
    }

    free(matrix); //libera struct da matriz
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

    NodeCoord** nodeCoordArray = createNodeCoordArray();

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
    FILE* tspFile = fopen("C:\\Users\\bernardo.robaina\\Documents\\UFPel\\c\\AED2\\PraticoGrafos\\a280.tsp", "r");

    Matrix* adjMatrix;

    NodeCoord** nodeCoordArray =  readTSP(tspFile); // volta com o nodeCoordArray preenchido para realizar as inserções

    // Matriz
    adjMatrix = createMatrix(); // calcula o tamanho do arquivo a partir do tamanho do array gerado para armazenar as coord

    fillAdjMatrix(adjMatrix, nodeCoordArray);

    displayAdjMatrix(adjMatrix);

    //Lista

    Lista* adjLista = createLista();

    fillListaAdj(adjLista, nodeCoordArray);

    displayAdjList(adjLista);

    free(adjMatrix);
    free(nodeCoordArray);
}