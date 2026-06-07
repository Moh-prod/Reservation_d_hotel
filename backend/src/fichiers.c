/**
 * ============================================================
 *  HOTEL PRESTIGE — fichiers.c
 * ============================================================
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include "fichiers.h"
#include "utils.h"

/* Données par défaut pour l'initialisation */
static const char *CHAMBRES_DEFAULT =
    "1;Simple;25000.00;1;1;Chambre simple standard;1;Climatisation,TV\n"
    "2;Double;35000.00;1;2;Chambre double confortable;1;Climatisation,TV,Minibar\n"
    "3;Suite;60000.00;1;2;Suite de luxe avec vue;2;Clim,TV,Jacuzzi,Minibar\n"
    "4;Simple;25000.00;1;1;Chambre simple standard;1;Climatisation,TV\n"
    "5;Suite;60000.00;1;2;Suite premium;2;Clim,TV,Jacuzzi,Minibar\n"
    "6;Simple;25000.00;1;1;Chambre simple;1;Climatisation,TV\n"
    "7;Double;35000.00;0;2;Chambre double vue jardin;1;Clim,TV,Minibar\n"
    "8;Suite;60000.00;0;2;Grande suite;2;Clim,TV,Jacuzzi\n"
    "9;Simple;25000.00;1;1;Chambre simple;1;Climatisation,TV\n"
    "10;Double;35000.00;1;2;Chambre double;1;Clim,TV,Minibar\n"
    "11;Suite;60000.00;0;2;Suite panoramique;3;Clim,TV,Jacuzzi,Terrasse\n"
    "12;Triple;70000.00;1;3;Chambre triple familiale;2;Clim,TV,Minibar\n"
    "13;Familial;100000.00;0;4;Suite familiale;2;Clim,TV,Cuisine,Salon\n"
    "14;Triple;70000.00;0;3;Chambre triple;2;Clim,TV\n"
    "15;Familial;150000.00;0;4;Grande suite familiale;3;Clim,TV,Cuisine,Salon,Jacuzzi\n"
    "16;Suite;60000.00;1;2;Suite executive;3;Clim,TV,Minibar,Bureau\n"
    "17;Luxe;300000.00;0;2;Penthouse;4;Clim,TV,Jacuzzi,Terrasse,Butler\n"
    "18;Double;35000.00;1;2;Chambre double standard;2;Clim,TV\n"
    "19;Luxe;300000.00;0;2;Suite royale;4;Clim,TV,Jacuzzi,Terrasse,Butler\n"
    "20;Simple;25000.00;1;1;Chambre simple;1;Clim,TV\n"
    "21;Familial;150000.00;0;4;Suite familiale deluxe;3;Clim,TV,Cuisine,Salon\n";

/* ══════════════════════════════════════════════════════════
   INITIALISATION
   ══════════════════════════════════════════════════════════ */

void initialiser_fichiers(void) {
    /* Crée le dossier data/ si besoin */
#ifdef _WIN32
    _mkdir("data");
#else
    mkdir("data", 0755);
#endif

    /* Fichier chambres par défaut */
    FILE *f = fopen(FICHIER_CHAMBRES, "r");
    if (!f) {
        f = fopen(FICHIER_CHAMBRES, "w");
        if (f) { fputs(CHAMBRES_DEFAULT, f); fclose(f); }
    } else {
        fclose(f);
    }

    /* Fichier réservations vide si absent */
    f = fopen(FICHIER_RESERVATIONS, "r");
    if (!f) {
        f = fopen(FICHIER_RESERVATIONS, "w");
        if (f) fclose(f);
    } else {
        fclose(f);
    }

    /* Fichier clients vide si absent */
    f = fopen(FICHIER_CLIENTS, "r");
    if (!f) {
        f = fopen(FICHIER_CLIENTS, "w");
        if (f) fclose(f);
    } else {
        fclose(f);
    }
}

/* ══════════════════════════════════════════════════════════
   CHAMBRES
   Format CSV : id;type;prix;disponible;capacite;description;etage;equipements
   ══════════════════════════════════════════════════════════ */

ErrCode charger_chambres(Chambre chambres[], int *nb) {
    FILE *f = fopen(FICHIER_CHAMBRES, "r");
    if (!f) return ERR_FICHIER;
    *nb = 0;
    char ligne[512];
    while (fgets(ligne, sizeof(ligne), f) && *nb < MAX_CHAMBRES) {
        ligne[strcspn(ligne, "\n")] = '\0';
        if (strlen(ligne) < 3) continue;
        Chambre *c = &chambres[*nb];
        memset(c, 0, sizeof(Chambre));
        char dispo_buf[4];
        sscanf(ligne, "%d;%24[^;];%f;%3[^;];%d;%119[^;];%d;%199[^\n]",
               &c->id,
               c->type,
               &c->prix_par_nuit,
               dispo_buf,
               &c->capacite_max,
               c->description,
               &c->etage,
               c->equipements);
        c->disponible    = atoi(dispo_buf);
        c->statut        = (c->disponible == 2) ? CH_MAINTENANCE :
                           (c->disponible == 1)  ? CH_DISPONIBLE : CH_OCCUPEE;
        c->type_enum     = type_chambre_depuis_string(c->type);
        if (c->capacite_max == 0)
            c->capacite_max = capacite_depuis_type(c->type_enum);
        (*nb)++;
    }
    fclose(f);
    return OK;
}

ErrCode charger_chambres_filtrees(Chambre chambres[], int *nb, StatutChambre statut) {
    Chambre toutes[MAX_CHAMBRES];
    int total = 0;
    ErrCode e = charger_chambres(toutes, &total);
    if (e != OK) return e;
    *nb = 0;
    for (int i = 0; i < total; i++) {
        if ((int)statut == -1 || toutes[i].statut == statut)
            chambres[(*nb)++] = toutes[i];
    }
    return OK;
}

ErrCode sauvegarder_chambres(const Chambre chambres[], int nb) {
    FILE *f = fopen(FICHIER_CHAMBRES, "w");
    if (!f) return ERR_FICHIER;
    for (int i = 0; i < nb; i++) {
        fprintf(f, "%d;%s;%.2f;%d;%d;%s;%d;%s\n",
                chambres[i].id,
                chambres[i].type,
                chambres[i].prix_par_nuit,
                chambres[i].disponible,
                chambres[i].capacite_max,
                chambres[i].description,
                chambres[i].etage,
                chambres[i].equipements);
    }
    fclose(f);
    return OK;
}

/* ══════════════════════════════════════════════════════════
   RÉSERVATIONS
   Format CSV : id;nom;prenom;identite;tel;email;nationalite;
                j_arr;m_arr;a_arr;j_dep;m_dep;a_dep;
                id_chambre;nb_pers;montant;acompte;statut;
                j_creat;m_creat;a_creat;nb_nuits;observations
   ══════════════════════════════════════════════════════════ */

ErrCode charger_reservations(Reservation reservations[], int *nb) {
    FILE *f = fopen(FICHIER_RESERVATIONS, "r");
    if (!f) { *nb = 0; return OK; }
    *nb = 0;
    char ligne[1024];
    while (fgets(ligne, sizeof(ligne), f) && *nb < MAX_RESERVATIONS) {
        ligne[strcspn(ligne, "\n")] = '\0';
        if (strlen(ligne) < 5) continue;
        Reservation *r = &reservations[*nb];
        memset(r, 0, sizeof(Reservation));
        int stat_int = 1;
        sscanf(ligne,
               "%d;%59[^;];%59[^;];%24[^;];%19[^;];%59[^;];%39[^;];"
               "%d;%d;%d;%d;%d;%d;"
               "%d;%d;%f;%f;%d;"
               "%d;%d;%d;%d;%199[^\n]",
               &r->id_reservation,
               r->client.nom_complet, r->client.prenom,
               r->client.identite, r->client.telephone, r->client.email,
               r->client.nationalite,
               &r->date_arrivee.jour, &r->date_arrivee.mois, &r->date_arrivee.annee,
               &r->date_depart.jour,  &r->date_depart.mois,  &r->date_depart.annee,
               &r->id_chambre, &r->nombre_personnes,
               &r->montant_total, &r->acompte, &stat_int,
               &r->date_creation.jour, &r->date_creation.mois, &r->date_creation.annee,
               &r->nb_nuits,
               r->observations);
        r->statut  = (StatutReservation)stat_int;
        r->nb_nuits = date_diff_jours(r->date_arrivee, r->date_depart);
        if (r->nb_nuits < 0) r->nb_nuits = 0;
        (*nb)++;
    }
    fclose(f);
    return OK;
}

ErrCode sauvegarder_reservations(const Reservation reservations[], int nb) {
    FILE *f = fopen(FICHIER_RESERVATIONS, "w");
    if (!f) return ERR_FICHIER;
    for (int i = 0; i < nb; i++) {
        const Reservation *r = &reservations[i];
        fprintf(f,
                "%d;%s;%s;%s;%s;%s;%s;"
                "%d;%d;%d;%d;%d;%d;"
                "%d;%d;%.2f;%.2f;%d;"
                "%d;%d;%d;%d;%s\n",
                r->id_reservation,
                r->client.nom_complet, r->client.prenom,
                r->client.identite, r->client.telephone, r->client.email,
                r->client.nationalite,
                r->date_arrivee.jour, r->date_arrivee.mois, r->date_arrivee.annee,
                r->date_depart.jour,  r->date_depart.mois,  r->date_depart.annee,
                r->id_chambre, r->nombre_personnes,
                r->montant_total, r->acompte, (int)r->statut,
                r->date_creation.jour, r->date_creation.mois, r->date_creation.annee,
                r->nb_nuits,
                r->observations);
    }
    fclose(f);
    return OK;
}

ErrCode ajouter_reservation(const Reservation *r) {
    FILE *f = fopen(FICHIER_RESERVATIONS, "a");
    if (!f) return ERR_FICHIER;
    fprintf(f,
            "%d;%s;%s;%s;%s;%s;%s;"
            "%d;%d;%d;%d;%d;%d;"
            "%d;%d;%.2f;%.2f;%d;"
            "%d;%d;%d;%d;%s\n",
            r->id_reservation,
            r->client.nom_complet, r->client.prenom,
            r->client.identite, r->client.telephone, r->client.email,
            r->client.nationalite,
            r->date_arrivee.jour, r->date_arrivee.mois, r->date_arrivee.annee,
            r->date_depart.jour,  r->date_depart.mois,  r->date_depart.annee,
            r->id_chambre, r->nombre_personnes,
            r->montant_total, r->acompte, (int)r->statut,
            r->date_creation.jour, r->date_creation.mois, r->date_creation.annee,
            r->nb_nuits,
            r->observations);
    fclose(f);
    return OK;
}

/* ══════════════════════════════════════════════════════════
   CLIENTS
   ══════════════════════════════════════════════════════════ */

ErrCode charger_clients(Client clients[], int *nb) {
    FILE *f = fopen(FICHIER_CLIENTS, "r");
    if (!f) { *nb = 0; return OK; }
    *nb = 0;
    char ligne[512];
    while (fgets(ligne, sizeof(ligne), f) && *nb < MAX_CLIENTS) {
        ligne[strcspn(ligne, "\n")] = '\0';
        if (strlen(ligne) < 3) continue;
        Client *c = &clients[*nb];
        memset(c, 0, sizeof(Client));
        sscanf(ligne,
               "%d;%59[^;];%59[^;];%24[^;];%19[^;];%59[^;];%39[^;];%d;%f",
               &c->id_client,
               c->nom_complet, c->prenom, c->identite,
               c->telephone, c->email, c->nationalite,
               &c->nb_sejours, &c->total_depense);
        (*nb)++;
    }
    fclose(f);
    return OK;
}

ErrCode sauvegarder_clients(const Client clients[], int nb) {
    FILE *f = fopen(FICHIER_CLIENTS, "w");
    if (!f) return ERR_FICHIER;
    for (int i = 0; i < nb; i++) {
        fprintf(f, "%d;%s;%s;%s;%s;%s;%s;%d;%.2f\n",
                clients[i].id_client,
                clients[i].nom_complet, clients[i].prenom,
                clients[i].identite, clients[i].telephone,
                clients[i].email, clients[i].nationalite,
                clients[i].nb_sejours, clients[i].total_depense);
    }
    fclose(f);
    return OK;
}

ErrCode upsert_client(const Client *c) {
    Client clients[MAX_CLIENTS];
    int nb = 0;
    charger_clients(clients, &nb);
    for (int i = 0; i < nb; i++) {
        if (strcmp(clients[i].identite, c->identite) == 0) {
            clients[i].nb_sejours++;
            clients[i].total_depense += c->total_depense;
            return sauvegarder_clients(clients, nb);
        }
    }
    if (nb >= MAX_CLIENTS) return ERR_PLEIN;
    clients[nb] = *c;
    return sauvegarder_clients(clients, nb + 1);
}

/* ══════════════════════════════════════════════════════════
   EXPORT CSV
   ══════════════════════════════════════════════════════════ */

ErrCode exporter_reservations_csv(const Reservation reservations[], int nb,
                                   const char *chemin) {
    FILE *f = fopen(chemin, "w");
    if (!f) return ERR_FICHIER;
    /* En-tête */
    fprintf(f, "N_Reservation;Client;Identite;Telephone;Email;"
               "Date_Arrivee;Date_Depart;Nb_Nuits;Chambre;Nb_Personnes;"
               "Montant_FCFA;Acompte_FCFA;Statut\n");
    for (int i = 0; i < nb; i++) {
        const Reservation *r = &reservations[i];
        char s_arr[DATE_MAX], s_dep[DATE_MAX];
        date_to_string(r->date_arrivee, s_arr);
        date_to_string(r->date_depart,  s_dep);
        fprintf(f, "RES-%d;%s;%s;%s;%s;%s;%s;%d;%d;%d;%.2f;%.2f;%s\n",
                r->id_reservation,
                r->client.nom_complet, r->client.identite,
                r->client.telephone,   r->client.email,
                s_arr, s_dep, r->nb_nuits,
                r->id_chambre, r->nombre_personnes,
                r->montant_total, r->acompte,
                statut_reservation_string(r->statut));
    }
    fclose(f);
    return OK;
}
