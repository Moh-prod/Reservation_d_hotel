/**
 * ============================================================
 *  HOTEL PRESTIGE — reservations.c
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
#include "reservations.h"
#include "chambres.h"
#include "fichiers.h"
#include "utils.h"

/* ══════════════════════════════════════════════════════════
   AFFICHAGE
   ══════════════════════════════════════════════════════════ */

void afficher_reservation(const Reservation *r) {
    char s_arr[DATE_MAX], s_dep[DATE_MAX], s_crea[DATE_MAX];
    char montant_buf[32], acompte_buf[32];
    date_to_string(r->date_arrivee,  s_arr);
    date_to_string(r->date_depart,   s_dep);
    date_to_string(r->date_creation, s_crea);
    formater_montant(r->montant_total, montant_buf);
    formater_montant(r->acompte,       acompte_buf);

    const char *stat_color =
        (r->statut == RES_CONFIRMEE) ? GREEN :
        (r->statut == RES_EN_COURS)  ? CYAN  :
        (r->statut == RES_TERMINEE)  ? DIM   : RED;

    printf(GOLD "  ╔══════════════════════════════════════════════════╗\n");
    printf("  ║  RES-%-6d                        %s%-10s" GOLD "  ║\n",
           r->id_reservation, stat_color,
           statut_reservation_string(r->statut));
    printf(GOLD "  ╠══════════════════════════════════════════════════╣\n" RESET);

    printf(DIM "  ║" RESET BOLD "  CLIENT\n" RESET);
    printf(DIM "  ║" RESET "  Nom      : " BOLD "%-36s" RESET DIM "║\n" RESET,
           r->client.nom_complet);
    printf(DIM "  ║" RESET "  Identité : %-36s" DIM "║\n" RESET, r->client.identite);
    printf(DIM "  ║" RESET "  Tél.     : %-20s  Email : %-11s" DIM "║\n" RESET,
           r->client.telephone, r->client.email);

    printf(DIM "  ╠" RESET BOLD "  SÉJOUR\n" RESET);
    printf(DIM "  ║" RESET "  Chambre  : " GOLD "%-4d" RESET "   Arrivée  : %-12s"
           "  Départ   : %-6s" DIM "║\n" RESET,
           r->id_chambre, s_arr, s_dep);
    printf(DIM "  ║" RESET "  Durée    : " BOLD "%-3d nuit(s)" RESET
           "   Personnes: %-3d                   " DIM "║\n" RESET,
           r->nb_nuits, r->nombre_personnes);

    printf(DIM "  ╠" RESET BOLD "  FINANCIER\n" RESET);
    printf(DIM "  ║" RESET "  Total    : " GOLD BOLD "%-20s" RESET
           "  Acompte  : %-14s" DIM "║\n" RESET, montant_buf, acompte_buf);

    if (strlen(r->observations) > 0)
        printf(DIM "  ║" RESET "  Obs.     : %-44.44s" DIM "║\n" RESET, r->observations);

    printf(GOLD "  ╚══════════════════════════════════════════════════╝\n" RESET);
}

static void afficher_entete_liste(void) {
    printf(GOLD);
    printf("  ┌────────┬──────────────────────────┬────────┬────────────┬────────────┬──────┬──────────────┬──────────┐\n");
    printf("  │  N°    │  Client                  │Chambre │  Arrivée   │   Départ   │Nuits │   Montant    │  Statut  │\n");
    printf("  ├────────┼──────────────────────────┼────────┼────────────┼────────────┼──────┼──────────────┼──────────┤\n");
    printf(RESET);
}

static void afficher_ligne_reservation(const Reservation *r) {
    char s_arr[DATE_MAX], s_dep[DATE_MAX], mont[32];
    date_to_string(r->date_arrivee, s_arr);
    date_to_string(r->date_depart,  s_dep);
    formater_montant(r->montant_total, mont);
    const char *sc = (r->statut==RES_CONFIRMEE)?GREEN:(r->statut==RES_EN_COURS)?CYAN:(r->statut==RES_TERMINEE)?DIM:RED;
    printf(DIM "  │" RESET GOLD " RES-%-3d" RESET DIM " │" RESET
           " %-24.24s " DIM "│" RESET
           "  %4d  " DIM "│" RESET
           " %-10s " DIM "│" RESET
           " %-10s " DIM "│" RESET
           " %4d " DIM "│" RESET
           " %-12s " DIM "│" RESET
           " %s%-8.8s" RESET DIM " │\n" RESET,
           r->id_reservation,
           r->client.nom_complet,
           r->id_chambre,
           s_arr, s_dep,
           r->nb_nuits,
           mont,
           sc, statut_reservation_string(r->statut));
}

static void afficher_pied_liste(int nb) {
    printf(GOLD "  └────────┴──────────────────────────┴────────┴────────────┴────────────┴──────┴──────────────┴──────────┘\n" RESET);
    printf(DIM "  %d réservation(s) affichée(s)\n\n" RESET, nb);
}

void afficher_reservations_actives(void) {
    Reservation res[MAX_RESERVATIONS];
    int nb = 0;
    charger_reservations(res, &nb);
    afficher_sous_titre("Réservations actives");
    afficher_entete_liste();
    int cnt = 0;
    for (int i = 0; i < nb; i++)
        if (res[i].statut == RES_CONFIRMEE || res[i].statut == RES_EN_COURS) {
            afficher_ligne_reservation(&res[i]);
            cnt++;
        }
    if (cnt == 0) { printf(DIM "  (aucune réservation active)\n" RESET); }
    afficher_pied_liste(cnt);
}

void afficher_toutes_reservations(void) {
    Reservation res[MAX_RESERVATIONS];
    int nb = 0;
    charger_reservations(res, &nb);
    afficher_sous_titre("Toutes les réservations");
    if (nb == 0) { afficher_info("Aucune réservation enregistrée."); return; }
    afficher_entete_liste();
    for (int i = 0; i < nb; i++) afficher_ligne_reservation(&res[i]);
    afficher_pied_liste(nb);
}

/* ══════════════════════════════════════════════════════════
   TRIS
   ══════════════════════════════════════════════════════════ */

/* --- Tri par insertion — nom client --- */
void tri_insertion_nom(Reservation t[], int n) {
    for (int i = 1; i < n; i++) {
        Reservation cle = t[i];
        int j = i - 1;
        while (j >= 0 && strcasecmp(t[j].client.nom_complet,
                                     cle.client.nom_complet) > 0) {
            t[j + 1] = t[j];
            j--;
        }
        t[j + 1] = cle;
    }
}

/* --- Tri par insertion — montant décroissant --- */
void tri_insertion_montant(Reservation t[], int n) {
    for (int i = 1; i < n; i++) {
        Reservation cle = t[i];
        int j = i - 1;
        while (j >= 0 && t[j].montant_total < cle.montant_total) {
            t[j + 1] = t[j];
            j--;
        }
        t[j + 1] = cle;
    }
}

/* --- Tri par fusion — date d'arrivée croissante --- */
static void fusionner_date(Reservation t[], int g, int m, int d) {
    int n1 = m - g + 1, n2 = d - m;
    Reservation *L = malloc(n1 * sizeof(Reservation));
    Reservation *R = malloc(n2 * sizeof(Reservation));
    if (!L || !R) { free(L); free(R); return; }
    for (int i = 0; i < n1; i++) L[i] = t[g + i];
    for (int j = 0; j < n2; j++) R[j] = t[m + 1 + j];
    int i = 0, j = 0, k = g;
    while (i < n1 && j < n2) {
        if (date_avant(L[i].date_arrivee, R[j].date_arrivee) ||
            date_egale(L[i].date_arrivee, R[j].date_arrivee))
            t[k++] = L[i++];
        else
            t[k++] = R[j++];
    }
    while (i < n1) t[k++] = L[i++];
    while (j < n2) t[k++] = R[j++];
    free(L); free(R);
}

void tri_fusion_date(Reservation t[], int g, int d) {
    if (g < d) {
        int m = g + (d - g) / 2;
        tri_fusion_date(t, g, m);
        tri_fusion_date(t, m + 1, d);
        fusionner_date(t, g, m, d);
    }
}

/* --- Tri rapide — ID croissant --- */
static int partition_id(Reservation t[], int g, int d) {
    int pivot = t[d].id_reservation;
    int i = g - 1;
    for (int j = g; j < d; j++) {
        if (t[j].id_reservation <= pivot) {
            i++;
            Reservation tmp = t[i]; t[i] = t[j]; t[j] = tmp;
        }
    }
    Reservation tmp = t[i+1]; t[i+1] = t[d]; t[d] = tmp;
    return i + 1;
}

void tri_rapide_id(Reservation t[], int g, int d) {
    if (g < d) {
        int p = partition_id(t, g, d);
        tri_rapide_id(t, g, p - 1);
        tri_rapide_id(t, p + 1, d);
    }
}

void afficher_reservations_triees_nom(void) {
    Reservation res[MAX_RESERVATIONS]; int nb = 0;
    charger_reservations(res, &nb);
    tri_insertion_nom(res, nb);
    afficher_sous_titre("Réservations triées par nom client (tri insertion)");
    if (nb == 0) { afficher_info("Aucune réservation."); return; }
    afficher_entete_liste();
    for (int i = 0; i < nb; i++) afficher_ligne_reservation(&res[i]);
    afficher_pied_liste(nb);
}

void afficher_reservations_triees_date(void) {
    Reservation res[MAX_RESERVATIONS]; int nb = 0;
    charger_reservations(res, &nb);
    if (nb > 1) tri_fusion_date(res, 0, nb - 1);
    afficher_sous_titre("Réservations triées par date d'arrivée (tri fusion)");
    if (nb == 0) { afficher_info("Aucune réservation."); return; }
    afficher_entete_liste();
    for (int i = 0; i < nb; i++) afficher_ligne_reservation(&res[i]);
    afficher_pied_liste(nb);
}

void afficher_reservations_triees_montant(void) {
    Reservation res[MAX_RESERVATIONS]; int nb = 0;
    charger_reservations(res, &nb);
    tri_insertion_montant(res, nb);
    afficher_sous_titre("Réservations triées par montant décroissant (tri insertion)");
    if (nb == 0) { afficher_info("Aucune réservation."); return; }
    afficher_entete_liste();
    for (int i = 0; i < nb; i++) afficher_ligne_reservation(&res[i]);
    afficher_pied_liste(nb);
}

/* ══════════════════════════════════════════════════════════
   RECHERCHE
   ══════════════════════════════════════════════════════════ */

Reservation *rechercher_reservation_par_id(Reservation t[], int nb, int id) {
    for (int i = 0; i < nb; i++)
        if (t[i].id_reservation == id) return &t[i];
    return NULL;
}

void rechercher_reservations_par_client(const char *nom) {
    Reservation res[MAX_RESERVATIONS]; int nb = 0;
    charger_reservations(res, &nb);
    afficher_sous_titre("Résultats de recherche par client");
    afficher_entete_liste();
    int found = 0;
    for (int i = 0; i < nb; i++) {
        /* Recherche partielle insensible à la casse */
        char nom_lower[NOM_MAX], cible[NOM_MAX];
        strncpy(nom_lower, res[i].client.nom_complet, NOM_MAX - 1);
        strncpy(cible, nom, NOM_MAX - 1);
        for (int k = 0; nom_lower[k]; k++) nom_lower[k] = tolower((unsigned char)nom_lower[k]);
        for (int k = 0; cible[k];    k++) cible[k]     = tolower((unsigned char)cible[k]);
        if (strstr(nom_lower, cible)) {
            afficher_ligne_reservation(&res[i]);
            found++;
        }
    }
    afficher_pied_liste(found);
    if (found == 0) afficher_info("Aucune réservation trouvée pour ce client.");
}

void rechercher_reservations_par_chambre(int id_chambre) {
    Reservation res[MAX_RESERVATIONS]; int nb = 0;
    charger_reservations(res, &nb);
    afficher_sous_titre("Historique de la chambre");
    afficher_entete_liste();
    int found = 0;
    for (int i = 0; i < nb; i++)
        if (res[i].id_chambre == id_chambre) {
            afficher_ligne_reservation(&res[i]);
            found++;
        }
    afficher_pied_liste(found);
}

void rechercher_reservations_par_periode(Date debut, Date fin) {
    Reservation res[MAX_RESERVATIONS]; int nb = 0;
    charger_reservations(res, &nb);
    afficher_sous_titre("Réservations dans la période");
    afficher_entete_liste();
    int found = 0;
    for (int i = 0; i < nb; i++) {
        /* Chevauchement : arr < fin_periode ET dep > debut_periode */
        if (date_avant(res[i].date_arrivee, fin) &&
            date_avant(debut, res[i].date_depart)) {
            afficher_ligne_reservation(&res[i]);
            found++;
        }
    }
    afficher_pied_liste(found);
}

/* ══════════════════════════════════════════════════════════
   VALIDATION DISPONIBILITÉ
   ══════════════════════════════════════════════════════════ */

int chambre_libre_pour_periode(int id_chambre, Date arr, Date dep, int exclure_id) {
    Reservation res[MAX_RESERVATIONS]; int nb = 0;
    charger_reservations(res, &nb);
    for (int i = 0; i < nb; i++) {
        if (res[i].id_chambre != id_chambre)       continue;
        if (res[i].id_reservation == exclure_id)   continue;
        if (res[i].statut == RES_ANNULEE ||
            res[i].statut == RES_TERMINEE)          continue;
        /* Chevauchement */
        if (date_avant(arr, res[i].date_depart) &&
            date_avant(res[i].date_arrivee, dep))
            return 0;
    }
    return 1;
}

/* ══════════════════════════════════════════════════════════
   ID UNIQUE
   ══════════════════════════════════════════════════════════ */

int generer_id_reservation(void) {
    Reservation res[MAX_RESERVATIONS]; int nb = 0;
    charger_reservations(res, &nb);
    int max_id = 1000;
    for (int i = 0; i < nb; i++)
        if (res[i].id_reservation > max_id)
            max_id = res[i].id_reservation;
    return max_id + 1;
}

/* ══════════════════════════════════════════════════════════
   SAISIE CLIENT
   ══════════════════════════════════════════════════════════ */

static void saisir_client(Client *c) {
    afficher_sous_titre("Informations du client");
    lire_chaine("Nom complet",         c->nom_complet, NOM_MAX);
    lire_chaine("Prénom",              c->prenom,      NOM_MAX);

    while (1) {
        lire_chaine("N° identité (CIN/Passeport)", c->identite, IDENTITE_MAX);
        if (valider_chaine_non_vide(c->identite)) break;
        afficher_erreur("Numéro d'identité invalide.");
    }
    while (1) {
        lire_chaine("Téléphone", c->telephone, TEL_MAX);
        if (valider_telephone(c->telephone)) break;
        afficher_erreur("Numéro de téléphone invalide (min. 8 chiffres).");
    }
    while (1) {
        lire_chaine("Email", c->email, EMAIL_MAX);
        if (valider_email(c->email)) break;
        afficher_erreur("Adresse email invalide.");
    }
    lire_chaine("Nationalité", c->nationalite, 40);
}

/* ══════════════════════════════════════════════════════════
   NOUVELLE RÉSERVATION
   ══════════════════════════════════════════════════════════ */

ErrCode nouvelle_reservation(void) {
    afficher_titre("NOUVELLE RÉSERVATION");
    Reservation r;
    memset(&r, 0, sizeof(Reservation));

    /* 1 — Client */
    saisir_client(&r.client);

    /* 2 — Nombre de personnes */
    r.nombre_personnes = lire_entier("Nombre de personnes", 1, 8);

    /* 3 — Dates */
    afficher_sous_titre("Dates du séjour");
    Date today = date_today();
    do {
        date_saisir("Date d'arrivée",  &r.date_arrivee);
        if (!date_avant(today, r.date_arrivee) && !date_egale(today, r.date_arrivee))
            afficher_erreur("La date d'arrivée ne peut pas être dans le passé.");
        else break;
    } while (1);

    do {
        date_saisir("Date de départ", &r.date_depart);
        if (!date_avant(r.date_arrivee, r.date_depart))
            afficher_erreur("Le départ doit être après l'arrivée.");
        else break;
    } while (1);

    r.nb_nuits = date_diff_jours(r.date_arrivee, r.date_depart);

    /* 4 — Choix chambre */
    afficher_sous_titre("Chambres disponibles pour votre séjour");

    Chambre chambres_all[MAX_CHAMBRES]; int nb_ch = 0;
    charger_chambres(chambres_all, &nb_ch);

    /* Filtrer : disponibles + capacité suffisante + libres pour la période */
    Chambre dispo[MAX_CHAMBRES]; int nb_dispo = 0;
    for (int i = 0; i < nb_ch; i++) {
        Chambre *c = &chambres_all[i];
        if (c->statut != CH_DISPONIBLE) continue;
        if (c->capacite_max < r.nombre_personnes) continue;
        if (!chambre_libre_pour_periode(c->id, r.date_arrivee, r.date_depart, -1)) continue;
        dispo[nb_dispo++] = *c;
    }

    if (nb_dispo == 0) {
        afficher_erreur("Aucune chambre disponible pour ces critères (dates & personnes).");
        return ERR_NON_TROUVE;
    }

    /* Affichage tableau des chambres dispo */
    printf(GOLD);
    printf("  ┌──────┬─────────────┬──────────────────┬──────────┬──────────────────────────────────┐\n");
    printf("  │  ID  │    Type     │   Prix / nuit    │ Capacité │ Équipements                      │\n");
    printf("  ├──────┼─────────────┼──────────────────┼──────────┼──────────────────────────────────┤\n");
    printf(RESET);
    for (int i = 0; i < nb_dispo; i++) {
        char mont[32];
        formater_montant(dispo[i].prix_par_nuit, mont);
        printf(DIM "  │" RESET " %-4d " DIM "│" RESET " %-11s " DIM "│" RESET
               " %-16s " DIM "│" RESET " %4d p.  " DIM "│" RESET
               " %-32.32s " DIM "│\n" RESET,
               dispo[i].id, dispo[i].type, mont,
               dispo[i].capacite_max, dispo[i].equipements);
    }
    printf(GOLD "  └──────┴─────────────┴──────────────────┴──────────┴──────────────────────────────────┘\n" RESET);

    /* Sélection chambre */
    int id_ch;
    do {
        id_ch = lire_entier("ID de la chambre choisie", 1, 9999);
        /* Vérifier que cet ID est dans la liste dispo */
        int ok = 0;
        for (int i = 0; i < nb_dispo; i++)
            if (dispo[i].id == id_ch) { ok = 1; break; }
        if (ok) break;
        afficher_erreur("Cette chambre n'est pas disponible pour vos critères.");
    } while (1);

    /* Récupérer la chambre choisie */
    Chambre *ch = NULL;
    for (int i = 0; i < nb_dispo; i++)
        if (dispo[i].id == id_ch) { ch = &dispo[i]; break; }

    r.id_chambre    = id_ch;
    r.montant_total = ch->prix_par_nuit * r.nb_nuits;

    /* 5 — Acompte optionnel */
    if (lire_oui_non("Enregistrer un acompte")) {
        r.acompte = lire_float("Montant acompte (FCFA)", 0, r.montant_total);
    }

    /* 6 — Observations */
    printf(GOLD "  Observations (laisser vide si aucune)" RESET " : ");
    fgets(r.observations, sizeof(r.observations), stdin);
    r.observations[strcspn(r.observations, "\n")] = '\0';

    /* 7 — Récap & confirmation */
    char s_arr[DATE_MAX], s_dep[DATE_MAX], mont_buf[32];
    date_to_string(r.date_arrivee, s_arr);
    date_to_string(r.date_depart,  s_dep);
    formater_montant(r.montant_total, mont_buf);

    afficher_double_separateur(54);
    printf(GOLD BOLD "  RÉCAPITULATIF\n" RESET);
    afficher_double_separateur(54);
    printf("  Client   : " BOLD "%s %s\n" RESET, r.client.nom_complet, r.client.prenom);
    printf("  Chambre  : " GOLD "%d" RESET " (%s)\n", r.id_chambre, ch->type);
    printf("  Séjour   : %s → %s  (" BOLD "%d nuit(s)" RESET ")\n",
           s_arr, s_dep, r.nb_nuits);
    printf("  Personnes: %d\n", r.nombre_personnes);
    printf("  Montant  : " GOLD BOLD "%s\n" RESET, mont_buf);
    if (r.acompte > 0) {
        char ac[32]; formater_montant(r.acompte, ac);
        printf("  Acompte  : " GREEN "%s\n" RESET, ac);
    }
    afficher_double_separateur(54);

    if (!lire_oui_non("Confirmer cette réservation")) {
        afficher_avertissement("Réservation annulée.");
        return OK;
    }

    /* 8 — Sauvegarde */
    r.id_reservation = generer_id_reservation();
    r.statut         = RES_CONFIRMEE;
    r.date_creation  = date_today();

    ErrCode e = ajouter_reservation(&r);
    if (e != OK) { afficher_erreur("Erreur d'enregistrement."); return e; }

    /* Marquer chambre occupée */
    modifier_statut_chambre(id_ch, 0);

    /* Mise à jour client */
    Client cli_update = r.client;
    cli_update.nb_sejours    = 1;
    cli_update.total_depense = r.montant_total;
    upsert_client(&cli_update);

    char log_buf[128];
    sprintf(log_buf, "RES-%d | Client: %s | Chambre: %d | Montant: %.2f FCFA",
            r.id_reservation, r.client.nom_complet,
            r.id_chambre, r.montant_total);
    log_action("NOUVELLE_RESERVATION", log_buf);

    printf(GREEN BOLD "\n  ╔════════════════════════════════════════════╗\n");
    printf("  ║   ✅  RÉSERVATION CONFIRMÉE                ║\n");
    printf("  ║   N°  RES-%-5d                             ║\n", r.id_reservation);
    printf("  ║   Chambre %-3d — %d nuit(s) — %s" RESET GREEN BOLD "  ║\n",
           r.id_chambre, r.nb_nuits, mont_buf);
    printf("  ╚════════════════════════════════════════════╝\n" RESET);

    return OK;
}

/* ══════════════════════════════════════════════════════════
   MODIFIER RÉSERVATION
   ══════════════════════════════════════════════════════════ */

ErrCode modifier_reservation(int id) {
    Reservation res[MAX_RESERVATIONS]; int nb = 0;
    charger_reservations(res, &nb);
    int idx = -1;
    for (int i = 0; i < nb; i++)
        if (res[i].id_reservation == id) { idx = i; break; }
    if (idx == -1) { afficher_erreur("Réservation introuvable."); return ERR_NON_TROUVE; }
    if (res[idx].statut == RES_ANNULEE) {
        afficher_erreur("Impossible de modifier une réservation annulée.");
        return ERR_INVALIDE;
    }

    afficher_titre("MODIFIER LA RÉSERVATION");
    afficher_reservation(&res[idx]);
    Reservation *r = &res[idx];

    printf(CYAN "  [1] Modifier les observations\n"
                "  [2] Modifier l'acompte\n"
                "  [3] Modifier le nombre de personnes\n"
                "  [0] Annuler\n" RESET);
    int choix = lire_entier("Choix", 0, 3);
    switch (choix) {
        case 1:
            printf(GOLD "  Nouvelles observations" RESET " : ");
            fgets(r->observations, sizeof(r->observations), stdin);
            r->observations[strcspn(r->observations, "\n")] = '\0';
            break;
        case 2:
            r->acompte = lire_float("Nouvel acompte (FCFA)", 0, r->montant_total);
            break;
        case 3: {
            Chambre ch[MAX_CHAMBRES]; int nch = 0;
            charger_chambres(ch, &nch);
            Chambre *chambre = rechercher_chambre_par_id(ch, nch, r->id_chambre);
            int cap = chambre ? chambre->capacite_max : 4;
            r->nombre_personnes = lire_entier("Nombre de personnes", 1, cap);
            break;
        }
        case 0: return OK;
    }

    ErrCode e = sauvegarder_reservations(res, nb);
    if (e == OK) afficher_succes("Réservation modifiée avec succès.");
    return e;
}

/* ══════════════════════════════════════════════════════════
   ANNULER RÉSERVATION
   ══════════════════════════════════════════════════════════ */

ErrCode annuler_reservation(void) {
    afficher_titre("ANNULATION DE RÉSERVATION");
    int id = lire_entier("N° de réservation à annuler", 1, 99999);

    Reservation res[MAX_RESERVATIONS]; int nb = 0;
    charger_reservations(res, &nb);
    int idx = -1;
    for (int i = 0; i < nb; i++)
        if (res[i].id_reservation == id) { idx = i; break; }

    if (idx == -1) { afficher_erreur("Réservation introuvable."); return ERR_NON_TROUVE; }
    if (res[idx].statut == RES_ANNULEE) {
        afficher_info("Cette réservation est déjà annulée.");
        return OK;
    }

    afficher_reservation(&res[idx]);
    afficher_avertissement("Cette action est irréversible !");

    if (!lire_oui_non("Confirmer l'annulation")) {
        afficher_info("Annulation abandonnée.");
        return OK;
    }

    int id_ch = res[idx].id_chambre;
    res[idx].statut = RES_ANNULEE;

    ErrCode e = sauvegarder_reservations(res, nb);
    if (e != OK) return e;

    /* Libérer la chambre uniquement si aucune autre réservation active ne l'occupe */
    int encore_occupee = 0;
    for (int i = 0; i < nb; i++) {
        if (i == idx) continue;
        if (res[i].id_chambre == id_ch &&
            (res[i].statut == RES_CONFIRMEE || res[i].statut == RES_EN_COURS))
            encore_occupee = 1;
    }
    if (!encore_occupee) modifier_statut_chambre(id_ch, 1);

    char log_buf[64];
    sprintf(log_buf, "RES-%d annulée (chambre %d)", id, id_ch);
    log_action("ANNULATION", log_buf);
    afficher_succes("Réservation annulée. La chambre a été libérée.");
    return OK;
}

/* ══════════════════════════════════════════════════════════
   CHECK-OUT
   ══════════════════════════════════════════════════════════ */

ErrCode checkout_reservation(int id) {
    Reservation res[MAX_RESERVATIONS]; int nb = 0;
    charger_reservations(res, &nb);
    int idx = -1;
    for (int i = 0; i < nb; i++)
        if (res[i].id_reservation == id) { idx = i; break; }
    if (idx == -1) { afficher_erreur("Réservation introuvable."); return ERR_NON_TROUVE; }
    if (res[idx].statut != RES_CONFIRMEE && res[idx].statut != RES_EN_COURS) {
        afficher_erreur("Cette réservation ne peut pas être clôturée.");
        return ERR_INVALIDE;
    }

    afficher_reservation(&res[idx]);

    /* Solde restant */
    float solde = res[idx].montant_total - res[idx].acompte;
    if (solde > 0) {
        char solde_buf[32];
        formater_montant(solde, solde_buf);
        printf(YELLOW BOLD "  Solde restant à régler : %s\n" RESET, solde_buf);
        if (lire_oui_non("Encaisser le solde")) {
            res[idx].acompte = res[idx].montant_total;
        }
    }

    if (!lire_oui_non("Confirmer le check-out")) return OK;

    res[idx].statut = RES_TERMINEE;
    ErrCode e = sauvegarder_reservations(res, nb);
    if (e == OK) {
        modifier_statut_chambre(res[idx].id_chambre, 1);
        char log_buf[64];
        sprintf(log_buf, "RES-%d terminée (chambre %d libérée)", id, res[idx].id_chambre);
        log_action("CHECKOUT", log_buf);
        afficher_succes("Check-out effectué. La chambre a été libérée.");
    }
    return e;
}

/* ══════════════════════════════════════════════════════════
   STATISTIQUES
   ══════════════════════════════════════════════════════════ */

void calculer_stats(StatsHotel *stats) {
    memset(stats, 0, sizeof(StatsHotel));
    Chambre ch[MAX_CHAMBRES]; int nb_ch = 0;
    charger_chambres(ch, &nb_ch);
    stats->total_chambres = nb_ch;
    for (int i = 0; i < nb_ch; i++) {
        if (ch[i].statut == CH_DISPONIBLE)  stats->chambres_disponibles++;
        else if (ch[i].statut == CH_OCCUPEE) stats->chambres_occupees++;
        else                                  stats->chambres_maintenance++;
    }
    if (nb_ch > 0)
        stats->taux_occupation = (float)stats->chambres_occupees / nb_ch * 100.0f;

    Reservation res[MAX_RESERVATIONS]; int nb_res = 0;
    charger_reservations(res, &nb_res);
    stats->total_reservations = nb_res;
    float total_nuits = 0;
    for (int i = 0; i < nb_res; i++) {
        if (res[i].statut == RES_ANNULEE) continue;
        stats->revenu_total   += res[i].montant_total;
        stats->reservations_actives +=
            (res[i].statut == RES_CONFIRMEE || res[i].statut == RES_EN_COURS) ? 1 : 0;
        total_nuits += res[i].nb_nuits;
    }
    int actifs = stats->total_reservations - /* annulées */ 0;
    if (actifs > 0)
        stats->duree_moyenne_sejour = total_nuits / actifs;
    if (stats->revenu_total > 0 && total_nuits > 0)
        stats->revenu_moyen_nuit = stats->revenu_total / total_nuits;
}

void afficher_stats_reservations(void) {
    StatsHotel s;
    calculer_stats(&s);

    char rev_total[32], rev_nuit[32];
    formater_montant(s.revenu_total,      rev_total);
    formater_montant(s.revenu_moyen_nuit, rev_nuit);

    afficher_sous_titre("Statistiques des réservations");
    afficher_double_separateur(58);
    printf(GOLD "  %-32s" RESET " : %d\n", "Total réservations", s.total_reservations);
    printf(GREEN "  %-32s" RESET " : %d\n", "Réservations actives", s.reservations_actives);
    printf(CYAN "  %-32s" RESET " : %s\n", "Revenu total", rev_total);
    printf(CYAN "  %-32s" RESET " : %s\n", "Revenu moyen / nuit", rev_nuit);
    printf(YELLOW "  %-32s" RESET " : %.1f nuits\n", "Durée moyenne de séjour",
           s.duree_moyenne_sejour);
    printf(YELLOW "  %-32s" RESET " : %.1f%%\n", "Taux d'occupation", s.taux_occupation);
    afficher_double_separateur(58);

    /* Top chambres */
    Reservation res[MAX_RESERVATIONS]; int nb = 0;
    charger_reservations(res, &nb);
    int res_par_ch[MAX_CHAMBRES] = {0};
    float rev_par_ch[MAX_CHAMBRES] = {0};
    Chambre ch[MAX_CHAMBRES]; int nb_ch = 0;
    charger_chambres(ch, &nb_ch);
    for (int i = 0; i < nb; i++) {
        for (int j = 0; j < nb_ch; j++) {
            if (ch[j].id == res[i].id_chambre && res[i].statut != RES_ANNULEE) {
                res_par_ch[j]++;
                rev_par_ch[j] += res[i].montant_total;
            }
        }
    }
    printf("\n" GOLD "  Top chambres par revenu :\n" RESET);
    /* Tri simple par revenu décroissant (sélection) */
    int order[MAX_CHAMBRES];
    for (int i = 0; i < nb_ch; i++) order[i] = i;
    for (int i = 0; i < nb_ch - 1; i++)
        for (int j = i + 1; j < nb_ch; j++)
            if (rev_par_ch[order[j]] > rev_par_ch[order[i]]) {
                int t = order[i]; order[i] = order[j]; order[j] = t;
            }
    int shown = 0;
    for (int i = 0; i < nb_ch && shown < 5; i++) {
        int k = order[i];
        if (rev_par_ch[k] == 0) break;
        char rv[32]; formater_montant(rev_par_ch[k], rv);
        printf("  Ch.%-3d %-10s : %3d séjour(s) → %s\n",
               ch[k].id, ch[k].type, res_par_ch[k], rv);
        shown++;
    }
    printf("\n");
}

/* ══════════════════════════════════════════════════════════
   MENU RÉSERVATIONS
   ══════════════════════════════════════════════════════════ */

void menu_reservations(void) {
    int choix;
    do {
        afficher_titre("GESTION DES RÉSERVATIONS");
        printf(GOLD "  [1]" RESET "  Nouvelle réservation\n");
        printf(GOLD "  [2]" RESET "  Voir les réservations actives\n");
        printf(GOLD "  [3]" RESET "  Voir toutes les réservations\n");
        printf(GOLD "  [4]" RESET "  Trier par nom client (tri insertion)\n");
        printf(GOLD "  [5]" RESET "  Trier par date d'arrivée (tri fusion)\n");
        printf(GOLD "  [6]" RESET "  Trier par montant (tri insertion)\n");
        printf(GOLD "  [7]" RESET "  Rechercher par client\n");
        printf(GOLD "  [8]" RESET "  Rechercher par chambre\n");
        printf(GOLD "  [9]" RESET "  Rechercher par période\n");
        printf(GOLD " [10]" RESET "  Modifier une réservation\n");
        printf(GOLD " [11]" RESET "  Annuler une réservation\n");
        printf(GOLD " [12]" RESET "  Check-out / Clôturer un séjour\n");
        printf(GOLD " [13]" RESET "  Statistiques\n");
        printf(GOLD "  [0]" RESET "  Retour au menu principal\n\n");

        choix = lire_entier("Votre choix", 0, 13);

        switch (choix) {
            case 1:  nouvelle_reservation();                       break;
            case 2:  afficher_reservations_actives();              break;
            case 3:  afficher_toutes_reservations();               break;
            case 4:  afficher_reservations_triees_nom();           break;
            case 5:  afficher_reservations_triees_date();          break;
            case 6:  afficher_reservations_triees_montant();       break;
            case 7: {
                char nom[NOM_MAX];
                lire_chaine("Nom du client", nom, NOM_MAX);
                rechercher_reservations_par_client(nom);           break;
            }
            case 8: {
                int id = lire_entier("ID chambre", 1, 9999);
                rechercher_reservations_par_chambre(id);           break;
            }
            case 9: {
                Date debut, fin;
                date_saisir("Date début", &debut);
                date_saisir("Date fin",   &fin);
                rechercher_reservations_par_periode(debut, fin);   break;
            }
            case 10: {
                int id = lire_entier("N° réservation", 1, 99999);
                modifier_reservation(id);                          break;
            }
            case 11: annuler_reservation();                        break;
            case 12: {
                int id = lire_entier("N° réservation", 1, 99999);
                checkout_reservation(id);                          break;
            }
            case 13: afficher_stats_reservations();                break;
            case 0:  break;
        }
        if (choix != 0) pause_appuyer();
    } while (choix != 0);
}
