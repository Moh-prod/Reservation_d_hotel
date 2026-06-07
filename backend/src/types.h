/**
 * ============================================================
 *  HOTEL PRESTIGE — Système de Gestion Hôtelière
 *  types.h — Structures de données centrales
 * ============================================================
 */
#ifndef TYPES_H
#define TYPES_H

#include <time.h>

/* ─── Constantes globales ─── */
#define MAX_CHAMBRES        100
#define MAX_RESERVATIONS    500
#define MAX_CLIENTS         500
#define NOM_MAX             60
#define IDENTITE_MAX        25
#define TEL_MAX             20
#define EMAIL_MAX           60
#define DATE_MAX            12
#define TYPE_MAX            25
#define FICHIER_CHAMBRES    "data/chambres.dat"
#define FICHIER_RESERVATIONS "data/reservations.dat"
#define FICHIER_CLIENTS     "data/clients.dat"
#define FICHIER_LOG         "data/hotel.log"

/* ─── Codes de retour ─── */
typedef enum {
    OK               =  0,
    ERR_FICHIER      = -1,
    ERR_NON_TROUVE   = -2,
    ERR_PLEIN        = -3,
    ERR_INVALIDE     = -4,
    ERR_OCCUPE       = -5,
    ERR_CAPACITE     = -6,
    ERR_DATE         = -7,
    ERR_DOUBLON      = -8
} ErrCode;

/* ─── Type de chambre ─── */
typedef enum {
    TYPE_SIMPLE    = 1,
    TYPE_DOUBLE    = 2,
    TYPE_TRIPLE    = 3,
    TYPE_FAMILIAL  = 4,
    TYPE_SUITE     = 5,
    TYPE_LUXE      = 6,
    TYPE_INCONNU   = 0
} TypeChambre;

/* ─── Statut de réservation ─── */
typedef enum {
    RES_CONFIRMEE  = 1,
    RES_ANNULEE    = 2,
    RES_TERMINEE   = 3,
    RES_EN_COURS   = 4
} StatutReservation;

/* ─── Statut de chambre ─── */
typedef enum {
    CH_DISPONIBLE  = 1,
    CH_OCCUPEE     = 0,
    CH_MAINTENANCE = 2
} StatutChambre;

/* ─── Date ─── */
typedef struct {
    int jour;
    int mois;
    int annee;
} Date;

/* ─── Client ─── */
typedef struct {
    int    id_client;
    char   nom_complet[NOM_MAX];
    char   prenom[NOM_MAX];
    char   identite[IDENTITE_MAX];
    char   telephone[TEL_MAX];
    char   email[EMAIL_MAX];
    char   nationalite[40];
    int    nb_sejours;
    float  total_depense;
    Date   date_inscription;
} Client;

/* ─── Chambre ─── */
typedef struct {
    int          id;
    TypeChambre  type_enum;
    char         type[TYPE_MAX];
    float        prix_par_nuit;
    int          capacite_max;
    StatutChambre statut;
    int          disponible;     /* 1 = dispo, 0 = occupée, 2 = maintenance */
    char         description[120];
    int          etage;
    char         equipements[200];
} Chambre;

/* ─── Réservation ─── */
typedef struct {
    int               id_reservation;
    Client            client;
    Date              date_arrivee;
    Date              date_depart;
    int               id_chambre;
    int               nombre_personnes;
    float             montant_total;
    float             acompte;
    StatutReservation statut;
    char              observations[200];
    Date              date_creation;
    int               nb_nuits;
} Reservation;

/* ─── Statistiques hôtel ─── */
typedef struct {
    int   total_chambres;
    int   chambres_disponibles;
    int   chambres_occupees;
    int   chambres_maintenance;
    int   total_reservations;
    int   reservations_actives;
    float revenu_total;
    float revenu_moyen_nuit;
    float taux_occupation;
    float duree_moyenne_sejour;
} StatsHotel;

#endif /* TYPES_H */
