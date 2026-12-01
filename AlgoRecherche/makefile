CC     = gcc
CFLAGS = -O2 -Wall -Wextra

all: bench genTexte genMots

bench: algo.c fichier.c main.c algo.h fichier.h
	$(CC) $(CFLAGS) -o bench algo.c fichier.c main.c

genTexte: generateur.c genTexte.c generateur.h
	$(CC) $(CFLAGS) -o genTexte generateur.c genTexte.c

genMots: generateur.c genMots.c generateur.h
	$(CC) $(CFLAGS) -o genMots generateur.c genMots.c

donnees: genTexte genMots
	mkdir -p data
	cd data && bash ../generateur.sh

mesures: bench
	mkdir -p courbes
	cd data && ../bench > ../courbes/resultats.csv

courbes:
	python3 courbes.py

clean:
	rm -f bench genTexte genMots

cleandonnees:
	rm -f data/*.txt courbes/*

.PHONY: all donnees mesures courbes clean cleandonnees