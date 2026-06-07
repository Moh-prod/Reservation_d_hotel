/**
 * ============================================================
 *  HOTEL PRESTIGE — fichiers.h
 *  Persistance des données (binaire + CSV)
 * ============================================================
 */
#ifndef FICHIERS_H
#define FICHIERS_H

#include "types.h"

/* ─── Chambres ─── */
ErrCode charger_chambres(Chambre chambres[], int *nb);
ErrCode sauvegarder_chambres(const Chambre chambres[], int nb);
ErrCode charger_chambres_filtrees(Chambre chambres[], int *nb, StatutChambre statut);

/* ─── Réservations ─── */
ErrCode charger_reservations(Reservation reservations[], int *nb);
ErrCode sauvegarder_reservations(const Reservation reservations[], int nb);
ErrCode ajouter_reservation(const Reservation *r);

/* ─── Clients ─── */
ErrCode charger_clients(Client clients[], int *nb);
ErrCode sauvegarder_clients(const Client clients[], int nb);
ErrCode upsert_client(const Client *c);   /* Insère ou met à jour */

/* ─── Export / Rapport ─── */
ErrCode exporter_reservations_csv(const Reservation reservations[], int nb,
                                   const char *chemin);
ErrCode exporter_rapport_txt(const char *chemin);

/* ─── Initialisation ─── */
void initialiser_fichiers(void);   /* Crée les fichiers par défaut si absents */

#endif /* FICHIERS_H */
