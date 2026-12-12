# Pseudo-code Balas-Hammer (oral)

```
BalasHammer(A, P, C):
    b ← matrice nulle n×m ; Pr ← P ; Cr ← C
    lignes_actives ← {1..n} ; colonnes_actives ← {1..m}
    Tant que lignes_actives ≠ ∅ ET colonnes_actives ≠ ∅ :
        (pen_L, pen_C) ← CalculerPenalites(A, actives)
        (i, j)         ← ChoisirArete(A, pen_L, pen_C, Pr, Cr)
        q ← min(Pr[i], Cr[j])
        b[i][j] ← q ; Pr[i] ← Pr[i] − q ; Cr[j] ← Cr[j] − q
        Si Pr[i] = 0 : retirer i de lignes_actives
        Si Cr[j] = 0 : retirer j de colonnes_actives
    Retourner b

CalculerPenalites(A, actives):
    Pour chaque ligne active i :
        m1, m2 ← deux plus petits coûts de A[i][j], j colonne active
        pen_L[i] ← m2 − m1          (si une seule case active : m1)
    Idem pour chaque colonne active j → pen_C[j]

ChoisirArete(A, pen_L, pen_C, Pr, Cr):
    pmax ← max de toutes les pénalités ; afficher les lignes/colonnes qui l'atteignent
    Pour chaque ligne/colonne atteignant pmax :
        case_min ← case active de coût minimal (égalité → plus grande capacité)
        capacité ← min(Pr[i], Cr[j])
    Retourner la case_min de plus grande capacité (égalité → la première)
```
