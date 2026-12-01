#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "fichier.h"

/* Lit tout le fichier en mémoire. Retourne NULL en cas d'erreur.
   Le tampon fait n+1 octets, terminé par '\0' (à libérer avec free). */
unsigned char *lireTexte(const char *nom, int *n){
    FILE *f = fopen(nom, "rb");
    if (f == NULL) return NULL;
    if (fseek(f, 0, SEEK_END) != 0) { fclose(f); return NULL; }
    long t = ftell(f);
    if (t < 0) { fclose(f); return NULL; }
    rewind(f);
    unsigned char *buf = malloc(t + 1);
    if (buf == NULL) { fclose(f); return NULL; }
    if (fread(buf, 1, t, f) != (size_t)t) {
        free(buf);
        fclose(f);
        return NULL;
    }
    buf[t] = '\0';
    *n = (int)t;
    fclose(f);
    return buf;
}

/* Lit NB_MOTS mots, un par ligne, sans le '\n'. Retourne 0 si OK, -1 sinon. */
int lireMots(const char *nom, unsigned char mots[][LONG_MAX_MOT]){
    FILE *f = fopen(nom, "r");
    if (f == NULL) return -1;
    for (int k = 0; k < NB_MOTS; k++) {
        if (fgets((char *)mots[k], LONG_MAX_MOT, f) == NULL) {
            fclose(f);
            return -1;
        }
        mots[k][strcspn((char *)mots[k], "\n")] = '\0';
    }
    fclose(f);
    return 0;
}