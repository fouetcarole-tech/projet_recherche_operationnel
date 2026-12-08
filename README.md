# 🚚 Projet de Recherche Opérationnelle (SM502) — Résolution de Problèmes de Transport

**Établissement :** Efrei Paris (Semestre d'automne - Année 26/27 - S5)  
**Langage :** C  
**Équipe :** Carole, Jérôme, Lila, Rahma, Rayan et Skander  
**Date limite de rendu :** Samedi 12 décembre à 23h59  

## 📋 1. Présentation du Projet

L'objectif de ce projet est de concevoir et implémenter un programme en langage **C** permettant de résoudre des **problèmes de transport équilibrés** ($\sum_{i=1}^{n} P_i = \sum_{j=1}^{m} C_j$) afin de minimiser le coût total d'acheminement de marchandises entre $n$ fournisseurs et $m$ clients :

$$
\min \sum_{i=1}^{n} \sum_{j=1}^{m} a_{i,j} \times b_{i,j}
$$

Le programme implémente deux heuristiques de proposition initiale (**Nord-Ouest** et **Balas-Hammer**) suivies de l'algorithme d'optimisation exacte par la **méthode du marche-pied avec potentiel** (incluant la gestion de la dégénérescence via la théorie des graphes).

## 🛠️ 2. Résumé Détaillé du Projet (Étape par Étape)

### Étape 1 : Préparation des données et architecture logicielle
* **Création des fichiers d'entrée :** Saisie et vérification des 24 tableaux de contraintes fournis en annexe au format `.txt` (`prob1.txt` à `prob24.txt`).
* **Architecture modulaire en C :**
  * `transport.h` : Définition des structures (`Arete`, `ProblemeTransport`) et des prototypes.
  * `transport.c` : Implémentation de l'ensemble des algorithmes et outils de graphes.
  * `main.c` : Interface console interactive et mode de génération automatique des traces.
* **Gestion mémoire & Lecture :** Allocation dynamique des matrices (coûts $A$, quantités $B$, base booléenne `en_base`, coûts potentiels et marginaux) et libération propre sans fuite mémoire.
* **Affichage soigné :** Formatage strict des tableaux en console avec alignement dynamique des colonnes (condition critique du barème).

### Étape 2 : Algorithmes de Proposition Initiale
* **Calcul du coût total :** Fonction d'évaluation $\sum a_{i,j} \times b_{i,j}$.
* **Algorithme du Coin Nord-Ouest :** Remplissage séquentiel depuis la case $(1,1)$ en saturant ligne par ligne ou colonne par colonne.
* **Algorithme de Balas-Hammer (Pénalité maximale) :**
  1. Calcul des pénalités sur chaque ligne et colonne active (écart entre les deux plus petits coûts).
  2. Identification et affichage des lignes/colonnes de pénalité maximale.
  3. Sélection de l'arête de coût minimal et allocation maximale possible.

### Étape 3 : Méthode du Marche-Pied avec Potentiel
À chaque itération, le programme exécute le cycle suivant :
1. **Test d'acyclicité (Parcours en largeur - BFS) :** Vérification de l'absence de cycle dans le graphe biparti associé à la proposition. Si un cycle est détecté, affichage du cycle et **maximisation du transport** sur celui-ci ($\delta$) avec mise à jour des arêtes (et gestion du cas particulier $\delta = 0$).
2. **Test de connexité (Parcours en largeur - BFS) :** Vérification que la proposition forme un unique arbre couvrant ($n + m - 1$ arêtes). Si le graphe est non connexe, affichage des sous-graphes et ajout d'arêtes de base nulles (par coûts croissants) jusqu'à obtenir une base non dégénérée.
3. **Calcul des potentiels :** Résolution du système $u_i + v_j = a_{i,j}$ pour toutes les arêtes de la base (en fixant $u_1 = 0$) et affichage des vecteurs $u$ et $v$.
4. **Coûts potentiels et marginaux :** Affichage des deux tables et recherche du coût marginal strictement négatif le plus faible.
5. **Itération ou arrêt :** Si une arête améliorante existe, elle est ajoutée à la base et on boucle ; sinon, la solution optimale est atteinte.

### Étape 4 : Génération des 48 Traces d'Exécution
* Exécution automatisée des 24 problèmes avec **Nord-Ouest** puis **Balas-Hammer**.
* Sauvegarde des sorties consoles brutes au format imposé (`<Groupe>-<Equipe>-trace<N>-no.txt` et `<Groupe>-<Equipe>-trace<N>-bh.txt`).

### Étape 5 : Étude de la Complexité dans le Pire des Cas
* **Générateur aléatoire :** Création de problèmes carrés $n \times n$ équilibrés avec $n \in \{10, 40, 100, 400, 1000, 4000, 10000\}$.
* **Benchmarking (100 tirages par taille $n$) :** Mesure du temps CPU sur machine dédiée pour $\theta_{NO}(n)$, $\theta_{BH}(n)$, $t_{NO}(n)$ et $t_{BH}(n)$.
* **Analyse graphique et théorique :** Tracé des nuages de points, extraction des enveloppes supérieures (pire des cas), détermination des classes de complexité ($O(n^2)$, $O(n^3)$, etc.), calcul du ratio $\frac{t_{NO}+\theta_{NO}}{t_{BH}+\theta_{BH}}(n)$ et rédaction du rapport (4 pages max).

### Étape 6 : Rendu Moodle et Soutenance Orale
* Dépôt de l'archive complète sur Moodle avant le **12 décembre à 23h59**.
* Préparation du support de présentation (10 min strictes, **pseudo-code uniquement**, matrices et formules tapées) et entraînement aux questions individuelles (20 min).

## 👥 3. Répartition Équitable du Travail (6 Participants)

La répartition ci-dessous équilibre la charge technique (code C), la validation mathématique (graphes/algorithmes) et les livrables (traces, rapport de complexité, slides) afin que **chaque membre maîtrise l'intégralité du code pour l'oral**.

| Participant | Rôle Principal | Tâches Techniques & Livrables Assignés |
| :--- | :--- | :--- |
| **Carole** | Architecture, I/O & Intégration | • Création des 24 fichiers `prob1.txt` à `prob24.txt` et gestion du dépôt GitHub.<br>• Implémentation de la lecture fichier, allocation/libération mémoire et `main.c`.<br>• Automatisation de la génération des 48 traces d'exécution et vérifications finales Moodle. |
| **Jérôme** | Graphes & Détection de Cycles (BFS) | • Implémentation du parcours en largeur (`detecter_cycle_bfs`) et affichage des cycles.<br>• Implémentation de `maximiser_sur_cycle` (calcul de $\delta$, mise à jour et cas $\delta = 0$).<br>• Rédaction des pseudo-codes des fonctions de graphes pour les diapositives. |
| **Lila** | Connexité & Dégénérescence | • Implémentation du test de connexité (`est_connexe_bfs`) et affichage des sous-graphes.<br>• Implémentation de `rendre_connexe` (ajout d'arêtes par coûts croissants).<br>• Réalisation des supports visuels (diapositives de soutenance, schémas et matrices). |
| **Rahma** | Heuristique Balas-Hammer | • Implémentation complète de `balas_hammer`, `calculer_penalites` et `choisir_arete_balas`.<br>• Validation manuelle des résultats sur les problèmes de l'annexe (ex. problèmes dégénérés ou à coûts prohibitifs comme le 18).<br>• Rédaction du pseudo-code de Balas-Hammer pour l'oral. |
| **Rayan** | Marche-Pied, Potentiels & Affichage | • Implémentation de `calculer_potentiels`, `trouver_arete_ameliorante` et de la boucle `marche_pied`.<br>• Développement des fonctions d'affichage aligné des matrices (`afficher_matrice_couts`, `afficher_proposition`, `afficher_tables_couts`). |
| **Skander** | Nord-Ouest & Étude de Complexité | • Implémentation de `nord_ouest`, `calculer_cout_total` et du générateur aléatoire (`generer_probleme_aleatoire`).<br>• Exécution des benchmarks CPU (100 tirages par taille $n$), tracé des courbes (enveloppes supérieures, ratios) et rédaction du rapport de complexité (4 pages max). |

## 📂 4. Arborescence du Dépôt

```text
├── src/
│   ├── main.c
│   ├── transport.h
│   └── transport.c
├── problemes/
│   ├── prob1.txt
│   └── ... (jusqu'à prob24.txt)
├── traces/
│   ├── <Groupe>-<Equipe>-trace1-no.txt
│   ├── <Groupe>-<Equipe>-trace1-bh.txt
│   └── ... (48 fichiers de traces au total)
├── docs/
│   ├── Rapport_Complexite.pdf
│   └── Presentation_Orale.pdf
└── README.md
```
