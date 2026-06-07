/**
 * ============================================================
 *  HOTEL PRESTIGE — reservations.h
 * ============================================================
 */
#ifndef RESERVATIONS_H
#define RESERVATIONS_H

#include "types.h"

/* ─── Affichage ─── */
void afficher_reservation(const Reservation *r);
void afficher_reservations_actives(void);
void afficher_toutes_reservations(void);

/* ─── Tris ─── */
void tri_insertion_nom(Reservation t[], int n);
void tri_insertion_montant(Reservation t[], int n);
void tri_fusion_date(Reservation t[], int g, int d);
void tri_rapide_id(Reservation t[], int g, int d);

void afficher_reservations_triees_nom(void);
void afficher_reservations_triees_date(void);
void afficher_reservations_triees_montant(void);

/* ─── Recherche ─── */
Reservation *rechercher_reservation_par_id(Reservation t[], int nb, int id);
void         rechercher_reservations_par_client(const char *nom);
void         rechercher_reservations_par_chambre(int id_chambre);
void         rechercher_reservations_par_periode(Date debut, Date fin);

/* ─── CRUD ─── */
ErrCode nouvelle_reservation(void);
ErrCode modifier_reservation(int id);
ErrCode annuler_reservation(void);
ErrCode checkout_reservation(int id);

/* ─── Validation ─── */
int     chambre_libre_pour_periode(int id_chambre, Date arr, Date dep,
                                   int exclure_res_id);

/* ─── Statistiques ─── */
void    afficher_stats_reservations(void);
void    calculer_stats(StatsHotel *stats);

/* ─── ID ─── */
int     generer_id_reservation(void);

/* ─── Menu ─── */
void    menu_reservations(void);

#endif /* RESERVATIONS_H */
