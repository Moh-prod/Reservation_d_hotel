/**
 * ============================================================
 *  HOTEL PRESTIGE — clients.c
 * ============================================================
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#ifdef _WIN32
#  define strcasecmp _stricmp
#else
#  include <strings.h>
#endif
#include "clients.h"
#include "fichiers.h"
#include "utils.h"
#include "reservations.h"

void afficher_client(const Client *c) {
    char total_buf[32];
    formater_montant(c->total_depense, total_buf);
    printf(GOLD "  ┌─────────────────────────────────────────────┐\n");
    printf("  │  Client #%-5d                               │\n" RESET, c->id_client);
    printf(DIM "  ├─────────────────────────────────────────────┤\n" RESET);
    printf(DIM "  │" RESET "  Nom      : " BOLD "%-29s " RESET DIM "│\n" RESET, c->nom_complet);
    printf(DIM "  │" RESET "  Identité : %-29s " DIM "│\n" RESET, c->identite);
    printf(DIM "  │" RESET "  Tél.     : %-29s " DIM "│\n" RESET, c->telephone);
    printf(DIM "  │" RESET "  Email    : %-29s " DIM "│\n" RESET, c->email);
    printf(DIM "  │" RESET "  Séjours  : " GOLD "%-3d" RESET "   Total dépensé : " GOLD "%-13s " RESET DIM "│\n" RESET,
           c->nb_sejours, total_buf);
    printf(GOLD "  └─────────────────────────────────────────────┘\n" RESET);
}

void afficher_tous_clients(void) {
    Client clients[MAX_CLIENTS]; int nb = 0;
    charger_clients(clients, &nb);
    afficher_sous_titre("Tous les clients");
    if (nb == 0) { afficher_info("Aucun client enregistré."); return; }
    printf(GOLD);
    printf("  ┌────┬──────────────────────────────┬───────────────────┬──────────┬──────────────────┐\n");
    printf("  │ ID │  Nom complet                 │  Email            │ Séjours  │  Total dépensé   │\n");
    printf("  ├────┼──────────────────────────────┼───────────────────┼──────────┼──────────────────┤\n");
    printf(RESET);
    for (int i = 0; i < nb; i++) {
        char tot[32]; formater_montant(clients[i].total_depense, tot);
        printf(DIM "  │" RESET " %-2d " DIM "│" RESET " %-28.28s " DIM "│" RESET
               " %-17.17s " DIM "│" RESET "  %5d   " DIM "│" RESET " %-16s " DIM "│\n" RESET,
               clients[i].id_client, clients[i].nom_complet,
               clients[i].email, clients[i].nb_sejours, tot);
    }
    printf(GOLD "  └────┴──────────────────────────────┴───────────────────┴──────────┴──────────────────┘\n" RESET);
    printf(DIM "  %d client(s)\n\n" RESET, nb);
}

void afficher_clients_fideles(void) {
    Client clients[MAX_CLIENTS]; int nb = 0;
    charger_clients(clients, &nb);
    /* Tri par insertion — nb séjours décroissant */
    for (int i = 1; i < nb; i++) {
        Client cle = clients[i]; int j = i - 1;
        while (j >= 0 && clients[j].nb_sejours < cle.nb_sejours) {
            clients[j+1] = clients[j]; j--;
        }
        clients[j+1] = cle;
    }
    afficher_sous_titre("Clients les plus fidèles");
    if (nb == 0) { afficher_info("Aucun client."); return; }
    int top = nb < 10 ? nb : 10;
    for (int i = 0; i < top; i++) {
        char tot[32]; formater_montant(clients[i].total_depense, tot);
        printf(GOLD "  #%-2d" RESET " %-28s  %d séjour(s)  " GOLD "%s\n" RESET,
               i+1, clients[i].nom_complet, clients[i].nb_sejours, tot);
    }
    printf("\n");
}

void rechercher_client_par_nom(const char *nom) {
    Client clients[MAX_CLIENTS]; int nb = 0;
    charger_clients(clients, &nb);
    int found = 0;
    for (int i = 0; i < nb; i++) {
        char cmp[NOM_MAX], cible[NOM_MAX];
        strncpy(cmp, clients[i].nom_complet, NOM_MAX-1);
        strncpy(cible, nom, NOM_MAX-1);
        for (int k=0;cmp[k];k++)   cmp[k]  =tolower((unsigned char)cmp[k]);
        for (int k=0;cible[k];k++) cible[k]=tolower((unsigned char)cible[k]);
        if (strstr(cmp, cible)) { afficher_client(&clients[i]); found++; }
    }
    if (!found) afficher_info("Aucun client trouvé.");
}

void menu_clients(void) {
    int choix;
    do {
        afficher_titre("GESTION DES CLIENTS");
        printf(GOLD "  [1]" RESET "  Voir tous les clients\n");
        printf(GOLD "  [2]" RESET "  Clients les plus fidèles\n");
        printf(GOLD "  [3]" RESET "  Rechercher un client\n");
        printf(GOLD "  [4]" RESET "  Historique réservations d'un client\n");
        printf(GOLD "  [0]" RESET "  Retour\n\n");
        choix = lire_entier("Votre choix", 0, 4);
        switch (choix) {
            case 1: afficher_tous_clients();                          break;
            case 2: afficher_clients_fideles();                       break;
            case 3: {
                char nom[NOM_MAX];
                lire_chaine("Nom à rechercher", nom, NOM_MAX);
                rechercher_client_par_nom(nom);                       break;
            }
            case 4: {
                char nom[NOM_MAX];
                lire_chaine("Nom du client", nom, NOM_MAX);
                rechercher_reservations_par_client(nom);              break;
            }
            case 0: break;
        }
        if (choix != 0) pause_appuyer();
    } while (choix != 0);
}
