#include <stdio.h>
#include <stdlib.h> 
#include <string.h> 
#include <stdbool.h>
#include "algo.h"
/*
_I : avec boucle interne
_R : avec boucle rapide 
_S : avec sentinelle 
_strncmp : fonction strcnmp
*/
static int boucleInterne(unsigned char *x,int m,unsigned char *y,int i){
    int j=0;
    while(j<m){
        if(x[j]==y[i+j]) j++;
        else break; 
    }
    if (j == m) return 1;
    else return 0;
}

static int boucleRapide(unsigned char c,unsigned char *y,int n,int m,int i){
    while(i<=n-m && c != y[i]){
        i++;
    }
    return i; 
}

static int boucleRapideSentinelle(unsigned char c,unsigned char *y,int i){
     while(c != y[i]){
        i++;
    }
    return i;    
}

static unsigned char * Sentinelle(unsigned char *y,int n,unsigned char *x){
    unsigned char *stl = malloc((n+1)*sizeof(unsigned char));
    memcpy(stl,y,n);
    stl[n]=x[0];
    return stl; 
}

static void freeSentinelle(unsigned char *stl){
    free(stl);
}

int algoNaif_I(unsigned char *x,int m,unsigned char *y,int n){
    int occ=0;
    for(int i=0;i<= n-m;i++){
        if( boucleInterne(x,m,y,i) == 1 ) occ++;
    }
    return occ; 
}

int algoNaif_I_R(unsigned char *x,int m,unsigned char *y,int n){
    int i=0,occ = 0;
    while(i<=n-m){
        i = boucleRapide(x[0],y,n,m,i);
        if(i<=n-m){
            if( boucleInterne(x,m,y,i) == 1 ) occ++;
        }
        i++;
    }
    return occ;
}

int algoNaif_I_R_S(unsigned char *x,int m,unsigned char *y,int n){
    int i=0,occ = 0;
    unsigned char *stl = Sentinelle(y,n,x);
    while(i<=n-m){
        i = boucleRapideSentinelle(x[0],stl,i);
        if(i<=n-m){
            if( boucleInterne(x,m,stl,i) == 1 ) occ++;
        }
        i++;
    }
    freeSentinelle(stl);
    return occ;
}

int algoNaif_strncmp(unsigned char *x,int m,unsigned char *y,int n){
    int occ=0;
    unsigned char *sousChaine; 
    for(int i=0;i<= n-m;i++){
        sousChaine = y+i;
        if( strncmp((char *)x,(char *)sousChaine,m) == 0 ) occ++;
    }
    return occ; 
}

int algoNaif_strncmp_R(unsigned char *x,int m,unsigned char *y,int n){
    int i=0,occ = 0;
    unsigned char *sousChaine; 
    while(i<=n-m){
        i = boucleRapide(x[0],y,n,m,i);
        if(i<=n-m){
            sousChaine = y+i;
            if( strncmp((char *)x,(char *)sousChaine,m) == 0 ) occ++;
        }
        i++;
    }
    return occ;
}

int algoNaif_strncmp_R_S(unsigned char *x,int m,unsigned char *y,int n){
    int i=0,occ = 0;
    unsigned char *sousChaine; 
    unsigned char *stl = Sentinelle(y,n,x);
    while(i<=n-m){
        i = boucleRapideSentinelle(x[0],stl,i);
        if(i<=n-m){
            sousChaine = stl+i;
            if( strncmp((char *)x,(char *)sousChaine,m) == 0 ) occ++;
        }
        i++;
    }
    freeSentinelle(stl);
    return occ;
}


static void tableBonPref(unsigned char *x, int m, int *bonPref){
    int i = 0;
    bonPref[0] = -1;
    for (int j = 1; j < m; j++) {
        bonPref[j] = i;
        while (i >= 0 && x[i] != x[j])
            i = bonPref[i];
        i++;
    }
    bonPref[m] = i;
}

static void tableMeilPref(unsigned char *x, int m, int *meilPref){
    int i = 0;
    meilPref[0] = -1;
    for (int j = 1; j < m; j++) {
        if (x[i] == x[j])
            meilPref[j] = meilPref[i];
        else {
            meilPref[j] = i;
            do {
                i = meilPref[i];
            } while (i >= 0 && x[i] != x[j]);
        }
        i++;
    }
    meilPref[m] = i;
}


int algoMorrisPratt(unsigned char *x, int m, unsigned char *y, int n){
    int i = 0, occ = 0;
    int *bonPref = malloc((m + 1) * sizeof(int));
    tableBonPref(x, m, bonPref);
    for (int j = 0; j < n; j++) {
        while (i >= 0 && x[i] != y[j])
            i = bonPref[i];
        i++;
        if (i == m) {
            occ++;
            i = bonPref[i];
        }
    }
    free(bonPref);
    return occ;
}

int algoKnuthMorrisPratt(unsigned char *x, int m, unsigned char *y, int n){
    int i = 0, occ = 0;
    int *meilPref = malloc((m + 1) * sizeof(int));
    tableMeilPref(x, m, meilPref);
    for (int j = 0; j < n; j++) {
        while (i >= 0 && x[i] != y[j])
            i = meilPref[i];
        i++;
        if (i == m) {
            occ++;
            i = meilPref[i];
        }
    }
    free(meilPref);
    return occ;
}

static void dernOcc(unsigned char *x, int m, int *dern){
    for (int a = 0; a < 256; a++)
        dern[a] = m;
    for (int i = 0; i <= m - 2; i++)
        dern[x[i]] = m - 1 - i;
}

static void suffixes(unsigned char *x, int m, int *suff){
    int f = 0, g = m - 1;
    suff[m - 1] = m;
    for (int i = m - 2; i >= 0; i--) {
        if (i > g && suff[i + m - 1 - f] < i - g)
            suff[i] = suff[i + m - 1 - f];
        else {
            if (i < g) g = i;
            f = i;
            while (g >= 0 && x[g] == x[g + m - 1 - f])
                g--;
            suff[i] = f - g;
        }
    }
}

static void bonSuffixes(int m, int *suff, int *bonSuff){
    int i = 0;
    for (int j = m - 2; j >= -1; j--) {
        if (j == -1 || suff[j] == j + 1) {
            while (i < m - 1 - j) {
                bonSuff[i] = m - 1 - j;
                i++;
            }
        }
    }
    for (int j = 0; j <= m - 2; j++)
        bonSuff[m - 1 - suff[j]] = m - 1 - j;
}

static void libererSuff(int *suff){
    free(suff);
}

static void libererBonSuff(int *bonSuff){
    free(bonSuff);
}

int algoBoyerMoore(unsigned char *x, int m, unsigned char *y, int n){
    int dern[256];
    int *suff = malloc(m * sizeof(int));
    int *bonSuff = malloc(m * sizeof(int));
    if (suff == NULL || bonSuff == NULL) {
        free(suff);
        free(bonSuff);
        return -1;
    }
    dernOcc(x, m, dern);
    suffixes(x, m, suff);
    bonSuffixes(m, suff, bonSuff);

    int occ = 0, j = m - 1;
    while (j < n) {
        int i = m - 1;
        while (i >= 0 && x[i] == y[j - m + 1 + i])
            i--;
        if (i < 0) {
            occ++;
            j += bonSuff[0];
        } else {
            int d1 = bonSuff[i];
            int d2 = dern[y[j - m + 1 + i]] - m + 1 + i;
            j += (d1 > d2) ? d1 : d2;
        }
    }
    libererSuff(suff);
    libererBonSuff(bonSuff);
    return occ;
}

int algoHorspool(unsigned char *x, int m, unsigned char *y, int n){
    int bmBc[256];
    int occ = 0, j = 0;
    dernOcc(x, m, bmBc);
    while (j <= n - m) {
        unsigned char c = y[j + m - 1];
        if (x[m - 1] == c && memcmp(x, y + j, m - 1) == 0)
            occ++;
        j += bmBc[c];
    }
    return occ;
}

static void preQsBc(unsigned char *x, int m, int *qsBc){
    for (int a = 0; a < 256; a++)
        qsBc[a] = m + 1;
    for (int i = 0; i < m; i++)
        qsBc[x[i]] = m - i;
}

int algoQuickSearch(unsigned char *x, int m, unsigned char *y, int n){
    int qsBc[256];
    int occ = 0, j = 0;
    preQsBc(x, m, qsBc);
    while (j <= n - m) {
        if (memcmp(x, y + j, m) == 0)
            occ++;
        j += qsBc[y[j + m]];
    }
    return occ;
}