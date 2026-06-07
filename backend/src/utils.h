/**
 * ============================================================
 *  HOTEL PRESTIGE — utils.h
 *  Utilitaires : dates, validation, affichage, logs
 * ============================================================
 */
#ifndef UTILS_H
#define UTILS_H

#include "types.h"

/* ─── Couleurs ANSI ─── */
#define RESET       "\033[0m"
#define BOLD        "\033[1m"
#define DIM         "\033[2m"
#define RED         "\033[31m"
#define GREEN       "\033[32m"
#define YELLOW      "\033[33m"
#define BLUE        "\033[34m"
#define MAGENTA     "\033[35m"
#define CYAN        "\033[36m"
#define WHITE       "\033[37m"
#define BG_BLUE     "\033[44m"
#define BG_GREEN    "\033[42m"

/* Couleur dorée (jaune vif) */
#define GOLD        "\033[38;5;220m"
#define GOLD_DIM    "\033[38;5;178m"
#define LINE_H      "\xE2\x94\x80"   /* ─ */
#define LINE_V      "\xE2\x94\x82"   /* │ */

/* ─── Date ─── */
Date        date_today(void);
Date        date_from_string(const char *s);
void        date_to_string(Date d, char *out);           /* "JJ/MM/AAAA" */
int         date_diff_jours(Date debut, Date fin);       /* nb jours entre deux dates */
int         date_valide(Date d);
int         date_avant(Date a, Date b);                  /* 1 si a < b */
int         date_egale(Date a, Date b);
void        date_saisir(const char *label, Date *d);

/* ─── Validation ─── */
int         valider_email(const char *email);
int         valider_telephone(const char *tel);
int         valider_chaine_non_vide(const char *s);

/* ─── Saisie sécurisée ─── */
void        clear_buffer(void);
void        lire_chaine(const char *label, char *dest, int taille);
int         lire_entier(const char *label, int min, int max);
float       lire_float(const char *label, float min, float max);
int         lire_oui_non(const char *question);

/* ─── Affichage ─── */
void        afficher_titre(const char *titre);
void        afficher_sous_titre(const char *sous_titre);
void        afficher_separateur(int largeur);
void        afficher_double_separateur(int largeur);
void        afficher_succes(const char *msg);
void        afficher_erreur(const char *msg);
void        afficher_info(const char *msg);
void        afficher_avertissement(const char *msg);
void        afficher_banniere(void);
void        effacer_ecran(void);
void        pause_appuyer(void);

/* ─── Formatage ─── */
void        formater_montant(float montant, char *out);  /* "1 450 000 FCFA" */
const char *type_chambre_string(TypeChambre t);
TypeChambre type_chambre_depuis_string(const char *s);
int         capacite_depuis_type(TypeChambre t);
const char *statut_reservation_string(StatutReservation s);
const char *statut_chambre_string(StatutChambre s);

/* ─── Logs ─── */
void        log_action(const char *action, const char *details);

#endif /* UTILS_H */
