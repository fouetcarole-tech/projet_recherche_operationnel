# 🚚 Projet de Recherche Opérationnelle (SM502) — Résolution de Problèmes de Transport

**Établissement :** Efrei Paris (Semestre d'automne - Année 26/27 - S5)  
**Langage :** C  
**Équipe :** Carole, Jérôme, Lila, Rahma et Rayan  
**Date limite de rendu :** Samedi 12 décembre à 23h59

---

## 📋 1. Présentation du Projet

L'objectif de ce projet est de concevoir et implémenter un programme en langage **C** permettant de résoudre des **problèmes de transport équilibrés** ($\sum_{i=1}^{n} P_i = \sum_{j=1}^{m} C_j$) afin de minimiser le coût total d'acheminement de marchandises entre $n$ fournisseurs et $m$ clients :

$$\min \sum_{i=1}^{n} \sum_{j=1}^{m} a_{i,j} \times b_{i,j}$$

Le programme implémente deux heuristiques de proposition initiale (**Nord-Ouest** et **Balas-Hammer**) suivies de l'algorithme d'optimisation exacte par la **méthode du marche-pied avec potentiel** (incluant la gestion de la dégénérescence via la théorie des graphes).

---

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

---

## 👥 3. Répartition Équitable du Travail (5 Participants)

La répartition ci-dessous équilibre la charge technique (code C), la validation mathématique (graphes/algorithmes) et les livrables (traces, rapport de complexité, slides) afin que **chaque membre maîtrise l'intégralité du code pour l'oral**.

| Participant | Rôle Principal | Tâches Techniques & Livrables Assignés |
| :--- | :--- | :--- |
| **Carole** *(Cheffe de projet & Architecture)* | **Structure, I/O, Affichage & Intégration** | • Mise en place du dépôt GitHub, de `transport.h` et de l'architecture globale (`main.c`).<br>• Codage de la lecture des fichiers (`lire_probleme`), allocation/libération mémoire.<br>• Développement des fonctions d'affichage alignées (condition critique du barème).<br>• Création et vérification des fichiers `prob1.txt` à `prob8.txt`.<br>• Coordination des merges et génération finale des 48 traces d'exécution. |
| **Jérôme** | **Algorithmes Initiaux (Nord-Ouest & Balas-Hammer)** | • Implémentation du calcul du coût total (`calculer_cout_total`).<br>• Codage complet de l'algorithme **Nord-Ouest** (`nord_ouest`).<br>• Codage complet de **Balas-Hammer** (`balas_hammer`, calcul des pénalités, sélection de l'arête et affichages associés).<br>• Création et vérification des fichiers `prob9.txt` à `prob16.txt`.<br>• Rédaction des pseudo-codes des algorithmes initiaux pour les slides. |
| **Lila** | **Théorie des Graphes (BFS, Cycles & Connexité)** | • Implémentation du parcours en largeur pour la **détection de cycles** (`detecter_cycle_bfs`) et affichage des cycles.<br>• Implémentation du test de **connexité** (`est_connexe_bfs`), affichage des sous-graphes et complétion de l'arbre (`rendre_connexe`).<br>• Création et vérification des fichiers `prob17.txt` à `prob24.txt`.<br>• Rédaction des pseudo-codes des parcours BFS pour la présentation orale. |
| **Rahma** | **Marche-Pied, Potentiels & Optimisation** | • Implémentation du calcul des potentiels $u_i, v_j$ (`calculer_potentiels`).<br>• Codage de la recherche d'arête améliorante (`trouver_arete_ameliorante`).<br>• Implémentation de la **maximisation sur cycle** (`maximiser_sur_cycle`) et gestion des améliorations (boucle multi-cycles et cas $\delta = 0$).<br>• Assemblage de la boucle principale `marche_pied` et tests unitaires sur les 24 problèmes. |
| **Rayan** | **Étude de Complexité & Rapport Scientifique** | • Codage du générateur de problèmes aléatoires carrés (`generer_probleme_aleatoire`).<br>• Implémentation du module de mesure des temps CPU (`lancer_etude_complexite`) et export CSV.<br>• Exécution des 100 tirages par taille $n$ et tracé des 6 nuages de points + ratio comparatif.<br>• Rédaction du **rapport d'analyse de complexité** (4 pages max) et synthèse des courbes pour l'oral. |

---

## 📁 4. Arborescence du Dépôt

```text
.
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
│   └── ... (48 fichiers au total)
├── docs/
│   ├── Rapport_Complexite.pdf
│   └── Presentation_Orale.pdf
└── README.md
```

---

## ⚙️ 5. Compilation et Exécution

Depuis la racine du projet :

```bash
# Compilation avec les warnings activés et optimisation
gcc -Wall -Wextra -O2 src/main.c src/transport.c -o solveur_transport

# Exécution
./solveur_transport
```
