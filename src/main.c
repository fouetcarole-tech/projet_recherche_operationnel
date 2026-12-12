
// PARTIE 1 : Carole - Interface console et generation automatique des traces

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>
#include <limits.h>
#include <time.h>
#include "transport.h"

int main(void){
  srand(time(NULL));
  bool continuer = true;
  int rep = 0;
  while (continuer){
    printf("---------------------------------------------\n");
    printf("Menu :\n");
    printf("  1. Résoudre un problème (1 à 24)\n");
    printf("  2. Générer automatiquement les 48 traces\n");
    printf("  3. Lancer l'étude de compléxité\n");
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
      printf("Rentrer le numéro du problème (1 à 24) :");
      scanf(" %d",&numeroProbleme);
      char chemin[100];
      snprintf(chemin,sizeof(chemin),"../problème/probl_me_%d.txt",numeroProbleme);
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
        snprintf(chemin_prob, sizeof(chemin_prob), "../problème/probl_me_%d.txt", k);

        // 1. Trace Nord-Ouest 

        snprintf(chemin_trace, sizeof(chemin_trace), "../trace/2-4-trace%d-no.txt", k);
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
        snprintf(chemin_trace, sizeof(chemin_trace), "../trace/2-4-trace%d-bh.txt", k);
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

      // Restauration de l'affichage dans le terminal Linux
      freopen("/dev/tty", "w", stdout);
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
