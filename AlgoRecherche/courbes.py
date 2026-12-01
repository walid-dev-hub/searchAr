import pandas as pd
import matplotlib
matplotlib.use("Agg")          # pas besoin d'écran, écrit directement les PNG
import matplotlib.pyplot as plt

ORDRE = ["naif_I", "naif_I_R", "naif_I_R_S",
         "naif_strncmp", "naif_strncmp_R", "naif_strncmp_R_S",
         "MP", "KMP", "BM", "Horspool", "QuickSearch"]

d = pd.read_csv("courbes/resultats.csv")

for s in sorted(d.sigma.unique()):
    plt.figure(figsize=(9, 6))
    g = d[d.sigma == s]
    for a in ORDRE:
        h = g[g.algo == a]
        style = "--" if a.startswith("naif") else "-"
        plt.plot(h.m, h.temps_ms, marker="o", ms=3, linestyle=style, label=a)
    plt.title(f"Alphabet de taille {s} (texte de 500 000 caractères, 100 mots)")
    plt.xlabel("longueur du mot m")
    plt.ylabel("temps pour 100 recherches (ms)")
    plt.grid(True)
    plt.legend(fontsize=7, ncol=2)
    plt.savefig(f"courbes/courbe_sigma_{s}.png", dpi=150, bbox_inches="tight")
    plt.close()