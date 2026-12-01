#include <stdio.h>
#include <stdlib.h>
#include "generateur.h"

int main(int argc, char *argv[]){
    if (argc != 6) {
        fprintf(stderr, "usage : %s nbMots longueur tailleAlph fichier graine\n", argv[0]);
        return 1;
    }
    srand((unsigned)atoi(argv[5]));
    return generateurMots(atoi(argv[1]), atoi(argv[2]), atoi(argv[3]), argv[4]) == 0 ? 0 : 1;
}