/**
 * ============================================================
 *  HOTEL PRESTIGE — main.c
 *  Système de Gestion Hôtelière — v2.0
 *
 *  Compilation :
 *    gcc -Wall -Wextra -o hotel src/main.c src/utils.c src/fichiers.c \
 *        src/chambres.c src/reservations.c src/clients.c -lm
 *
 *  Exécution :
 *    ./hotel
 * ============================================================
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "utils.h"
#include "fichiers.h"
#include "chambres.h"
#include "reservations.h"
#include "clients.h"

/* ──────────────────────────────────────────────────────────
   Tableau de bord principal
   ────────────────────────────────────────────────────────── */
static void afficher_tableau_de_bord(void) {
    StatsHotel s;
    calculer_stats(&s);

    char rev_total[32], rev_nuit[32];
    formater_montant(s.revenu_total,      rev_total);
    formater_montant(s.revenu_moyen_nuit, rev_nuit);

    afficher_titre("TABLEAU DE BORD");

    /* Ligne 1 : chambres */
    printf(GOLD "  ┌─────────────────────────────────────────────────────────┐\n");
    printf("  │           ÉTAT DU PARC HÔTELIER                         │\n");
    printf("  ├──────────────────┬──────────────────┬───────────────────┤\n" RESET);
    printf(DIM "  │" RESET GREEN BOLD "  Disponibles : %-2d " RESET DIM "│" RESET
           RED  BOLD "  Occupées : %-5d " RESET DIM "│" RESET
           YELLOW BOLD "  Maintenance : %-2d " RESET DIM "│\n" RESET,
           s.chambres_disponibles, s.chambres_occupees, s.chambres_maintenance);
    printf(DIM "  │  (sur %d total)   │  Taux : %5.1f%%    │                   │\n" RESET,
           s.total_chambres, s.taux_occupation);
    printf(GOLD "  └──────────────────┴──────────────────┴───────────────────┘\n\n" RESET);

    /* Ligne 2 : financier */
    printf(GOLD "  ┌────────────────────────────────┬────────────────────────┐\n");
    printf("  │    FINANCIER                   │   ACTIVITÉ             │\n");
    printf("  ├────────────────────────────────┼────────────────────────┤\n" RESET);
    printf(DIM "  │" RESET "  Revenu total   : " GOLD "%-12s" RESET DIM " │" RESET
               "  Réservations   : %-4d " DIM "│\n" RESET,
           rev_total, s.total_reservations);
    printf(DIM "  │" RESET "  Rev. moy./nuit : %-12s" DIM " │" RESET
               "  Actives        : %-4d " DIM "│\n" RESET,
           rev_nuit, s.reservations_actives);
    printf(DIM "  │" RESET "  Durée moy.     : %-3.1f nuits    " DIM " │" RESET
               "                        " DIM "│\n" RESET,
           s.duree_moyenne_sejour);
    printf(GOLD "  └────────────────────────────────┴────────────────────────┘\n\n" RESET);
}

/* ──────────────────────────────────────────────────────────
   Menu principal
   ────────────────────────────────────────────────────────── */
static void menu_rapports(void) {
    int choix;
    do {
        afficher_titre("RAPPORTS & EXPORTS");
        printf(GOLD "  [1]" RESET "  Tableau de bord complet\n");
        printf(GOLD "  [2]" RESET "  Statistiques chambres\n");
        printf(GOLD "  [3]" RESET "  Statistiques réservations\n");
        printf(GOLD "  [4]" RESET "  Exporter les réservations (CSV)\n");
        printf(GOLD "  [0]" RESET "  Retour\n\n");
        choix = lire_entier("Votre choix", 0, 4);
        switch (choix) {
            case 1: afficher_tableau_de_bord();      break;
            case 2: afficher_stats_chambres();       break;
            case 3: afficher_stats_reservations();   break;
            case 4: {
                Reservation res[MAX_RESERVATIONS]; int nb = 0;
                charger_reservations(res, &nb);
                char chemin[80];
                printf(GOLD "  Nom du fichier CSV" RESET " [export_reservations.csv] : ");
                fgets(chemin, sizeof(chemin), stdin);
                chemin[strcspn(chemin, "\n")] = '\0';
                if (strlen(chemin) == 0)
                    strcpy(chemin, "export_reservations.csv");
                ErrCode e = exporter_reservations_csv(res, nb, chemin);
                if (e == OK) {
                    char msg[128];
                    sprintf(msg, "Fichier exporté : %s (%d lignes)", chemin, nb);
                    afficher_succes(msg);
                } else {
                    afficher_erreur("Erreur lors de l'export.");
                }
                break;
            }
            case 0: break;
        }
        if (choix != 0) pause_appuyer();
    } while (choix != 0);
}

/* ──────────────────────────────────────────────────────────
   Point d'entrée
   ────────────────────────────────────────────────────────── */
int main(void) {
    /* Initialiser les fichiers de données */
    initialiser_fichiers();

    afficher_banniere();
    afficher_tableau_de_bord();
    pause_appuyer();

    int choix;
    do {
        afficher_banniere();

        printf(GOLD BOLD "  ╔══════════════════════════════════════╗\n");
        printf("  ║         MENU PRINCIPAL               ║\n");
        printf("  ╠══════════════════════════════════════╣\n" RESET);
        printf(GOLD "  ║  [1]" RESET "  🏨  Gestion des chambres        " GOLD "║\n" RESET);
        printf(GOLD "  ║  [2]" RESET "  📅  Gestion des réservations    " GOLD "║\n" RESET);
        printf(GOLD "  ║  [3]" RESET "  👥  Gestion des clients         " GOLD "║\n" RESET);
        printf(GOLD "  ║  [4]" RESET "  📊  Rapports & Exports          " GOLD "║\n" RESET);
        printf(GOLD "  ║  [5]" RESET "  🖥   Tableau de bord             " GOLD "║\n" RESET);
        printf(GOLD "  ╠══════════════════════════════════════╣\n" RESET);
        printf(GOLD "  ║  [0]" RESET "  ❌  Quitter                     " GOLD "║\n" RESET);
        printf(GOLD "  ╚══════════════════════════════════════╝\n\n" RESET);

        choix = lire_entier("Votre choix", 0, 5);

        switch (choix) {
            case 1: menu_chambres();      break;
            case 2: menu_reservations();  break;
            case 3: menu_clients();       break;
            case 4: menu_rapports();      break;
            case 5:
                afficher_tableau_de_bord();
                pause_appuyer();
                break;
            case 0:
                afficher_banniere();
                printf(GOLD BOLD
                    "\n  Merci d'avoir utilisé Hôtel Prestige Management.\n"
                    "  À très bientôt !\n\n" RESET);
                log_action("SYSTEME", "Application fermée normalement");
                break;
            default: break;
        }
    } while (choix != 0);

    return 0;
}
