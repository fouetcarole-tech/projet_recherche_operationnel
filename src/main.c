
// PARTIE 1 : Carole - Interface console et generation automatique des traces

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <limits.h>
#include <time.h>
#include "transport.h"

// Groupe et equipe : sert a nommer les traces (ex : 2-4-trace5-no.txt)
#define GROUPE_EQUIPE "2-4"

int main(void){
  srand(time(NULL));
  bool continuer = true;
  int rep = 0;
  while (continuer){
    printf("---------------------------------------------\n");
    printf("Menu :\n");
    printf("  1. Resoudre un probleme (1 a 24)\n");
    printf("  2. Generer automatiquement les 48 traces\n");
    printf("  3. Lancer l'etude de complexite\n");
    printf("  0. Quitter\n");
    printf("---------------------------------------------\n");
    printf("Votre choix :");
    scanf(" %d",&rep);
    if (rep == 0){
      continuer = false;
    } else if (rep == 1){
      // Resolution d'un probleme choisi par l'utilisateur 
      printf("---------------------------------------------\n");
      int numeroProbleme = 0;
      int algorithme = 0;
      printf("Rentrer le numero du probleme (1 a 24) :");
      scanf(" %d",&numeroProbleme);
      char chemin[100];
      snprintf(chemin,sizeof(chemin),"../probleme/probleme_%d.txt",numeroProbleme);
      ProblemeTransport* pb = lire_probleme(chemin);
      if (pb == NULL) {
        continue;
      }
      afficher_matrice_couts(pb);
      printf("---------------------------------------------\n");
      printf("Algorithme :\n");
      printf("  1. Nord-Ouest\n");
      printf("  2. Balas-Hammer\n");
      printf("---------------------------------------------\n");
      printf("Votre choix :");
      scanf(" %d",&algorithme);
      if (algorithme == 1) {
        nord_ouest(pb);       // Partie 6 - Skander
      } else {
        balas_hammer(pb);     // Partie 4 - Rahma
      }

      marche_pied(pb,true);   // Partie 5 - Rayan
      afficher_proposition(pb);
      printf("Cout total : %lld\n", calculer_cout_total(pb));
      liberer_probleme(pb);
    } else if ( rep == 2){
      // Generation des 48 traces (24 problemes x 2 algorithmes)
      printf("Generation des 48 traces en cours...\n");
      for (int k = 1; k <= 24; k++) {
        char chemin_prob[100];
        char chemin_trace[100];
        snprintf(chemin_prob, sizeof(chemin_prob), "../probleme/probleme_%d.txt", k);

        // 1. Trace Nord-Ouest 

        snprintf(chemin_trace, sizeof(chemin_trace), "../trace/%s-trace%d-no.txt", GROUPE_EQUIPE, k);
        if (freopen(chemin_trace, "w", stdout) != NULL) {
          ProblemeTransport* pb = lire_probleme(chemin_prob);
          if (pb != NULL) {
            printf("=== PROBLEME %d - NORD-OUEST ===\n", k);
            afficher_matrice_couts(pb);
            nord_ouest(pb);
            marche_pied(pb, true);
            printf("\nProposition optimale :\n");
            afficher_proposition(pb);
            printf("Cout total optimal : %lld\n", calculer_cout_total(pb));
            liberer_probleme(pb);
          }
        }

        // --- 2. Trace Balas-Hammer ---
        snprintf(chemin_trace, sizeof(chemin_trace), "../trace/%s-trace%d-bh.txt", GROUPE_EQUIPE, k);
        if (freopen(chemin_trace, "w", stdout) != NULL) {
          ProblemeTransport* pb = lire_probleme(chemin_prob);
          if (pb != NULL) {
            printf("=== PROBLEME %d - BALAS-HAMMER ===\n", k);
            afficher_matrice_couts(pb);
            balas_hammer(pb);
            marche_pied(pb, true);
            printf("\nProposition optimale :\n");
            afficher_proposition(pb);
            printf("Cout total optimal : %lld\n", calculer_cout_total(pb));
            liberer_probleme(pb);
          }
        }
      }

      // Retour de l'affichage dans le terminal
      freopen(FICHIER_CONSOLE, "w", stdout);
      printf("Termine ! Les 48 traces ont ete generees.\n");
    } else if (rep == 3) {
      // Etude de complexite (Partie 6 - Skander)
      lancer_etude_complexite();
    } else {
      continuer = false;
    }
  }
  return 0;
}
