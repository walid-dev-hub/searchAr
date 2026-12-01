#include <stdio.h>
#include <stdlib.h>
#include "generateur.h"

int main(int argc, char *argv[]){
    if (argc != 5) {
        fprintf(stderr, "usage : %s tailleAlph tailleTexte fichier graine\n", argv[0]);
        return 1;
    }
    srand((unsigned)atoi(argv[4]));
    generateurTexte(atoi(argv[1]), atoi(argv[2]), argv[3]);
    return 0;
}