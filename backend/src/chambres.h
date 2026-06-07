/**
 * ============================================================
 *  HOTEL PRESTIGE — chambres.h
 * ============================================================
 */
#ifndef CHAMBRES_H
#define CHAMBRES_H

#include "types.h"

/* ─── Affichage ─── */
void afficher_chambre(const Chambre *c);
void afficher_chambres_disponibles(void);
void afficher_toutes_chambres(void);

/* ─── Tris ─── */
void tri_insertion_prix(Chambre chambres[], int n);            /* croissant prix */
void tri_insertion_id(Chambre chambres[], int n);              /* croissant ID   */
void tri_fusion_type(Chambre chambres[], int gauche, int droite);
void tri_selection_capacite(Chambre chambres[], int n);        /* croissant cap  */

void afficher_chambres_triees_prix(void);
void afficher_chambres_triees_type(void);
void afficher_chambres_triees_capacite(void);

/* ─── Recherche ─── */
Chambre *rechercher_chambre_par_id(Chambre chambres[], int nb, int id);
int      recherche_binaire_id(Chambre chambres[], int nb, int id); /* index */
void     rechercher_chambres_par_type(const char *type);
void     rechercher_chambres_par_prix(float min, float max);

/* ─── Opérations ─── */
ErrCode modifier_statut_chambre(int id, int nouveau_statut);
ErrCode ajouter_chambre(void);
ErrCode modifier_chambre(int id);
ErrCode supprimer_chambre(int id);

/* ─── Statistiques ─── */
void afficher_stats_chambres(void);

/* ─── Menu ─── */
void menu_chambres(void);

#endif /* CHAMBRES_H */
