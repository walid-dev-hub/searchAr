#!/bin/bash
for s in 2 4 20 70; do
  ../genTexte $s 500000 texte_$s.txt 42
  for m in 4 5 6 7 8 9 10 15 20 30 40 50; do
    ../genMots 100 $m $s mots_${s}_${m}.txt $((s*100+m))
  done
done