#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "algo.h"
#include "fichier.h"

#define REPS 3

typedef int (*Algo)(unsigned char *, int, unsigned char *, int);
typedef struct { const char *nom; Algo f; } Entree;

static Entree algos[] = {
    {"naif_I", algoNaif_I},
    {"naif_I_R", algoNaif_I_R},
    {"naif_I_R_S", algoNaif_I_R_S},
    {"naif_strncmp", algoNaif_strncmp},
    {"naif_strncmp_R", algoNaif_strncmp_R},
    {"naif_strncmp_R_S", algoNaif_strncmp_R_S},
    {"MP", algoMorrisPratt},
    {"KMP", algoKnuthMorrisPratt},
    {"BM", algoBoyerMoore},
    {"Horspool", algoHorspool},
    {"QuickSearch", algoQuickSearch},
};
#define NB_ALGOS ((int)(sizeof(algos) / sizeof(algos[0])))

int main(void){
    int sigmas[] = {2, 4, 20, 70};
    int ms[] = {4, 5, 6, 7, 8, 9, 10, 15, 20, 30, 40, 50};
    int nbSigmas = (int)(sizeof(sigmas) / sizeof(sigmas[0]));
    int nbMs = (int)(sizeof(ms) / sizeof(ms[0]));

    unsigned char mots[NB_MOTS][LONG_MAX_MOT];
    int ref[NB_MOTS], res[NB_MOTS];
    char nom[64];

    printf("algo,sigma,m,temps_ms\n");

    for (int s = 0; s < nbSigmas; s++) {
        int n;
        snprintf(nom, sizeof nom, "texte_%d.txt", sigmas[s]);
        unsigned char *y = lireTexte(nom, &n);
        if (y == NULL) {
            fprintf(stderr, "lecture impossible : %s\n", nom);
            continue;
        }

        for (int q = 0; q < nbMs; q++) {
            int m = ms[q];
            snprintf(nom, sizeof nom, "mots_%d_%d.txt", sigmas[s], m);
            if (lireMots(nom, mots) != 0) {
                fprintf(stderr, "lecture impossible : %s\n", nom);
                continue;
            }

            for (int k = 0; k < NB_MOTS; k++)
                ref[k] = algoNaif_I(mots[k], m, y, n);

            for (int a = 0; a < NB_ALGOS; a++) {
                double meilleur = -1;
                for (int r = 0; r < REPS; r++) {
                    clock_t c0 = clock();
                    for (int k = 0; k < NB_MOTS; k++)
                        res[k] = algos[a].f(mots[k], m, y, n);
                    double t = (double)(clock() - c0) * 1000.0 / CLOCKS_PER_SEC;
                    if (meilleur < 0 || t < meilleur) meilleur = t;
                }

                /* vérification, hors chrono */
                for (int k = 0; k < NB_MOTS; k++)
                    if (res[k] != ref[k])
                        fprintf(stderr, "ERREUR %s sigma=%d m=%d mot %d : %d au lieu de %d\n",
                                algos[a].nom, sigmas[s], m, k, res[k], ref[k]);

                printf("%s,%d,%d,%.3f\n", algos[a].nom, sigmas[s], m, meilleur);
            }
        }
        free(y);
    }
    return 0;
}