#ifndef TRANSPORT_H
#define TRANSPORT_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <limits.h>
#include <time.h>

// Constante pour representer l'infini lors de la recherche de minimums
#define INFINI INT_MAX

// Fichiers speciaux : la console et la "poubelle" (differents sous Windows et Linux)
#ifdef _WIN32
#define FICHIER_CONSOLE "CON"
#define FICHIER_VIDE "NUL"
#else
#define FICHIER_CONSOLE "/dev/tty"
#define FICHIER_VIDE "/dev/null"
#endif

// Represente une case (arete) du tableau de transport
typedef struct {
    int i; // Indice du fournisseur (0 a n-1)
    int j; // Indice du client (0 a m-1)
} Arete;

// Structure principale contenant toutes les donnees et l'etat d'un probleme
typedef struct {
    int n;                  // Nombre de fournisseurs
    int m;                  // Nombre de clients

    int* P;                 // Tableau des provisions (taille n)
    int* C;                 // Tableau des commandes (taille m)

    int** A;                // Matrice des couts unitaires (n x m)
    int** B;                // Proposition de transport : quantites transportees (n x m)
    bool** en_base;         // Indique si la case (i,j) appartient a l'arbre de base (n x m)

    int* u;                 // Potentiels des fournisseurs (taille n)
    int* v;                 // Potentiels des clients (taille m)
    int** couts_potentiels; // Matrice u[i] + v[j] (n x m)
    int** couts_marginaux;  // Matrice A[i][j] - (u[i] + v[j]) (n x m)
} ProblemeTransport;


// PARTIE 1 : Carole - Architecture, lecture fichier, memoire

ProblemeTransport* lire_probleme(const char* nom_fichier);
void liberer_probleme(ProblemeTransport* pb);
void reinitialiser_solution(ProblemeTransport* pb);


// PARTIE 2 : Jerome - Detection de cycles (BFS) et maximisation sur cycle

bool detecter_cycle_bfs(const ProblemeTransport* pb, Arete* cycle, int* taille_cycle);
double maximiser_sur_cycle(ProblemeTransport* pb, const Arete* cycle, int taille_cycle);


// PARTIE 3 : Lila - Connexite et degenerescence

bool est_connexe_bfs(const ProblemeTransport* pb, int* composantes);
int rendre_connexe(ProblemeTransport* pb, Arete* aretes_ajoutees);
int compter_aretes_base(const ProblemeTransport* pb);
bool est_degeneree(const ProblemeTransport* pb);
int nombre_composantes(const ProblemeTransport* pb, const int* composantes);
void afficher_sous_graphes(const ProblemeTransport* pb, const int* composantes);
int rendre_connexe_en_evitant(ProblemeTransport* pb, Arete* aretes_ajoutees, const Arete* interdites, int nb_interdites);
void afficher_aretes_ajoutees(const ProblemeTransport* pb, const Arete* aretes_ajoutees, int nb);
int traiter_connexite(ProblemeTransport* pb, Arete* aretes_ajoutees, bool afficher_details);


// PARTIE 4 : Rahma - Heuristique de Balas-Hammer

extern bool affichage_bh;   // interrupteur : false = Balas-Hammer n'affiche rien
void balas_hammer(ProblemeTransport* pb);
void calculer_penalites(const ProblemeTransport* pb, const bool* ligne_dispo, const bool* col_dispo, int* pen_lignes, int* pen_cols);
void choisir_arete_balas(const ProblemeTransport* pb, const bool* ligne_dispo, const bool* col_dispo, const int* pen_lignes, const int* pen_cols, int* best_i, int* best_j);


// PARTIE 5 : Rayan - Marche-pied, potentiels et affichage aligne

void afficher_matrice_couts(const ProblemeTransport* pb);
void afficher_proposition(const ProblemeTransport* pb);
void afficher_potentiels(const ProblemeTransport* pb);
void afficher_tables_couts(const ProblemeTransport* pb);
void marche_pied(ProblemeTransport* pb, bool afficher_details);
void calculer_potentiels(ProblemeTransport* pb);
bool trouver_arete_ameliorante(const ProblemeTransport* pb, int* best_i, int* best_j);


// PARTIE 6 : Skander - Nord-Ouest, cout total, generateur et complexite

long long calculer_cout_total(const ProblemeTransport* pb);
void nord_ouest(ProblemeTransport* pb);
ProblemeTransport* generer_probleme_aleatoire(int n);
void lancer_etude_complexite(void);

#endif // TRANSPORT_H
