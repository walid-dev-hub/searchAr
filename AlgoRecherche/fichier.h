#ifndef FICHIER_H
#define FICHIER_H

#define NB_MOTS 100
#define LONG_MAX_MOT 64

unsigned char *lireTexte(const char *nom, int *n);
int lireMots(const char *nom, unsigned char mots[][LONG_MAX_MOT]);

#endif