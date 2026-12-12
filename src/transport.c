#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <limits.h>
#include <time.h>
#include "transport.h"


// ----------------------------------------------------------------------------
// PARTIE 1 : Carole - Architecture, lecture fichier, allocation / liberation
// ----------------------------------------------------------------------------


ProblemeTransport* lire_probleme(const char* nom_fichier) {
  FILE* f = fopen(nom_fichier,"r");
  if (f == NULL){
    printf("Erreur d'ouverture du fichier\n");
    return NULL;
  }

  ProblemeTransport* pb = malloc(sizeof(ProblemeTransport));
  fscanf(f, "%d", &pb->n);
  fscanf(f,"%d",&pb->m);
  int n = pb->n;
  int m = pb->m;
  int* P =(int*) malloc(sizeof(int)*n);
  int* C =(int*) malloc(sizeof(int)*m);
  int* u =(int*) malloc(sizeof(int)*n);
  int* v =(int*) malloc(sizeof(int)*m);
  int** A =(int**) malloc(sizeof(int*)*n);
  int** B =(int**) malloc(sizeof(int*)*n);
  bool** en_base =(bool**) malloc(sizeof(bool*)*n);
  int** couts_potentiels =(int**) malloc(sizeof(int*)*n);
  int** couts_marginaux =(int**) malloc(sizeof(int*)*n);
  for(int i = 0; i < n; i ++){
    A[i] = malloc(sizeof(int)*m);
    B[i] = malloc(sizeof(int)*m);
    en_base[i] = malloc(sizeof(bool)*m);
    couts_potentiels[i] = malloc(sizeof(int)*m);
    couts_marginaux[i] = malloc(sizeof(int)*m);
  }

  pb->P =P;
  pb->C = C;
  pb->u = u;
  pb->v = v;
  pb->A = A;
  pb->B = B;
  pb->en_base = en_base;
  pb->couts_potentiels = couts_potentiels;
  pb->couts_marginaux = couts_marginaux;
  for (int i = 0; i < n; i ++){
    for(int j = 0; j < m; j++){
      fscanf(f,"%d",&pb->A[i][j]);
      pb->B[i][j] = 0;
      pb->en_base[i][j] = false;
    }
    fscanf(f,"%d",&pb->P[i]);
  }

  for (int j = 0; j < m; j++){
    fscanf(f,"%d",&pb->C[j]);
  }
  fclose(f);
  return pb;
}

void liberer_probleme(ProblemeTransport* pb) {
    if (pb == NULL) {
      printf("erreur fichier NULL\n");
    } else {

      for (int i = 0; i < pb->n; i ++){
        free(pb->A[i]);
        free(pb->B[i]);
        free(pb->en_base[i]);
        free(pb->couts_potentiels[i]);
        free(pb->couts_marginaux[i]);
      }

      free(pb->P);
      free(pb->u);
      free(pb->v);
      free(pb->C);
      free(pb->A);
      free(pb->B);
      free(pb->en_base);
      free(pb->couts_potentiels);
      free(pb->couts_marginaux);
      free(pb);
    }
}

void reinitialiser_solution(ProblemeTransport* pb) {
    for (int i = 0; i < pb->n; i++){
      pb->u[i] = 0;
      for (int j = 0; j < pb->m; j++){
        pb->B[i][j] = 0;
        pb->en_base[i][j] = false;
        pb->couts_potentiels[i][j] = 0;
        pb->couts_marginaux[i][j] = 0;
      }
    }
    for(int j = 0; j < pb->m; j++){
      pb->v[j] = 0;
    }
}


// ----------------------------------------------------------------------------
// PARTIE 2 : Jerome - Detection de cycles (BFS) et maximisation sur cycle
// ----------------------------------------------------------------------------

bool detecter_cycle_bfs(const ProblemeTransport* pb, Arete* cycle, int* taille_cycle) {
    if (pb == NULL || cycle == NULL || taille_cycle == NULL) {
        return false;
    }

    *taille_cycle = 0;
    int n = pb->n;
    int m = pb->m;
    int nb_sommets = n + m;

    // 0 a n-1 : fournisseurs P, n a n+m-1 : clients C
    bool* visite = malloc(sizeof(bool) * nb_sommets);
    int* parent = malloc(sizeof(int) * nb_sommets);
    int* niveau = malloc(sizeof(int) * nb_sommets);
    int* file = malloc(sizeof(int) * nb_sommets);

    for (int s = 0; s < nb_sommets; s++) {
        visite[s] = false;
        parent[s] = -1;
        niveau[s] = 0;
    }

    int sommet_u = -1;
    int sommet_v = -1;

    for (int depart = 0; depart < nb_sommets && sommet_u == -1; depart++) {
        if (visite[depart]) {
            continue;
        }

        int debut = 0;
        int fin = 0;
        visite[depart] = true;
        file[fin++] = depart;

        while (debut < fin && sommet_u == -1) {
            int u = file[debut++];

            if (u < n) {
                for (int j = 0; j < m; j++) {
                    if (pb->en_base[u][j]) {
                        int v = n + j;
                        if (!visite[v]) {
                            visite[v] = true;
                            parent[v] = u;
                            niveau[v] = niveau[u] + 1;
                            file[fin++] = v;
                        } else if (v != parent[u]) {
                            sommet_u = u;
                            sommet_v = v;
                            break;
                        }
                    }
                }
            } else {
                int j = u - n;
                for (int i = 0; i < n; i++) {
                    if (pb->en_base[i][j]) {
                        int v = i;
                        if (!visite[v]) {
                            visite[v] = true;
                            parent[v] = u;
                            niveau[v] = niveau[u] + 1;
                            file[fin++] = v;
                        } else if (v != parent[u]) {
                            sommet_u = u;
                            sommet_v = v;
                            break;
                        }
                    }
                }
            }
        }
    }

    if (sommet_u == -1) {
        free(visite);
        free(parent);
        free(niveau);
        free(file);
        return false;
    }

    // Reconstruction du cycle en remontant jusqu'a l'ancetre commun
    int* chemin_u = malloc(sizeof(int) * nb_sommets);
    int* chemin_v = malloc(sizeof(int) * nb_sommets);
    int* sommets_cycle = malloc(sizeof(int) * nb_sommets);

    int x = sommet_u;
    int y = sommet_v;
    int nb_u = 0;
    int nb_v = 0;

    while (niveau[x] > niveau[y]) {
        chemin_u[nb_u++] = x;
        x = parent[x];
    }
    while (niveau[y] > niveau[x]) {
        chemin_v[nb_v++] = y;
        y = parent[y];
    }
    while (x != y) {
        chemin_u[nb_u++] = x;
        chemin_v[nb_v++] = y;
        x = parent[x];
        y = parent[y];
    }

    int k = 0;
    sommets_cycle[k++] = x;
    for (int idx = nb_u - 1; idx >= 0; idx--) {
        sommets_cycle[k++] = chemin_u[idx];
    }
    for (int idx = 0; idx < nb_v; idx++) {
        sommets_cycle[k++] = chemin_v[idx];
    }

    *taille_cycle = k;

    printf("Cycle detecte : ");
    for (int idx = 0; idx < k; idx++) {
        int s = sommets_cycle[idx];
        if (s < n) {
            printf("P%d -> ", s + 1);
        } else {
            printf("C%d -> ", s - n + 1);
        }
    }
    if (sommets_cycle[0] < n) {
        printf("P%d\n", sommets_cycle[0] + 1);
    } else {
        printf("C%d\n", sommets_cycle[0] - n + 1);
    }

    for (int idx = 0; idx < k; idx++) {
        int s1 = sommets_cycle[idx];
        int s2 = sommets_cycle[(idx + 1) % k];
        if (s1 < n) {
            cycle[idx].i = s1;
            cycle[idx].j = s2 - n;
        } else {
            cycle[idx].i = s2;
            cycle[idx].j = s1 - n;
        }
    }

    free(chemin_u);
    free(chemin_v);
    free(sommets_cycle);
    free(visite);
    free(parent);
    free(niveau);
    free(file);
    return true;
}

double maximiser_sur_cycle(ProblemeTransport* pb, const Arete* cycle, int taille_cycle) {
    if (pb == NULL || cycle == NULL || taille_cycle <= 0) {
        return 0.0;
    }

    // On choisit le sens (+delta / -delta) qui diminue le cout total
    int cout_pair = 0;
    int cout_impair = 0;
    for (int k = 0; k < taille_cycle; k++) {
        int i = cycle[k].i;
        int j = cycle[k].j;
        if (k % 2 == 0) {
            cout_pair += pb->A[i][j];
        } else {
            cout_impair += pb->A[i][j];
        }
    }

    int reste_plus = 0;
    if (cout_impair < cout_pair) {
        reste_plus = 1;
    }

    int delta = INFINI;
    printf("Conditions sur les cases du cycle :\n");
    for (int k = 0; k < taille_cycle; k++) {
        int i = cycle[k].i;
        int j = cycle[k].j;
        if (k % 2 == reste_plus) {
            printf("  (P%d, C%d) [+delta] : %d + delta >= 0\n", i + 1, j + 1, pb->B[i][j]);
        } else {
            printf("  (P%d, C%d) [-delta] : %d - delta >= 0  =>  delta <= %d\n", i + 1, j + 1, pb->B[i][j], pb->B[i][j]);
            if (pb->B[i][j] < delta) {
                delta = pb->B[i][j];
            }
        }
    }

    printf("Delta = %d\n", delta);

    if (delta == 0) {
        printf("Cas particulier : delta = 0 (aucune modification des quantites)\n");
        int idx_suppr = -1;
        for (int k = 0; k < taille_cycle; k++) {
            if (k % 2 != reste_plus && pb->B[cycle[k].i][cycle[k].j] == 0) {
                if (idx_suppr == -1 || pb->A[cycle[k].i][cycle[k].j] > pb->A[cycle[idx_suppr].i][cycle[idx_suppr].j]) {
                    idx_suppr = k;
                }
            }
        }
        if (idx_suppr != -1) {
            int i = cycle[idx_suppr].i;
            int j = cycle[idx_suppr].j;
            pb->en_base[i][j] = false;
            printf("Arete supprimee : (P%d, C%d)\n", i + 1, j + 1);
        }
        return 0.0;
    }

    for (int k = 0; k < taille_cycle; k++) {
        int i = cycle[k].i;
        int j = cycle[k].j;
        if (k % 2 == reste_plus) {
            pb->B[i][j] += delta;
        } else {
            pb->B[i][j] -= delta;
            if (pb->B[i][j] == 0) {
                pb->en_base[i][j] = false;
                printf("Arete supprimee : (P%d, C%d)\n", i + 1, j + 1);
            }
        }
    }

    return (double)delta;
}


// ----------------------------------------------------------------------------
// PARTIE 3 : Lila - Connexite et degenerescence
// ----------------------------------------------------------------------------
// Graphe biparti associe a la proposition :
//   sommets 0 .. n-1       -> fournisseurs P1 .. Pn
//   sommets n .. n+m-1     -> clients C1 .. Cm
//   arete Pi - Cj          -> la case (i,j) est dans la base (en_base[i][j])
// Une proposition non degeneree est un arbre : connexe et n+m-1 aretes.
// ----------------------------------------------------------------------------

int compter_aretes_base(const ProblemeTransport* pb) {
  int nb = 0;
  for (int i = 0; i < pb->n; i++) {
    for (int j = 0; j < pb->m; j++) {
      if (pb->en_base[i][j]) {
        nb++;
      }
    }
  }
  return nb;
}

bool est_degeneree(const ProblemeTransport* pb) {
  return compter_aretes_base(pb) < pb->n + pb->m - 1;
}

// Parcours en largeur depuis chaque sommet pas encore visite.
// composantes[s] recoit le numero (0, 1, 2...) du sous-graphe connexe du sommet s.
// composantes doit avoir n+m cases (ou NULL si on veut juste la reponse).
// Retourne true si un seul sous-graphe.
bool est_connexe_bfs(const ProblemeTransport* pb, int* composantes) {
  int n = pb->n;
  int m = pb->m;
  int nb_sommets = n + m;

  int* comp = composantes;
  if (comp == NULL) {
    comp = malloc(sizeof(int) * nb_sommets);
  }
  int* file = malloc(sizeof(int) * nb_sommets);

  for (int s = 0; s < nb_sommets; s++) {
    comp[s] = -1;
  }

  int nb_comp = 0;
  for (int depart = 0; depart < nb_sommets; depart++) {
    if (comp[depart] != -1) {
      continue;
    }
    // nouveau sous-graphe : BFS a partir de depart
    int debut = 0;
    int fin = 0;
    file[fin++] = depart;
    comp[depart] = nb_comp;

    while (debut < fin) {
      int s = file[debut++];
      if (s < n) {
        // s est le fournisseur i : ses voisins sont les clients j de la base
        for (int j = 0; j < m; j++) {
          if (pb->en_base[s][j] && comp[n + j] == -1) {
            comp[n + j] = nb_comp;
            file[fin++] = n + j;
          }
        }
      } else {
        // s est le client j : ses voisins sont les fournisseurs i de la base
        int j = s - n;
        for (int i = 0; i < n; i++) {
          if (pb->en_base[i][j] && comp[i] == -1) {
            comp[i] = nb_comp;
            file[fin++] = i;
          }
        }
      }
    }
    nb_comp++;
  }

  free(file);
  if (composantes == NULL) {
    free(comp);
  }
  return nb_comp == 1;
}

int nombre_composantes(const ProblemeTransport* pb, const int* composantes) {
  int max = -1;
  for (int s = 0; s < pb->n + pb->m; s++) {
    if (composantes[s] > max) {
      max = composantes[s];
    }
  }
  return max + 1;
}

// Affiche chaque sous-graphe connexe : ses sommets puis ses aretes.
void afficher_sous_graphes(const ProblemeTransport* pb, const int* composantes) {
  int n = pb->n;
  int m = pb->m;
  int nb_comp = nombre_composantes(pb, composantes);

  if (nb_comp == 1) {
    printf("Test de connexite : la proposition est connexe (1 seul sous-graphe).\n");
    return;
  }

  printf("Test de connexite : la proposition n'est pas connexe (%d sous-graphes connexes).\n", nb_comp);
  for (int k = 0; k < nb_comp; k++) {
    printf("  Sous-graphe %d : sommets {", k + 1);
    bool premier = true;
    for (int i = 0; i < n; i++) {
      if (composantes[i] == k) {
        printf(premier ? "P%d" : ", P%d", i + 1);
        premier = false;
      }
    }
    for (int j = 0; j < m; j++) {
      if (composantes[n + j] == k) {
        printf(premier ? "C%d" : ", C%d", j + 1);
        premier = false;
      }
    }
    printf("}  aretes {");
    premier = true;
    for (int i = 0; i < n; i++) {
      if (composantes[i] != k) {
        continue;
      }
      for (int j = 0; j < m; j++) {
        if (pb->en_base[i][j]) {
          printf(premier ? "(P%d,C%d)" : ", (P%d,C%d)", i + 1, j + 1);
          premier = false;
        }
      }
    }
    printf("}\n");
  }
}

static bool est_interdite(int i, int j, const Arete* interdites, int nb_interdites) {
  for (int k = 0; k < nb_interdites; k++) {
    if (interdites[k].i == i && interdites[k].j == j) {
      return true;
    }
  }
  return false;
}

// Ajoute a la base des aretes de quantite nulle, par couts croissants, jusqu'a
// ce que le graphe soit connexe. On ne prend que des cases qui relient deux
// sous-graphes differents, donc on ne cree jamais de cycle.
// Les cases "interdites" (cas delta = 0, amelioration 2 du sujet) sont evitees
// tant que c'est possible, pour proposer un ensemble d'aretes different.
// Retourne le nombre d'aretes ajoutees (aretes_ajoutees : n+m-1 cases max).
int rendre_connexe_en_evitant(ProblemeTransport* pb, Arete* aretes_ajoutees,
                              const Arete* interdites, int nb_interdites) {
  int n = pb->n;
  int m = pb->m;
  int* comp = malloc(sizeof(int) * (n + m));

  est_connexe_bfs(pb, comp);
  int nb_comp = nombre_composantes(pb, comp);
  int nb_ajoutees = 0;

  while (nb_comp > 1) {
    // case hors base de cout minimal reliant deux sous-graphes differents
    int best_i = -1;
    int best_j = -1;
    for (int i = 0; i < n; i++) {
      for (int j = 0; j < m; j++) {
        if (pb->en_base[i][j] || comp[i] == comp[n + j]) {
          continue;
        }
        if (est_interdite(i, j, interdites, nb_interdites)) {
          continue;
        }
        if (best_i == -1 || pb->A[i][j] < pb->A[best_i][best_j]) {
          best_i = i;
          best_j = j;
        }
      }
    }

    if (best_i == -1) {
      if (nb_interdites > 0) {
        // plus aucune case autorisee : on relache la contrainte
        nb_interdites = 0;
        continue;
      }
      break; // ne doit pas arriver (graphe biparti complet)
    }

    pb->en_base[best_i][best_j] = true; // B[best_i][best_j] reste a 0
    if (aretes_ajoutees != NULL) {
      aretes_ajoutees[nb_ajoutees].i = best_i;
      aretes_ajoutees[nb_ajoutees].j = best_j;
    }
    nb_ajoutees++;

    // fusion des deux sous-graphes
    int ancienne = comp[n + best_j];
    int nouvelle = comp[best_i];
    for (int s = 0; s < n + m; s++) {
      if (comp[s] == ancienne) {
        comp[s] = nouvelle;
      }
    }
    nb_comp--;
  }

  free(comp);
  return nb_ajoutees;
}

int rendre_connexe(ProblemeTransport* pb, Arete* aretes_ajoutees) {
  return rendre_connexe_en_evitant(pb, aretes_ajoutees, NULL, 0);
}

void afficher_aretes_ajoutees(const ProblemeTransport* pb, const Arete* aretes_ajoutees, int nb) {
  if (nb == 0) {
    printf("Aucune arete ajoutee.\n");
    return;
  }
  printf("Aretes ajoutees a la base (quantite 0, par couts croissants) :\n");
  for (int k = 0; k < nb; k++) {
    int i = aretes_ajoutees[k].i;
    int j = aretes_ajoutees[k].j;
    printf("  (P%d,C%d) cout = %d\n", i + 1, j + 1, pb->A[i][j]);
  }
}

// Etape complete pour le marche-pied : test BFS, affichage des sous-graphes,
// puis completion si besoin. Retourne le nombre d'aretes ajoutees.
int traiter_connexite(ProblemeTransport* pb, Arete* aretes_ajoutees, bool afficher_details) {
  int* comp = malloc(sizeof(int) * (pb->n + pb->m));
  bool connexe = est_connexe_bfs(pb, comp);
  if (afficher_details) {
    afficher_sous_graphes(pb, comp);
  }
  free(comp);

  if (connexe) {
    return 0;
  }

  Arete* ajout = aretes_ajoutees;
  if (ajout == NULL) {
    ajout = malloc(sizeof(Arete) * (pb->n + pb->m));
  }
  int nb = rendre_connexe(pb, ajout);
  if (afficher_details) {
    afficher_aretes_ajoutees(pb, ajout, nb);
    printf("Proposition apres ajout (0* = arete de base a quantite nulle) :\n");
    afficher_proposition(pb);
  }
  if (aretes_ajoutees == NULL) {
    free(ajout);
  }
  return nb;
}


// ----------------------------------------------------------------------------
// PARTIE 4 : Rahma - Heuristique de Balas-Hammer
// ----------------------------------------------------------------------------

#define PEN_NA (-1)  // penalite d'une ligne/colonne deja saturee
bool affichage_bh = true;  // interrupteur des affichages de Balas-Hammer

// Quantite encore a livrer au fournisseur i / a recevoir par le client j
static int provision_restante(const ProblemeTransport* pb, int i) {
    int r = pb->P[i];
    for (int j = 0; j < pb->m; j++) r -= pb->B[i][j];
    return r;
}

static int commande_restante(const ProblemeTransport* pb, int j) {
    int r = pb->C[j];
    for (int i = 0; i < pb->n; i++) r -= pb->B[i][j];
    return r;
}

// Capacite de la case (i,j) = min(provision restante, commande restante)
static int capacite_case(const ProblemeTransport* pb, int i, int j) {
    int p = provision_restante(pb, i);
    int c = commande_restante(pb, j);
    return (p < c) ? p : c;
}

// Penalite = ecart entre les deux plus petits couts parmi les cases encore
// disponibles. S'il ne reste qu'une case disponible : penalite = son cout.
void calculer_penalites(const ProblemeTransport* pb, const bool* ligne_dispo, const bool* col_dispo, int* pen_lignes, int* pen_cols) {
    for (int i = 0; i < pb->n; i++) {
        if (!ligne_dispo[i]) { pen_lignes[i] = PEN_NA; continue; }
        int min1 = INFINI, min2 = INFINI, nb = 0;
        for (int j = 0; j < pb->m; j++) {
            if (!col_dispo[j]) continue;
            int c = pb->A[i][j];
            nb++;
            if (c < min1) { min2 = min1; min1 = c; }
            else if (c < min2) { min2 = c; }
        }
        if (nb >= 2) pen_lignes[i] = min2 - min1;
        else if (nb == 1) pen_lignes[i] = min1;
        else pen_lignes[i] = PEN_NA;
    }
    for (int j = 0; j < pb->m; j++) {
        if (!col_dispo[j]) { pen_cols[j] = PEN_NA; continue; }
        int min1 = INFINI, min2 = INFINI, nb = 0;
        for (int i = 0; i < pb->n; i++) {
            if (!ligne_dispo[i]) continue;
            int c = pb->A[i][j];
            nb++;
            if (c < min1) { min2 = min1; min1 = c; }
            else if (c < min2) { min2 = c; }
        }
        if (nb >= 2) pen_cols[j] = min2 - min1;
        else if (nb == 1) pen_cols[j] = min1;
        else pen_cols[j] = PEN_NA;
    }
}

// Affiche les lignes/colonnes de penalite maximale puis choisit la case a remplir :
// dans chaque ligne/colonne de penalite max on prend la case de cout minimal
// (egalite : plus grande capacite) ; entre candidates, la plus grande capacite l'emporte
// (egalite persistante : la premiere rencontree).
void choisir_arete_balas(const ProblemeTransport* pb, const bool* ligne_dispo, const bool* col_dispo, const int* pen_lignes, const int* pen_cols, int* best_i, int* best_j) {
    int pmax = PEN_NA;
    for (int i = 0; i < pb->n; i++)
        if (ligne_dispo[i] && pen_lignes[i] > pmax) pmax = pen_lignes[i];
    for (int j = 0; j < pb->m; j++)
        if (col_dispo[j] && pen_cols[j] > pmax) pmax = pen_cols[j];

    *best_i = -1;
    *best_j = -1;
    if (pmax == PEN_NA) return;

     if (affichage_bh) {
    printf("Penalite maximale = %d : ", pmax);
    for (int i = 0; i < pb->n; i++)
        if (ligne_dispo[i] && pen_lignes[i] == pmax) printf("ligne P%d  ", i + 1);
    for (int j = 0; j < pb->m; j++)
        if (col_dispo[j] && pen_cols[j] == pmax) printf("colonne C%d  ", j + 1);
    printf("\n");
     }

    int meilleure_capa = -1;
    for (int i = 0; i < pb->n; i++) {
        if (!ligne_dispo[i] || pen_lignes[i] != pmax) continue;
        int bj = -1;
        for (int j = 0; j < pb->m; j++) {
            if (!col_dispo[j]) continue;
            if (bj < 0 || pb->A[i][j] < pb->A[i][bj] ||
                (pb->A[i][j] == pb->A[i][bj] && capacite_case(pb, i, j) > capacite_case(pb, i, bj)))
                bj = j;
        }
        int cap = capacite_case(pb, i, bj);
        if (cap > meilleure_capa) { meilleure_capa = cap; *best_i = i; *best_j = bj; }
    }
    for (int j = 0; j < pb->m; j++) {
        if (!col_dispo[j] || pen_cols[j] != pmax) continue;
        int bi = -1;
        for (int i = 0; i < pb->n; i++) {
            if (!ligne_dispo[i]) continue;
            if (bi < 0 || pb->A[i][j] < pb->A[bi][j] ||
                (pb->A[i][j] == pb->A[bi][j] && capacite_case(pb, i, j) > capacite_case(pb, bi, j)))
                bi = i;
        }
        int cap = capacite_case(pb, bi, j);
        if (cap > meilleure_capa) { meilleure_capa = cap; *best_i = bi; *best_j = j; }
    }
}

// Affichage aligne (meme format que les autres tables) de l'etat d'une etape :
// couts des cases disponibles ('x' sinon), provisions/commandes restantes, penalites.
static void afficher_etape_balas(const ProblemeTransport* pb, const bool* ligne_dispo, const bool* col_dispo, const int* pen_lignes, const int* pen_cols) {
    printf("    |");
    for (int j = 0; j < pb->m; j++) {
        char label[16];
        snprintf(label, sizeof(label), "C%d", j + 1);
        printf("%6s|", label);
    }
    printf("%6s|%6s|\n", "Prov", "Pen");

    printf("----+");
    for (int j = 0; j < pb->m + 2; j++) printf("------+");
    printf("\n");

    for (int i = 0; i < pb->n; i++) {
        char label[16];
        snprintf(label, sizeof(label), "P%d", i + 1);
        printf("%-4s|", label);
        for (int j = 0; j < pb->m; j++) {
            if (ligne_dispo[i] && col_dispo[j]) printf("%6d|", pb->A[i][j]);
            else printf("%6s|", "x");
        }
        printf("%6d|", provision_restante(pb, i));
        if (pen_lignes[i] == PEN_NA) printf("%6s|\n", "-");
        else printf("%6d|\n", pen_lignes[i]);
    }

    printf("----+");
    for (int j = 0; j < pb->m + 2; j++) printf("------+");
    printf("\n");

    printf("%-4s|", "Cmd");
    for (int j = 0; j < pb->m; j++) printf("%6d|", commande_restante(pb, j));
    printf("\n%-4s|", "Pen");
    for (int j = 0; j < pb->m; j++) {
        if (pen_cols[j] == PEN_NA) printf("%6s|", "-");
        else printf("%6d|", pen_cols[j]);
    }
    printf("\n");
}

// Methode de Balas-Hammer : remplit B et en_base.
void balas_hammer(ProblemeTransport* pb) {
    int n = pb->n, m = pb->m;
    reinitialiser_solution(pb);

    bool* ligne_dispo = malloc(sizeof(bool) * n);
    bool* col_dispo = malloc(sizeof(bool) * m);
    int* pen_lignes = malloc(sizeof(int) * n);
    int* pen_cols = malloc(sizeof(int) * m);
    for (int i = 0; i < n; i++) ligne_dispo[i] = true;
    for (int j = 0; j < m; j++) col_dispo[j] = true;

    int nb_l = n, nb_c = m, etape = 0;
    if (affichage_bh) printf("\n=== Proposition initiale : Balas-Hammer ===\n");
    while (nb_l > 0 && nb_c > 0) {
        etape++;
        calculer_penalites(pb, ligne_dispo, col_dispo, pen_lignes, pen_cols);
         if (affichage_bh) {
        printf("\n--- Etape %d ---\n", etape);
        afficher_etape_balas(pb, ligne_dispo, col_dispo, pen_lignes, pen_cols);
         }
        int bi, bj;
        choisir_arete_balas(pb, ligne_dispo, col_dispo, pen_lignes, pen_cols, &bi, &bj);
        if (bi < 0) break;

        int q = capacite_case(pb, bi, bj);
        if (affichage_bh) printf("Arete choisie : (P%d, C%d), cout %d, quantite %d\n", bi + 1, bj + 1, pb->A[bi][bj], q);
        pb->B[bi][bj] = q;
        pb->en_base[bi][bj] = true;

        // Si ligne et colonne sont saturees ensemble, on retire les deux : la
        // proposition sera degeneree et completee plus tard par rendre_connexe.
        if (provision_restante(pb, bi) == 0) {
            ligne_dispo[bi] = false; nb_l--;
            if (affichage_bh) printf("Ligne P%d saturee\n", bi + 1);
        }
        if (commande_restante(pb, bj) == 0) {
            col_dispo[bj] = false; nb_c--;
            if (affichage_bh) printf("Colonne C%d saturee\n", bj + 1);
        }
    }
    if (affichage_bh) {
    printf("\nProposition initiale Balas-Hammer obtenue :\n");
    afficher_proposition(pb);
    }

    free(ligne_dispo);
    free(col_dispo);
    free(pen_lignes);
    free(pen_cols);
}


// ----------------------------------------------------------------------------
// PARTIE 5 : Rayan - Marche-pied, potentiels et affichage aligne
// ----------------------------------------------------------------------------

void afficher_matrice_couts(const ProblemeTransport* pb) {
    printf("Matrice des couts :\n");

    printf("    |");
    for (int j = 0; j < pb->m; j++) {
        char label[16];
        snprintf(label, sizeof(label), "C%d", j + 1);
        printf("%6s|", label);
    }
    printf("%6s|\n", "Prov");

    printf("----+");
    for (int j = 0; j <= pb->m; j++) {
        printf("------+");
    }
    printf("\n");

    for (int i = 0; i < pb->n; i++) {
        char label[16];
        snprintf(label, sizeof(label), "P%d", i + 1);
        printf("%-4s|", label);
        for (int j = 0; j < pb->m; j++) {
            printf("%6d|", pb->A[i][j]);
        }
        printf("%6d|\n", pb->P[i]);
    }

    printf("----+");
    for (int j = 0; j <= pb->m; j++) {
        printf("------+");
    }
    printf("\n");

    printf("%-4s|", "Cmd");
    for (int j = 0; j < pb->m; j++) {
        printf("%6d|", pb->C[j]);
    }
    printf("\n");
}

void afficher_proposition(const ProblemeTransport* pb) {
    printf("Proposition de transport :\n");

    printf("    |");
    for (int j = 0; j < pb->m; j++) {
        char label[16];
        snprintf(label, sizeof(label), "C%d", j + 1);
        printf("%6s|", label);
    }
    printf("\n");

    printf("----+");
    for (int j = 0; j < pb->m; j++) {
        printf("------+");
    }
    printf("\n");

    for (int i = 0; i < pb->n; i++) {
        char label[16];
        snprintf(label, sizeof(label), "P%d", i + 1);
        printf("%-4s|", label);
        for (int j = 0; j < pb->m; j++) {
            if (pb->en_base[i][j] && pb->B[i][j] == 0) {
                printf("%6s|", "0*");
            } else {
                printf("%6d|", pb->B[i][j]);
            }
        }
        printf("\n");
    }
}

void afficher_potentiels(const ProblemeTransport* pb) {
    printf("Potentiels :\n");

    printf("Fournisseurs (u) : ");
    for (int i = 0; i < pb->n; i++) {
        printf("u%d=%d ", i + 1, pb->u[i]);
    }
    printf("\n");

    printf("Clients (v)      : ");
    for (int j = 0; j < pb->m; j++) {
        printf("v%d=%d ", j + 1, pb->v[j]);
    }
    printf("\n");
}

void afficher_tables_couts(const ProblemeTransport* pb) {
    printf("Table des couts potentiels :\n");

    printf("    |");
    for (int j = 0; j < pb->m; j++) {
        char label[16];
        snprintf(label, sizeof(label), "C%d", j + 1);
        printf("%6s|", label);
    }
    printf("\n");

    printf("----+");
    for (int j = 0; j < pb->m; j++) {
        printf("------+");
    }
    printf("\n");

    for (int i = 0; i < pb->n; i++) {
        char label[16];
        snprintf(label, sizeof(label), "P%d", i + 1);
        printf("%-4s|", label);
        for (int j = 0; j < pb->m; j++) {
            printf("%6d|", pb->couts_potentiels[i][j]);
        }
        printf("\n");
    }

    printf("\nTable des couts marginaux :\n");

    printf("    |");
    for (int j = 0; j < pb->m; j++) {
        char label[16];
        snprintf(label, sizeof(label), "C%d", j + 1);
        printf("%6s|", label);
    }
    printf("\n");

    printf("----+");
    for (int j = 0; j < pb->m; j++) {
        printf("------+");
    }
    printf("\n");

    for (int i = 0; i < pb->n; i++) {
        char label[16];
        snprintf(label, sizeof(label), "P%d", i + 1);
        printf("%-4s|", label);
        for (int j = 0; j < pb->m; j++) {
            printf("%6d|", pb->couts_marginaux[i][j]);
        }
        printf("\n");
    }
}


// Resout u[i] + v[j] = A[i][j] sur les cases de la base, avec u1 = 0.
// Parcours en largeur de l'arbre : sommets 0..n-1 = P, n..n+m-1 = C.
void calculer_potentiels(ProblemeTransport* pb) {
    int n = pb->n, m = pb->m;
    bool* connu = calloc(n + m, sizeof(bool));
    int* file = malloc(sizeof(int) * (n + m));
    int debut = 0, fin = 0;

    pb->u[0] = 0;
    connu[0] = true;
    file[fin++] = 0;

    while (debut < fin) {
        int s = file[debut++];
        if (s < n) {
            // u[s] connu : on en deduit les v[j]
            for (int j = 0; j < m; j++) {
                if (pb->en_base[s][j] && !connu[n + j]) {
                    pb->v[j] = pb->A[s][j] - pb->u[s];
                    connu[n + j] = true;
                    file[fin++] = n + j;
                }
            }
        } else {
            // v[j] connu : on en deduit les u[i]
            int j = s - n;
            for (int i = 0; i < n; i++) {
                if (pb->en_base[i][j] && !connu[i]) {
                    pb->u[i] = pb->A[i][j] - pb->v[j];
                    connu[i] = true;
                    file[fin++] = i;
                }
            }
        }
    }

    for (int i = 0; i < n; i++) {
        for (int j = 0; j < m; j++) {
            pb->couts_potentiels[i][j] = pb->u[i] + pb->v[j];
            pb->couts_marginaux[i][j] = pb->A[i][j] - pb->couts_potentiels[i][j];
        }
    }
    free(connu);
    free(file);
}

// Case hors base avec le cout marginal le plus negatif.
// Retourne false s'il n'y en a pas (solution optimale).
bool trouver_arete_ameliorante(const ProblemeTransport* pb, int* best_i, int* best_j) {
    int min = 0;
    *best_i = -1;
    *best_j = -1;
    for (int i = 0; i < pb->n; i++) {
        for (int j = 0; j < pb->m; j++) {
            if (!pb->en_base[i][j] && pb->couts_marginaux[i][j] < min) {
                min = pb->couts_marginaux[i][j];
                *best_i = i;
                *best_j = j;
            }
        }
    }
    return *best_i != -1;
}

// On repete jusqu'a ce qu'il n'y ait plus de cout marginal negatif.
void marche_pied(ProblemeTransport* pb, bool afficher_details) {
    Arete* cycle = malloc(sizeof(Arete) * (pb->n + pb->m));
    int taille, bi, bj;

    // limite de securite pour ne jamais boucler a l'infini
    for (int iteration = 1; iteration <= 100000; iteration++) {
        if (afficher_details) {
            printf("\nIteration %d\n", iteration);
        }

        // 1. on casse les cycles, dont celui forme par l'arete ajoutee (Jerome)
        while (detecter_cycle_bfs(pb, cycle, &taille)) {
            maximiser_sur_cycle(pb, cycle, taille);
        }

        // 2. proposition, cout total et test de degenerescence
        if (afficher_details) {
            afficher_proposition(pb);
            printf("Cout total : %lld\n", calculer_cout_total(pb));
            printf("Proposition degeneree : %s (%d aretes, %d attendues)\n",
                   est_degeneree(pb) ? "oui" : "non", compter_aretes_base(pb), pb->n + pb->m - 1);
        }

        // 3. on rend la base connexe si besoin (Lila)
        traiter_connexite(pb, NULL, afficher_details);

        // 4. potentiels et couts marginaux
        calculer_potentiels(pb);
        if (afficher_details) {
            afficher_potentiels(pb);
            afficher_tables_couts(pb);
        }

        // 5. arete ameliorante ou fin
        if (!trouver_arete_ameliorante(pb, &bi, &bj)) {
            if (afficher_details) {
                printf("Aucun cout marginal negatif : solution optimale\n");
            }
            break;
        }
        if (afficher_details) {
            printf("Arete ajoutee : (P%d, C%d), cout marginal %d\n", bi + 1, bj + 1, pb->couts_marginaux[bi][bj]);
        }
        pb->en_base[bi][bj] = true;
    }
    free(cycle);
}


// ---------------------------------------------------------------------------
// PARTIE 6 : Skander - Nord-Ouest, cout total, generateur et complexite
// ---------------------------------------------------------------------------


// Probleme n x n aleatoire : couts dans [1, 100], P et C = sommes des lignes
// et des colonnes d'une matrice temp aleatoire, donc equilibre.
// calloc met directement B, en_base, u, v... a zero.
ProblemeTransport* generer_probleme_aleatoire(int n) {
  ProblemeTransport* pb = malloc(sizeof(ProblemeTransport));
  pb->n = n;
  pb->m = n;
  pb->P = calloc(n, sizeof(int));
  pb->C = calloc(n, sizeof(int));
  pb->u = calloc(n, sizeof(int));
  pb->v = calloc(n, sizeof(int));
  pb->A = malloc(sizeof(int*) * n);
  pb->B = malloc(sizeof(int*) * n);
  pb->en_base = malloc(sizeof(bool*) * n);
  pb->couts_potentiels = malloc(sizeof(int*) * n);
  pb->couts_marginaux = malloc(sizeof(int*) * n);

  for (int i = 0; i < n; i++) {
    pb->A[i] = malloc(sizeof(int) * n);
    pb->B[i] = calloc(n, sizeof(int));
    pb->en_base[i] = calloc(n, sizeof(bool));
    pb->couts_potentiels[i] = calloc(n, sizeof(int));
    pb->couts_marginaux[i] = calloc(n, sizeof(int));
  }

  for (int i = 0; i < n; i++) {
    for (int j = 0; j < n; j++) {
      pb->A[i][j] = rand() % 100 + 1;
      int temp = rand() % 100 + 1;
      pb->P[i] += temp;
      pb->C[j] += temp;
    }
  }
  return pb;
}

// Somme des A[i][j] * B[i][j] (long long car le total depasse vite un int)
long long calculer_cout_total(const ProblemeTransport* pb) {
  long long total = 0;
  for (int i = 0; i < pb->n; i++) {
    for (int j = 0; j < pb->m; j++) {
      total += (long long)pb->A[i][j] * pb->B[i][j];
    }
  }
  return total;
}

// Coin Nord-Ouest : on part de (P1, C1) et on met le maximum possible.
// Provision epuisee -> ligne suivante, commande satisfaite -> colonne suivante
// (les deux a la fois : proposition degeneree, completee ensuite par Lila).
// La proposition doit etre vide au depart.
void nord_ouest(ProblemeTransport* pb) {
  int i = 0, j = 0;
  int reste_p = pb->P[0];
  int reste_c = pb->C[0];

  while (i < pb->n && j < pb->m) {
    int q = (reste_p < reste_c) ? reste_p : reste_c;
    pb->B[i][j] = q;
    pb->en_base[i][j] = true;
    reste_p -= q;
    reste_c -= q;

    if (reste_p == 0) {
      i++;
      if (i < pb->n) reste_p = pb->P[i];
    }
    if (reste_c == 0) {
      j++;
      if (j < pb->m) reste_c = pb->C[j];
    }
  }
}

// Chronometre precis en secondes (fonction differente sous Windows et Linux)
#ifdef _WIN32
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
static double temps_cpu(void) {
  LARGE_INTEGER f, t;
  QueryPerformanceFrequency(&f);
  QueryPerformanceCounter(&t);
  return (double)t.QuadPart / f.QuadPart;
}
#else
static double temps_cpu(void) {
  struct timespec ts;
  clock_gettime(CLOCK_PROCESS_CPUTIME_ID, &ts);
  return ts.tv_sec + ts.tv_nsec * 1e-9;
}
#endif

// Pour chaque tirage, sur le meme probleme : theta_NO, t_NO, theta_BH, t_BH.
static void mesurer_taille(int n, int nb_tirages, FILE* csv) {
  for (int k = 1; k <= nb_tirages; k++) {
    ProblemeTransport* pb = generer_probleme_aleatoire(n);

    double t0 = temps_cpu();
    nord_ouest(pb);
    double t1 = temps_cpu();
    marche_pied(pb, false);
    double t2 = temps_cpu();
    balas_hammer(pb);   // remet lui-meme la proposition a zero
    double t3 = temps_cpu();
    marche_pied(pb, false);
    double t4 = temps_cpu();

    fprintf(csv, "%d,%d,%.9f,%.9f,%.9f,%.9f\n", n, k, t1 - t0, t3 - t2, t2 - t1, t4 - t3);
    fflush(csv);
    fprintf(stderr, "n = %d : tirage %d/%d\n", n, k, nb_tirages);
    liberer_probleme(pb);
  }
}

// Menu 3. Les resultats sont ajoutes a la fin de resultats.csv, on peut donc
// lancer les tailles une par une sans perdre les precedentes.
void lancer_etude_complexite(void) {
  int tailles[] = {10, 40, 100, 400, 1000, 4000, 10000};
  int n_choisi, nb_tirages;

  printf("Taille n (10, 40, 100, 400, 1000, 4000, 10000 ou 0 pour toutes) : ");
  if (scanf(" %d", &n_choisi) != 1) return;
  printf("Nombre de tirages : ");
  if (scanf(" %d", &nb_tirages) != 1 || nb_tirages <= 0) return;

  FILE* csv = fopen("resultats.csv", "a");
  if (csv == NULL) {
    printf("Impossible d'ouvrir resultats.csv\n");
    return;
  }
  fseek(csv, 0, SEEK_END);
  if (ftell(csv) == 0) {
    fprintf(csv, "n,tirage,theta_NO,theta_BH,t_NO,t_BH\n");
  }

  // Pendant les mesures : on coupe les affichages de Balas-Hammer (interrupteur)
  // et on jette les petits affichages restants (cycles).
  affichage_bh = false;
  fflush(stdout);
  freopen(FICHIER_VIDE, "w", stdout);
  if (n_choisi > 0) {
    mesurer_taille(n_choisi, nb_tirages, csv);
  } else {
    for (int s = 0; s < 7; s++) {
      mesurer_taille(tailles[s], nb_tirages, csv);
    }
  }
  freopen(FICHIER_CONSOLE, "w", stdout);
  affichage_bh = true;

  fclose(csv);
  printf("Resultats ajoutes dans resultats.csv\n");
}

