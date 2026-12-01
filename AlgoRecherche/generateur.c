#include <stdio.h>
#include <stdlib.h> 
#include "generateur.h"

static double nbAleatoire(void){
    return rand() / (RAND_MAX + 1.);
}

static int nbAleatoireEntre(int min, int max){
    return (int)(nbAleatoire() * (max - min + 1)) + min;
}

static char lettreAleatoire(int tailleAlph){
    return (char)nbAleatoireEntre(48, 48 + tailleAlph - 1);
}

void generateurTexte(int tailleAlph,int tailleText,char *fichier){
    FILE *file = fopen(fichier,"w");
    for(int i=0 ;i<tailleText;i++){
        fputc(lettreAleatoire(tailleAlph),file);
    }
    if(fclose(file) == EOF) printf("Erreur lors de la fermeture de fichier");
}

int generateurMots(int nbMots, int longueur, int tailleAlph, const char *fichier){
    FILE *file = fopen(fichier, "w");
    for (int k = 0; k < nbMots; k++) {
        for (int i = 0; i < longueur; i++)
            fputc(lettreAleatoire(tailleAlph), file);
        fputc('\n', file);
    }
    if(fclose(file) == EOF) printf("Erreur lors de la fermeture de fichier");
    return 0;
}
