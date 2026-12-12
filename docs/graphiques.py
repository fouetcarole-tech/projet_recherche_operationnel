# Graphiques de l'etude de complexite (sujet, partie 3.3)
# Usage : python graphiques.py resultats.csv
# Produit dans le dossier courant :
#   nuages.png     les 6 nuages de points (100 valeurs par n)
#   enveloppes.png les enveloppes superieures (pire des cas) en echelle log-log
#   ratio.png      le rapport (t_NO + theta_NO) / (t_BH + theta_BH)
# et affiche la pente log-log de chaque enveloppe (temps ~ n^pente).
import csv
import sys
from collections import defaultdict

import matplotlib
matplotlib.use("Agg")
import matplotlib.pyplot as plt
import numpy as np

fichier = sys.argv[1] if len(sys.argv) > 1 else "resultats.csv"
donnees = defaultdict(lambda: defaultdict(list))
with open(fichier) as f:
    for ligne in csv.DictReader(f):
        n = int(ligne["n"])
        tno, tbh = float(ligne["t_NO"]), float(ligne["t_BH"])
        thno, thbh = float(ligne["theta_NO"]), float(ligne["theta_BH"])
        d = donnees[n]
        d["theta_NO"].append(thno)
        d["theta_BH"].append(thbh)
        d["t_NO"].append(tno)
        d["t_BH"].append(tbh)
        d["theta_NO + t_NO"].append(thno + tno)
        d["theta_BH + t_BH"].append(thbh + tbh)
        d["ratio"].append((thno + tno) / (thbh + tbh))

tailles = sorted(donnees)
series = ["theta_NO", "theta_BH", "t_NO", "t_BH", "theta_NO + t_NO", "theta_BH + t_BH"]
titres = {
    "theta_NO": r"$\theta_{NO}(n)$", "theta_BH": r"$\theta_{BH}(n)$",
    "t_NO": r"$t_{NO}(n)$", "t_BH": r"$t_{BH}(n)$",
    "theta_NO + t_NO": r"$(\theta_{NO}+t_{NO})(n)$",
    "theta_BH + t_BH": r"$(\theta_{BH}+t_{BH})(n)$",
}

# 1. Nuages de points
fig, axes = plt.subplots(2, 3, figsize=(13, 7.5))
for ax, s in zip(axes.flat, series):
    for n in tailles:
        v = donnees[n][s]
        ax.scatter([n] * len(v), v, s=8, alpha=0.45, color="#2a5d9f")
    ax.set_xscale("log")
    ax.set_yscale("log")
    ax.set_title(titres[s])
    ax.set_xlabel("n")
    ax.set_ylabel("temps CPU (s)")
    ax.grid(True, which="both", alpha=0.25)
fig.tight_layout()
fig.savefig("nuages.png", dpi=150)

# 2. Enveloppes superieures (maximum sur les tirages) et pente log-log
fig, ax = plt.subplots(figsize=(8, 5.5))
print("Pente log-log de l'enveloppe superieure (temps ~ n^pente) :")
for s in series:
    maxi = [max(donnees[n][s]) for n in tailles]
    ax.plot(tailles, maxi, marker="o", label=titres[s])
    # pente calculee sur les tailles >= 40 (n = 10 est domine par les couts fixes)
    xs = [n for n in tailles if n >= 40]
    ys = [max(donnees[n][s]) for n in xs]
    if len(xs) >= 2 and min(ys) > 0:
        pente = np.polyfit(np.log(xs), np.log(ys), 1)[0]
        print(f"  {s:18s} : {pente:.2f}")
ax.set_xscale("log")
ax.set_yscale("log")
ax.set_xlabel("n")
ax.set_ylabel("temps CPU maximal (s)")
ax.set_title("Complexité dans le pire des cas (enveloppes supérieures)")
ax.grid(True, which="both", alpha=0.25)
ax.legend()
fig.tight_layout()
fig.savefig("enveloppes.png", dpi=150)

# 3. Rapport (t_NO + theta_NO) / (t_BH + theta_BH)
fig, ax = plt.subplots(figsize=(8, 5))
for n in tailles:
    v = donnees[n]["ratio"]
    ax.scatter([n] * len(v), v, s=8, alpha=0.4, color="#2a5d9f")
ax.plot(tailles, [max(donnees[n]["ratio"]) for n in tailles], marker="o",
        color="#f08a24", label="valeur maximale")
ax.axhline(1, color="grey", lw=1, ls="--")
ax.set_xscale("log")
ax.set_xlabel("n")
ax.set_ylabel(r"$(t_{NO}+\theta_{NO}) \,/\, (t_{BH}+\theta_{BH})$")
ax.set_title("Comparaison Nord-Ouest / Balas-Hammer")
ax.grid(True, which="both", alpha=0.25)
ax.legend()
fig.tight_layout()
fig.savefig("ratio.png", dpi=150)

print("\nResume par taille (max sur les tirages, en secondes) :")
for n in tailles:
    d = donnees[n]
    print(f"  n = {n:5d} ({len(d['t_NO'])} tirages) : "
          + ", ".join(f"{s} = {max(d[s]):.3g}" for s in series)
          + f", ratio max = {max(d['ratio']):.2f}")
