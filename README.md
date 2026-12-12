# 🚚 Projet de Recherche Opérationnelle (SM502) — Résolution de problèmes de transport

**Établissement :** Efrei Paris (semestre d'automne, année 26/27, S5)  
**Langage :** C  
**Équipe :** Carole, Jérôme, Lila, Rahma, Rayan et Skander  
**Rendu :** samedi 12 décembre, 23h59, sur Moodle (dossier `2-4`)

## 📋 1. Présentation

Le programme résout des **problèmes de transport équilibrés** ($\sum_{i=1}^{n} P_i = \sum_{j=1}^{m} C_j$) en minimisant le coût total :

$$
\min \sum_{i=1}^{n} \sum_{j=1}^{m} a_{i,j} \times b_{i,j}
$$

Il construit une proposition initiale par **Nord-Ouest** ou **Balas-Hammer**, puis l'améliore jusqu'à l'optimum par la **méthode du marche-pied avec potentiel**, avec gestion des cycles et de la dégénérescence par parcours en largeur.

## 📂 2. Contenu du rendu

```text
2-4/
├── README.md
├── src/
│   ├── main.c          menu, génération des 48 traces
│   ├── transport.h     structures (Arete, ProblemeTransport) et prototypes
│   └── transport.c     tous les algorithmes, découpés par partie (un auteur par partie)
├── probleme/
│   └── probleme_1.txt … probleme_24.txt   les 24 problèmes de l'annexe
├── trace/
│   └── 2-4-trace1-no.txt … 2-4-trace24-bh.txt   les 48 traces (24 × Nord-Ouest et Balas-Hammer)
└── docs/
    ├── Rapport_Complexite.pdf   rapport sur la complexité (4 pages max)
    ├── resultats.csv            mesures brutes de l'étude de complexité
    ├── graphiques.py            script qui trace les graphiques à partir de resultats.csv
    ├── nuages.png, enveloppes.png, ratio.png
    └── Presentation_Orale.pptx, Presentation_Orale.pdf
```

Format d'un fichier problème (comme dans le sujet) : `n m`, puis une ligne par fournisseur (`a(i,1) … a(i,m) Pi`), puis la ligne des commandes.

## ⚙️ 3. Compiler et lancer

Le programme se lance **depuis le dossier `src/`**, car il lit `../probleme/` et écrit dans `../trace/`.

```bash
cd src
gcc main.c transport.c -o transport
./transport
```

Il compile sous Linux et sous Windows (MinGW, terminal Git Bash ou VS Code). Les avertissements `ignoring return value of fscanf` sont sans conséquence.

Menu :
1. **Résoudre un problème** (1 à 24) avec Nord-Ouest ou Balas-Hammer, avec tout le déroulé à l'écran ;
2. **Générer les 48 traces** dans `trace/` ;
3. **Étude de complexité** : on choisit n et le nombre de tirages, les résultats sont ajoutés à `resultats.csv`.

Le nom des traces (`2-4`) est défini une seule fois en haut de `main.c` (`GROUPE_EQUIPE`).

## 🛠️ 4. Ce que fait le programme

### Propositions initiales
* **Nord-Ouest** : remplissage depuis la case (1,1) ; on avance d'une ligne quand la provision est épuisée, d'une colonne quand la commande est satisfaite.
* **Balas-Hammer** : pénalité de chaque ligne et colonne (écart entre les deux plus petits coûts), affichage des lignes/colonnes de pénalité maximale, remplissage de la case de coût minimal avec la plus grande quantité possible.
* **Coût total** : $\sum a_{i,j} \times b_{i,j}$.

### Marche-pied avec potentiel, à chaque itération
1. **Cycles** (parcours en largeur) : tant qu'un cycle existe, il est affiché, le transport est maximisé dessus (conditions sur δ affichées, arêtes supprimées affichées).
2. **Proposition et coût total**, puis **test de dégénérescence** (nombre d'arêtes comparé à n + m − 1).
3. **Connexité** (parcours en largeur) : si la proposition n'est pas connexe, affichage des sous-graphes et ajout d'arêtes de quantité nulle, par coûts croissants, jusqu'à obtenir un arbre.
4. **Potentiels** : $u_i + v_j = a_{i,j}$ sur la base avec $u_1 = 0$, puis tables des **coûts potentiels** et des **coûts marginaux** $d_{i,j} = a_{i,j} - (u_i + v_j)$.
5. Si un coût marginal est strictement négatif, la meilleure **arête améliorante** est ajoutée et on recommence ; sinon la proposition est **optimale**.

### Améliorations du sujet (partie 2.3)
* **Amélioration 1** (relancer détection de cycle et maximisation jusqu'à une proposition acyclique, puis seulement la connexité) : **faite**.
* **Amélioration 2** (cas δ = 0) : **variante**. Le cas est détecté et affiché ; on retire de la base une case « − » du cycle à quantité nulle au lieu des dernières arêtes ajoutées par le test de connexité.

## ✅ 5. Vérifications effectuées

* Les **24 problèmes** sont résolus avec les deux propositions initiales : Nord-Ouest et Balas-Hammer donnent toujours le **même coût**, égal à l'optimum calculé par un solveur de programmation linéaire indépendant.
* Toutes les tables des 48 traces sont **alignées** (aucune colonne décalée).
* **Mémoire** : aucune erreur ni fuite (valgrind).
* 12 propositions Nord-Ouest sur 24 sont dégénérées et correctement complétées.

| Pb | Coût optimal | Pb | Coût optimal | Pb | Coût optimal | Pb | Coût optimal |
|---:|---:|---:|---:|---:|---:|---:|---:|
| 1 | 3 000 | 7 | 16 000 | 13 | 2 410 | 19 | 9 999 |
| 2 | 2 000 | 8 | 17 600 | 14 | 1 840 | 20 | 15 100 |
| 3 | 33 000 | 9 | 5 700 | 15 | 760 | 21 | 1 800 |
| 4 | 12 700 | 10 | 54 000 | 16 | 6 800 | 22 | 26 020 |
| 5 | 425 | 11 | 279 150 | 17 | 2 400 | 23 | 9 900 |
| 6 | 2 880 | 12 | 154 400 | 18 | 3 920 | 24 | 17 460 |

## 📈 6. Étude de la complexité

* Générateur conforme au sujet : problèmes n × n, $a_{i,j}$ et $temp_{i,j}$ aléatoires dans [1, 100], $P_i = \sum_j temp_{i,j}$, $C_j = \sum_i temp_{i,j}$.
* Mesure du temps CPU de $\theta_{NO}$, $\theta_{BH}$, $t_{NO}$, $t_{BH}$ sur le **même** problème à chaque tirage ; pendant les mesures, les affichages sont coupés pour ne mesurer que le calcul.
* Graphiques : `python docs/graphiques.py docs/resultats.csv`.
* Résultats, classes de complexité et limites (tailles 4000 et 10 000 non mesurées) : voir `docs/Rapport_Complexite.pdf`.

## 👥 7. Répartition du travail

Chaque partie de `transport.c` porte le nom de son auteur.

| Participant | Partie | Fonctions |
| :--- | :--- | :--- |
| **Carole** | 1 · Architecture, lecture, mémoire, menu | `lire_probleme`, `liberer_probleme`, `reinitialiser_solution`, `main.c`, génération des traces |
| **Jérôme** | 2 · Cycles | `detecter_cycle_bfs`, `maximiser_sur_cycle` (δ, cas δ = 0) |
| **Lila** | 3 · Connexité et dégénérescence | `est_connexe_bfs`, `afficher_sous_graphes`, `rendre_connexe`, `traiter_connexite` ; diapositives |
| **Rahma** | 4 · Balas-Hammer | `balas_hammer`, `calculer_penalites`, `choisir_arete_balas` |
| **Rayan** | 5 · Marche-pied et affichage | `calculer_potentiels`, `trouver_arete_ameliorante`, `marche_pied`, fonctions d'affichage |
| **Skander** | 6 · Nord-Ouest et complexité | `nord_ouest`, `calculer_cout_total`, `generer_probleme_aleatoire`, `lancer_etude_complexite`, rapport |

## 🎤 8. Oral

Présentation de 10 minutes (`docs/Presentation_Orale.pptx`) : pseudo-code uniquement, formules et matrices tapées, une diapositive de bilan des fonctions. Questions individuelles ensuite (20 minutes) : chacun doit maîtriser l'ensemble du code.
