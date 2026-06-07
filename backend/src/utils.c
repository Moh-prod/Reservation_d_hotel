/**
 * ============================================================
 *  HOTEL PRESTIGE — utils.c
 * ============================================================
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>
#ifdef _WIN32
#  include <strings.h>
#  define strcasecmp _stricmp
#else
#  define _POSIX_C_SOURCE 200809L
#  include <strings.h>
#endif
#include "utils.h"

/* ══════════════════════════════════════════════════════════
   DATE
   ══════════════════════════════════════════════════════════ */

Date date_today(void) {
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    Date d;
    d.jour  = tm_info->tm_mday;
    d.mois  = tm_info->tm_mon + 1;
    d.annee = tm_info->tm_year + 1900;
    return d;
}

Date date_from_string(const char *s) {
    Date d = {0, 0, 0};
    if (!s || strlen(s) < 5) return d;
    sscanf(s, "%d/%d/%d", &d.jour, &d.mois, &d.annee);
    return d;
}

void date_to_string(Date d, char *out) {
    sprintf(out, "%02d/%02d/%04d", d.jour, d.mois, d.annee);
}

/* Convertit une Date en jours juliens pour comparer */
static long date_to_jours_juliens(Date d) {
    int a = d.annee, m = d.mois, j = d.jour;
    return (long)(365.25 * (a + 4716)) + (int)(30.6001 * (m + 1)) + j - 1524;
}

int date_diff_jours(Date debut, Date fin) {
    return (int)(date_to_jours_juliens(fin) - date_to_jours_juliens(debut));
}

int date_valide(Date d) {
    if (d.annee < 2000 || d.annee > 2100) return 0;
    if (d.mois < 1    || d.mois > 12)    return 0;
    if (d.jour < 1    || d.jour > 31)    return 0;
    int jours_mois[] = {0,31,28,31,30,31,30,31,31,30,31,30,31};
    /* Année bissextile */
    if ((d.annee % 4 == 0 && d.annee % 100 != 0) || (d.annee % 400 == 0))
        jours_mois[2] = 29;
    return d.jour <= jours_mois[d.mois];
}

int date_avant(Date a, Date b) {
    return date_to_jours_juliens(a) < date_to_jours_juliens(b);
}

int date_egale(Date a, Date b) {
    return a.jour == b.jour && a.mois == b.mois && a.annee == b.annee;
}

void date_saisir(const char *label, Date *d) {
    char buf[DATE_MAX];
    while (1) {
        printf(GOLD "  %s" RESET " (JJ/MM/AAAA) : ", label);
        fgets(buf, sizeof(buf), stdin);
        buf[strcspn(buf, "\n")] = '\0';
        *d = date_from_string(buf);
        if (date_valide(*d)) break;
        afficher_erreur("Date invalide. Utilisez le format JJ/MM/AAAA.");
    }
}

/* ══════════════════════════════════════════════════════════
   VALIDATION
   ══════════════════════════════════════════════════════════ */

int valider_email(const char *email) {
    if (!email || strlen(email) < 5) return 0;
    const char *at = strchr(email, '@');
    if (!at || at == email) return 0;
    const char *dot = strchr(at, '.');
    if (!dot || dot == at + 1 || *(dot + 1) == '\0') return 0;
    return 1;
}

int valider_telephone(const char *tel) {
    if (!tel || strlen(tel) < 8) return 0;
    for (int i = 0; tel[i]; i++)
        if (!isdigit(tel[i]) && tel[i] != '+' && tel[i] != ' ' && tel[i] != '-')
            return 0;
    return 1;
}

int valider_chaine_non_vide(const char *s) {
    if (!s) return 0;
    for (int i = 0; s[i]; i++)
        if (!isspace((unsigned char)s[i])) return 1;
    return 0;
}

/* ══════════════════════════════════════════════════════════
   SAISIE SÉCURISÉE
   ══════════════════════════════════════════════════════════ */

void clear_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
}

void lire_chaine(const char *label, char *dest, int taille) {
    while (1) {
        printf(GOLD "  %s" RESET " : ", label);
        fgets(dest, taille, stdin);
        dest[strcspn(dest, "\n")] = '\0';
        if (valider_chaine_non_vide(dest)) break;
        afficher_erreur("Ce champ ne peut pas être vide.");
    }
}

int lire_entier(const char *label, int min, int max) {
    int val;
    char buf[32];
    while (1) {
        printf(GOLD "  %s" RESET " [%d-%d] : ", label, min, max);
        fgets(buf, sizeof(buf), stdin);
        if (sscanf(buf, "%d", &val) == 1 && val >= min && val <= max) return val;
        afficher_erreur("Valeur invalide.");
    }
}

float lire_float(const char *label, float min, float max) {
    float val;
    char buf[32];
    while (1) {
        printf(GOLD "  %s" RESET " (%.2f - %.2f) : ", label, min, max);
        fgets(buf, sizeof(buf), stdin);
        if (sscanf(buf, "%f", &val) == 1 && val >= min && val <= max) return val;
        afficher_erreur("Valeur invalide.");
    }
}

int lire_oui_non(const char *question) {
    char buf[8];
    while (1) {
        printf(GOLD "  %s" RESET " [o/n] : ", question);
        fgets(buf, sizeof(buf), stdin);
        char c = tolower((unsigned char)buf[0]);
        if (c == 'o' || c == 'y') return 1;
        if (c == 'n')             return 0;
        afficher_erreur("Tapez 'o' pour Oui ou 'n' pour Non.");
    }
}

/* ══════════════════════════════════════════════════════════
   AFFICHAGE
   ══════════════════════════════════════════════════════════ */

void afficher_titre(const char *titre) {
    int len = (int)strlen(titre);
    int larg = len + 8;
    printf("\n" GOLD BOLD);
    for (int i = 0; i < larg; i++) printf("═");
    printf("\n  ✦  %s  ✦\n", titre);
    for (int i = 0; i < larg; i++) printf("═");
    printf(RESET "\n\n");
}

void afficher_sous_titre(const char *sous_titre) {
    printf(GOLD "  ▸ " BOLD "%s" RESET "\n", sous_titre);
    printf(DIM "  ");
    for (int i = 0; i < (int)strlen(sous_titre) + 4; i++) printf("─");
    printf(RESET "\n");
}

void afficher_separateur(int largeur) {
    printf(DIM);
    for (int i = 0; i < largeur; i++) printf("─");
    printf(RESET "\n");
}

void afficher_double_separateur(int largeur) {
    printf(GOLD);
    for (int i = 0; i < largeur; i++) printf("═");
    printf(RESET "\n");
}

void afficher_succes(const char *msg) {
    printf(GREEN BOLD "\n  ✅  %s" RESET "\n\n", msg);
}

void afficher_erreur(const char *msg) {
    printf(RED BOLD "\n  ❌  %s" RESET "\n\n", msg);
}

void afficher_info(const char *msg) {
    printf(CYAN "  ℹ  %s" RESET "\n", msg);
}

void afficher_avertissement(const char *msg) {
    printf(YELLOW BOLD "  ⚠  %s" RESET "\n", msg);
}

void afficher_banniere(void) {
    effacer_ecran();
    printf(GOLD BOLD);
    printf("  ╔══════════════════════════════════════════════════════════╗\n");
    printf("  ║                                                          ║\n");
    printf("  ║          ✦  H Ô T E L   P R E S T I G E  ✦             ║\n");
    printf("  ║                                                          ║\n");
    printf("  ║         Système de Gestion Hôtelière — v2.0             ║\n");
    printf("  ║                                                          ║\n");
    printf("  ╚══════════════════════════════════════════════════════════╝\n");
    printf(RESET "\n");
}

void effacer_ecran(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void pause_appuyer(void) {
    printf(DIM "\n  Appuyez sur Entrée pour continuer..." RESET);
    clear_buffer();
}

/* ══════════════════════════════════════════════════════════
   FORMATAGE
   ══════════════════════════════════════════════════════════ */

void formater_montant(float montant, char *out) {
    long m = (long)montant;
    if (m >= 1000000)
        sprintf(out, "%.2f M FCFA", montant / 1000000.0f);
    else if (m >= 1000)
        sprintf(out, "%ld %03ld FCFA", m / 1000, m % 1000);
    else
        sprintf(out, "%ld FCFA", m);
}

const char *type_chambre_string(TypeChambre t) {
    switch (t) {
        case TYPE_SIMPLE:   return "Simple";
        case TYPE_DOUBLE:   return "Double";
        case TYPE_TRIPLE:   return "Triple";
        case TYPE_FAMILIAL: return "Familial";
        case TYPE_SUITE:    return "Suite";
        case TYPE_LUXE:     return "Luxe";
        default:            return "Inconnu";
    }
}

TypeChambre type_chambre_depuis_string(const char *s) {
    if (strcasecmp(s, "Simple")   == 0) return TYPE_SIMPLE;
    if (strcasecmp(s, "Double")   == 0) return TYPE_DOUBLE;
    if (strcasecmp(s, "Triple")   == 0) return TYPE_TRIPLE;
    if (strcasecmp(s, "Familial") == 0) return TYPE_FAMILIAL;
    if (strcasecmp(s, "Suite")    == 0) return TYPE_SUITE;
    if (strcasecmp(s, "Luxe")     == 0) return TYPE_LUXE;
    return TYPE_INCONNU;
}

int capacite_depuis_type(TypeChambre t) {
    switch (t) {
        case TYPE_SIMPLE:   return 1;
        case TYPE_DOUBLE:   return 2;
        case TYPE_TRIPLE:   return 3;
        case TYPE_FAMILIAL: return 4;
        case TYPE_SUITE:    return 2;
        case TYPE_LUXE:     return 2;
        default:            return 1;
    }
}

const char *statut_reservation_string(StatutReservation s) {
    switch (s) {
        case RES_CONFIRMEE: return "Confirmée";
        case RES_ANNULEE:   return "Annulée";
        case RES_TERMINEE:  return "Terminée";
        case RES_EN_COURS:  return "En cours";
        default:            return "Inconnu";
    }
}

const char *statut_chambre_string(StatutChambre s) {
    switch (s) {
        case CH_DISPONIBLE:  return "Disponible";
        case CH_OCCUPEE:     return "Occupée";
        case CH_MAINTENANCE: return "Maintenance";
        default:             return "Inconnu";
    }
}

/* ══════════════════════════════════════════════════════════
   LOGS
   ══════════════════════════════════════════════════════════ */

void log_action(const char *action, const char *details) {
    FILE *f = fopen(FICHIER_LOG, "a");
    if (!f) return;
    Date d = date_today();
    time_t t = time(NULL);
    struct tm *tm_info = localtime(&t);
    fprintf(f, "[%04d-%02d-%02d %02d:%02d:%02d] [%s] %s\n",
            d.annee, d.mois, d.jour,
            tm_info->tm_hour, tm_info->tm_min, tm_info->tm_sec,
            action, details);
    fclose(f);
}
