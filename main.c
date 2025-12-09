#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void readTSP(FILE* fptr){
    char line[50];

    while(strcmp(fgets(line, 50, fptr), "NODE_COORD_SECTION\n") != 0); //Encontra NODE_COORD_SECTION

    while(strcmp(fgets(line, 50, fptr), "EOF\n")){
        char *tokPtr = strtok(line, " ");
        int tokCtr = 0;
        while(tokPtr != NULL){
            switch(tokCtr){
                case 0:
                    //node id
                    printf("\nNode id: %s", tokPtr);
                    break;
                case 1:
                    //coord x
                    printf("; x coord: %s", tokPtr);
                    break;
                case 2: 
                    //coord y
                    printf("; y coord: %s", tokPtr);
                    break;
            }
            ++tokCtr;
            tokPtr = strtok(NULL, " ");
        }
    }
}

void main(){
    FILE* tspFile = fopen("a280.tsp", "r");

    readTSP(tspFile);
}