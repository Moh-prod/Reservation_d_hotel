/**
 * ============================================================
 *  HOTEL PRESTIGE — chambres.c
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
#include "chambres.h"
#include "fichiers.h"
#include "utils.h"

/* ══════════════════════════════════════════════════════════
   AFFICHAGE
   ══════════════════════════════════════════════════════════ */

void afficher_chambre(const Chambre *c) {
    char montant[32];
    formater_montant(c->prix_par_nuit, montant);
    const char *statut_color = (c->statut == CH_DISPONIBLE) ? GREEN :
                               (c->statut == CH_MAINTENANCE) ? YELLOW : RED;
    printf(DIM "  ┌─────────────────────────────────────────────┐\n" RESET);
    printf(DIM "  │" RESET GOLD BOLD "  Chambre %-3d" RESET DIM "                                │\n" RESET, c->id);
    printf(DIM "  ├─────────────────────────────────────────────┤\n" RESET);
    printf(DIM "  │" RESET "  Type       : " BOLD "%-29s" RESET DIM "│\n" RESET, c->type);
    printf(DIM "  │" RESET "  Prix/nuit  : " GOLD "%-29s" RESET DIM "│\n" RESET, montant);
    printf(DIM "  │" RESET "  Capacité   : %-2d personne(s)                  " DIM "│\n" RESET, c->capacite_max);
    printf(DIM "  │" RESET "  Étage      : %-29d" DIM "│\n" RESET, c->etage);
    printf(DIM "  │" RESET "  Statut     : %s%-29s" RESET DIM "│\n" RESET,
           statut_color, statut_chambre_string(c->statut));
    if (strlen(c->description) > 0)
        printf(DIM "  │" RESET "  Desc.      : %-29.29s" DIM "│\n" RESET, c->description);
    if (strlen(c->equipements) > 0)
        printf(DIM "  │" RESET "  Équip.     : %-29.29s" DIM "│\n" RESET, c->equipements);
    printf(DIM "  └─────────────────────────────────────────────┘\n" RESET);
}

static void afficher_entete_tableau(void) {
    printf(GOLD);
    printf("  ┌──────┬─────────────┬──────────────┬──────────┬───────────────┬──────────────┐\n");
    printf("  │  ID  │    Type     │  Prix/nuit   │  Étage   │   Capacité    │    Statut    │\n");
    printf("  ├──────┼─────────────┼──────────────┼──────────┼───────────────┼──────────────┤\n");
    printf(RESET);
}

static void afficher_ligne_chambre(const Chambre *c) {
    char montant[32];
    formater_montant(c->prix_par_nuit, montant);
    const char *statut_color = (c->statut == CH_DISPONIBLE) ? GREEN :
                               (c->statut == CH_MAINTENANCE) ? YELLOW : RED;
    const char *statut_label = statut_chambre_string(c->statut);
    printf(DIM "  │" RESET " %-4d " DIM "│" RESET " %-11s " DIM "│" RESET
           " %-12s " DIM "│" RESET "  Ét. %-2d  " DIM "│" RESET
           "  %-2d pers. max  " DIM "│" RESET " %s%-12s" RESET DIM " │\n" RESET,
           c->id, c->type, montant, c->etage,
           c->capacite_max, statut_color, statut_label);
}

static void afficher_pied_tableau(int nb) {
    printf(GOLD);
    printf("  └──────┴─────────────┴──────────────┴──────────┴───────────────┴──────────────┘\n");
    printf(RESET DIM "  %d chambre(s) affichée(s)\n\n" RESET, nb);
}

void afficher_chambres_disponibles(void) {
    Chambre chambres[MAX_CHAMBRES];
    int nb = 0;
    charger_chambres_filtrees(chambres, &nb, CH_DISPONIBLE);
    afficher_sous_titre("Chambres disponibles");
    if (nb == 0) { afficher_info("Aucune chambre disponible."); return; }
    afficher_entete_tableau();
    for (int i = 0; i < nb; i++) afficher_ligne_chambre(&chambres[i]);
    afficher_pied_tableau(nb);
}

void afficher_toutes_chambres(void) {
    Chambre chambres[MAX_CHAMBRES];
    int nb = 0;
    charger_chambres(chambres, &nb);
    afficher_sous_titre("Toutes les chambres");
    if (nb == 0) { afficher_info("Aucune chambre enregistrée."); return; }
    afficher_entete_tableau();
    for (int i = 0; i < nb; i++) afficher_ligne_chambre(&chambres[i]);
    afficher_pied_tableau(nb);
}

/* ══════════════════════════════════════════════════════════
   TRIS
   ══════════════════════════════════════════════════════════ */

/* --- Tri par insertion — prix croissant --- */
void tri_insertion_prix(Chambre chambres[], int n) {
    for (int i = 1; i < n; i++) {
        Chambre cle = chambres[i];
        int j = i - 1;
        while (j >= 0 && chambres[j].prix_par_nuit > cle.prix_par_nuit) {
            chambres[j + 1] = chambres[j];
            j--;
        }
        chambres[j + 1] = cle;
    }
}

/* --- Tri par insertion — ID croissant --- */
void tri_insertion_id(Chambre chambres[], int n) {
    for (int i = 1; i < n; i++) {
        Chambre cle = chambres[i];
        int j = i - 1;
        while (j >= 0 && chambres[j].id > cle.id) {
            chambres[j + 1] = chambres[j];
            j--;
        }
        chambres[j + 1] = cle;
    }
}

/* --- Tri par sélection — capacité croissante --- */
void tri_selection_capacite(Chambre chambres[], int n) {
    for (int i = 0; i < n - 1; i++) {
        int min_idx = i;
        for (int j = i + 1; j < n; j++)
            if (chambres[j].capacite_max < chambres[min_idx].capacite_max)
                min_idx = j;
        if (min_idx != i) {
            Chambre tmp = chambres[i];
            chambres[i] = chambres[min_idx];
            chambres[min_idx] = tmp;
        }
    }
}

/* --- Tri par fusion — type alphabétique --- */
static void fusionner_type(Chambre t[], int g, int m, int d) {
    int n1 = m - g + 1, n2 = d - m;
    Chambre *L = malloc(n1 * sizeof(Chambre));
    Chambre *R = malloc(n2 * sizeof(Chambre));
    if (!L || !R) { free(L); free(R); return; }
    for (int i = 0; i < n1; i++) L[i] = t[g + i];
    for (int j = 0; j < n2; j++) R[j] = t[m + 1 + j];
    int i = 0, j = 0, k = g;
    while (i < n1 && j < n2)
        t[k++] = (strcmp(L[i].type, R[j].type) <= 0) ? L[i++] : R[j++];
    while (i < n1) t[k++] = L[i++];
    while (j < n2) t[k++] = R[j++];
    free(L); free(R);
}

void tri_fusion_type(Chambre chambres[], int gauche, int droite) {
    if (gauche < droite) {
        int milieu = gauche + (droite - gauche) / 2;
        tri_fusion_type(chambres, gauche, milieu);
        tri_fusion_type(chambres, milieu + 1, droite);
        fusionner_type(chambres, gauche, milieu, droite);
    }
}

void afficher_chambres_triees_prix(void) {
    Chambre chambres[MAX_CHAMBRES];
    int nb = 0;
    charger_chambres_filtrees(chambres, &nb, CH_DISPONIBLE);
    tri_insertion_prix(chambres, nb);
    afficher_sous_titre("Chambres disponibles — triées par prix (tri insertion)");
    if (nb == 0) { afficher_info("Aucune chambre disponible."); return; }
    afficher_entete_tableau();
    for (int i = 0; i < nb; i++) afficher_ligne_chambre(&chambres[i]);
    afficher_pied_tableau(nb);
}

void afficher_chambres_triees_type(void) {
    Chambre chambres[MAX_CHAMBRES];
    int nb = 0;
    charger_chambres(chambres, &nb);
    if (nb > 1) tri_fusion_type(chambres, 0, nb - 1);
    afficher_sous_titre("Toutes les chambres — triées par type (tri fusion)");
    if (nb == 0) { afficher_info("Aucune chambre enregistrée."); return; }
    afficher_entete_tableau();
    for (int i = 0; i < nb; i++) afficher_ligne_chambre(&chambres[i]);
    afficher_pied_tableau(nb);
}

void afficher_chambres_triees_capacite(void) {
    Chambre chambres[MAX_CHAMBRES];
    int nb = 0;
    charger_chambres_filtrees(chambres, &nb, CH_DISPONIBLE);
    tri_selection_capacite(chambres, nb);
    afficher_sous_titre("Chambres disponibles — triées par capacité (tri sélection)");
    if (nb == 0) { afficher_info("Aucune chambre disponible."); return; }
    afficher_entete_tableau();
    for (int i = 0; i < nb; i++) afficher_ligne_chambre(&chambres[i]);
    afficher_pied_tableau(nb);
}

/* ══════════════════════════════════════════════════════════
   RECHERCHE
   ══════════════════════════════════════════════════════════ */

Chambre *rechercher_chambre_par_id(Chambre chambres[], int nb, int id) {
    for (int i = 0; i < nb; i++)
        if (chambres[i].id == id) return &chambres[i];
    return NULL;
}

/* Recherche binaire — tableau trié par ID */
int recherche_binaire_id(Chambre chambres[], int nb, int id) {
    int g = 0, d = nb - 1;
    while (g <= d) {
        int m = g + (d - g) / 2;
        if (chambres[m].id == id) return m;
        if (chambres[m].id < id)  g = m + 1;
        else                      d = m - 1;
    }
    return -1;
}

void rechercher_chambres_par_type(const char *type) {
    Chambre chambres[MAX_CHAMBRES];
    int nb = 0;
    charger_chambres(chambres, &nb);
    afficher_sous_titre("Résultats de recherche par type");
    afficher_entete_tableau();
    int found = 0;
    for (int i = 0; i < nb; i++) {
        if (strcasecmp(chambres[i].type, type) == 0) {
            afficher_ligne_chambre(&chambres[i]);
            found++;
        }
    }
    afficher_pied_tableau(found);
}

void rechercher_chambres_par_prix(float min, float max) {
    Chambre chambres[MAX_CHAMBRES];
    int nb = 0;
    charger_chambres(chambres, &nb);
    tri_insertion_prix(chambres, nb);
    afficher_sous_titre("Résultats de recherche par fourchette de prix");
    afficher_entete_tableau();
    int found = 0;
    for (int i = 0; i < nb; i++) {
        if (chambres[i].prix_par_nuit >= min && chambres[i].prix_par_nuit <= max) {
            afficher_ligne_chambre(&chambres[i]);
            found++;
        }
    }
    afficher_pied_tableau(found);
}

/* ══════════════════════════════════════════════════════════
   OPÉRATIONS CRUD
   ══════════════════════════════════════════════════════════ */

ErrCode modifier_statut_chambre(int id, int nouveau_statut) {
    Chambre chambres[MAX_CHAMBRES];
    int nb = 0;
    if (charger_chambres(chambres, &nb) != OK) return ERR_FICHIER;
    for (int i = 0; i < nb; i++) {
        if (chambres[i].id == id) {
            chambres[i].disponible = nouveau_statut;
            chambres[i].statut = (nouveau_statut == 2) ? CH_MAINTENANCE :
                                 (nouveau_statut == 1) ? CH_DISPONIBLE : CH_OCCUPEE;
            return sauvegarder_chambres(chambres, nb);
        }
    }
    return ERR_NON_TROUVE;
}

ErrCode ajouter_chambre(void) {
    Chambre chambres[MAX_CHAMBRES];
    int nb = 0;
    if (charger_chambres(chambres, &nb) != OK) return ERR_FICHIER;
    if (nb >= MAX_CHAMBRES) return ERR_PLEIN;

    afficher_sous_titre("Ajouter une chambre");
    Chambre c;
    memset(&c, 0, sizeof(Chambre));

    /* Trouver le prochain ID libre */
    tri_insertion_id(chambres, nb);
    c.id = (nb > 0) ? chambres[nb-1].id + 1 : 1;
    printf(CYAN "  ID automatique attribué : %d\n" RESET, c.id);

    printf("\n  Types disponibles : Simple, Double, Triple, Familial, Suite, Luxe\n");
    lire_chaine("Type de chambre", c.type, TYPE_MAX);
    c.type_enum    = type_chambre_depuis_string(c.type);
    c.capacite_max = capacite_depuis_type(c.type_enum);
    c.prix_par_nuit = lire_float("Prix par nuit (FCFA)", 10000.0f, 2000000.0f);
    c.etage         = lire_entier("Étage", 0, 20);
    lire_chaine("Description", c.description, sizeof(c.description));
    lire_chaine("Équipements (séparés par virgule)", c.equipements, sizeof(c.equipements));
    c.disponible = 1;
    c.statut     = CH_DISPONIBLE;

    chambres[nb] = c;
    ErrCode e = sauvegarder_chambres(chambres, nb + 1);
    if (e == OK) {
        char log[64];
        sprintf(log, "Chambre %d (%s) ajoutée", c.id, c.type);
        log_action("AJOUT_CHAMBRE", log);
        afficher_succes("Chambre ajoutée avec succès.");
    }
    return e;
}

ErrCode modifier_chambre(int id) {
    Chambre chambres[MAX_CHAMBRES];
    int nb = 0;
    if (charger_chambres(chambres, &nb) != OK) return ERR_FICHIER;
    int idx = -1;
    for (int i = 0; i < nb; i++)
        if (chambres[i].id == id) { idx = i; break; }
    if (idx == -1) { afficher_erreur("Chambre introuvable."); return ERR_NON_TROUVE; }

    Chambre *c = &chambres[idx];
    afficher_sous_titre("Modifier la chambre");
    afficher_chambre(c);

    printf("  Types disponibles : Simple, Double, Triple, Familial, Suite, Luxe\n");
    printf("  Type actuel [%s] (Entrée pour conserver) : ", c->type);
    char buf[TYPE_MAX];
    fgets(buf, sizeof(buf), stdin);
    buf[strcspn(buf, "\n")] = '\0';
    if (strlen(buf) > 0) {
        strncpy(c->type, buf, TYPE_MAX - 1);
        c->type_enum = type_chambre_depuis_string(c->type);
    }

    printf("  Prix actuel [%.2f FCFA] (0 pour conserver) : ", c->prix_par_nuit);
    float p = 0.0f;
    scanf("%f", &p); clear_buffer();
    if (p > 0) c->prix_par_nuit = p;

    printf("  Étage actuel [%d] (-1 pour conserver) : ", c->etage);
    int etage = -1;
    scanf("%d", &etage); clear_buffer();
    if (etage >= 0) c->etage = etage;

    printf("  Statut : 1=Disponible  0=Occupée  2=Maintenance [%d] : ", c->disponible);
    int stat = -1;
    scanf("%d", &stat); clear_buffer();
    if (stat >= 0 && stat <= 2) {
        c->disponible = stat;
        c->statut = (stat == 2) ? CH_MAINTENANCE : (stat == 1) ? CH_DISPONIBLE : CH_OCCUPEE;
    }

    ErrCode e = sauvegarder_chambres(chambres, nb);
    if (e == OK) afficher_succes("Chambre modifiée avec succès.");
    return e;
}

ErrCode supprimer_chambre(int id) {
    Chambre chambres[MAX_CHAMBRES];
    int nb = 0;
    if (charger_chambres(chambres, &nb) != OK) return ERR_FICHIER;
    int idx = -1;
    for (int i = 0; i < nb; i++)
        if (chambres[i].id == id) { idx = i; break; }
    if (idx == -1) { afficher_erreur("Chambre introuvable."); return ERR_NON_TROUVE; }
    if (chambres[idx].statut == CH_OCCUPEE) {
        afficher_erreur("Impossible de supprimer une chambre occupée.");
        return ERR_OCCUPE;
    }
    if (!lire_oui_non("Confirmer la suppression")) return OK;
    for (int i = idx; i < nb - 1; i++) chambres[i] = chambres[i + 1];
    ErrCode e = sauvegarder_chambres(chambres, nb - 1);
    if (e == OK) afficher_succes("Chambre supprimée.");
    return e;
}

/* ══════════════════════════════════════════════════════════
   STATISTIQUES
   ══════════════════════════════════════════════════════════ */

void afficher_stats_chambres(void) {
    Chambre chambres[MAX_CHAMBRES];
    int nb = 0;
    charger_chambres(chambres, &nb);

    int dispo = 0, occup = 0, maint = 0;
    int counts[7] = {0};
    float rev_potentiel = 0;

    for (int i = 0; i < nb; i++) {
        if (chambres[i].statut == CH_DISPONIBLE)  { dispo++; rev_potentiel += chambres[i].prix_par_nuit; }
        else if (chambres[i].statut == CH_OCCUPEE)   occup++;
        else                                          maint++;
        int t = (int)chambres[i].type_enum;
        if (t >= 0 && t < 7) counts[t]++;
    }

    afficher_sous_titre("Statistiques des chambres");
    afficher_double_separateur(58);
    printf(GOLD "  %-30s" RESET " : %d\n", "Total chambres", nb);
    printf(GREEN "  %-30s" RESET " : %d (%.0f%%)\n", "Disponibles",
           dispo, nb ? dispo * 100.0 / nb : 0);
    printf(RED "  %-30s" RESET " : %d (%.0f%%)\n", "Occupées",
           occup, nb ? occup * 100.0 / nb : 0);
    printf(YELLOW "  %-30s" RESET " : %d\n", "En maintenance", maint);
    afficher_separateur(58);
    printf("\n" GOLD "  Répartition par type :\n" RESET);
    const char *types[] = {"Inconnu","Simple","Double","Triple","Familial","Suite","Luxe"};
    for (int i = 1; i <= 6; i++) {
        if (counts[i] > 0)
            printf("  %-12s : %d chambre(s)\n", types[i], counts[i]);
    }
    afficher_separateur(58);
    char rev_buf[32];
    formater_montant(rev_potentiel, rev_buf);
    printf(GOLD "  %-30s" RESET " : %s/nuit\n", "Revenu potentiel si plein", rev_buf);
    printf("\n");
}

/* ══════════════════════════════════════════════════════════
   MENU CHAMBRES
   ══════════════════════════════════════════════════════════ */

void menu_chambres(void) {
    int choix;
    do {
        afficher_titre("GESTION DES CHAMBRES");
        printf(GOLD "  [1]" RESET " Voir les chambres disponibles\n");
        printf(GOLD "  [2]" RESET " Voir toutes les chambres\n");
        printf(GOLD "  [3]" RESET " Trier par prix (tri insertion)\n");
        printf(GOLD "  [4]" RESET " Trier par type (tri fusion)\n");
        printf(GOLD "  [5]" RESET " Trier par capacité (tri sélection)\n");
        printf(GOLD "  [6]" RESET " Rechercher par type\n");
        printf(GOLD "  [7]" RESET " Rechercher par fourchette de prix\n");
        printf(GOLD "  [8]" RESET " Ajouter une chambre\n");
        printf(GOLD "  [9]" RESET " Modifier une chambre\n");
        printf(GOLD " [10]" RESET " Supprimer une chambre\n");
        printf(GOLD " [11]" RESET " Statistiques\n");
        printf(GOLD "  [0]" RESET " Retour au menu principal\n\n");

        choix = lire_entier("Votre choix", 0, 11);

        switch (choix) {
            case 1: afficher_chambres_disponibles();         break;
            case 2: afficher_toutes_chambres();              break;
            case 3: afficher_chambres_triees_prix();         break;
            case 4: afficher_chambres_triees_type();         break;
            case 5: afficher_chambres_triees_capacite();     break;
            case 6: {
                char type[TYPE_MAX];
                lire_chaine("Type à rechercher", type, TYPE_MAX);
                rechercher_chambres_par_type(type);          break;
            }
            case 7: {
                float min = lire_float("Prix minimum (FCFA)", 0, 5000000);
                float max = lire_float("Prix maximum (FCFA)", min, 5000000);
                rechercher_chambres_par_prix(min, max);      break;
            }
            case 8:  ajouter_chambre();                      break;
            case 9: {
                int id = lire_entier("ID de la chambre", 1, 9999);
                modifier_chambre(id);                        break;
            }
            case 10: {
                int id = lire_entier("ID de la chambre", 1, 9999);
                supprimer_chambre(id);                       break;
            }
            case 11: afficher_stats_chambres();              break;
            case 0: break;
        }
        if (choix != 0) pause_appuyer();
    } while (choix != 0);
}
