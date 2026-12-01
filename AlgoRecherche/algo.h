#ifndef ALGO_H
#define ALGO_H
/*
_I : avec boucle interne
_R : avec boucle rapide 
_S : avec sentinelle 
_strncmp : fonction strcnmp
*/

int algoNaif_I(unsigned char *x,int m,unsigned char *y,int n);

int algoNaif_I_R(unsigned char *x,int m,unsigned char *y,int n);

int algoNaif_I_R_S(unsigned char *x,int m,unsigned char *y,int n);

int algoNaif_strncmp(unsigned char *x,int m,unsigned char *y,int n);

int algoNaif_strncmp_R(unsigned char *x,int m,unsigned char *y,int n);

int algoNaif_strncmp_R_S(unsigned char *x,int m,unsigned char *y,int n);

int algoMorrisPratt(unsigned char *x, int m, unsigned char *y, int n);

int algoKnuthMorrisPratt(unsigned char *x, int m, unsigned char *y, int n);

int algoBoyerMoore(unsigned char *x, int m, unsigned char *y, int n);

int algoHorspool(unsigned char *x, int m, unsigned char *y, int n);

int algoQuickSearch(unsigned char *x, int m, unsigned char *y, int n);

#endif 