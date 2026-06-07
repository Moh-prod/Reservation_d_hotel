# Architecture du Système — Hôtel Prestige

## Vue d'ensemble

```
┌─────────────────────────────────────────────────────────────────────┐
│                    HÔTEL PRESTIGE — v2.0                            │
│                 Système de Gestion Hôtelière                        │
└─────────────────────────────────────────────────────────────────────┘
          │                                    │
          ▼                                    ▼
┌──────────────────┐                ┌──────────────────────┐
│   BACKEND (C)    │                │   FRONTEND (Web)     │
│  Application     │                │  Interface Graphique │
│  Console         │                │  HTML/CSS/JavaScript │
└──────────────────┘                └──────────────────────┘
          │                                    │
          │                                    │
          ▼                                    ▼
┌──────────────────────────────────────────────────────────────────┐
│                     COUCHE DONNÉES                               │
│                                                                  │
│  Backend C              Frontend Web                             │
│  ─────────              ────────────                             │
│  data/chambres.dat      localStorage (navigateur)               │
│  data/reservations.dat  ─ hp_chambres                           │
│  data/clients.dat       ─ hp_reservations                       │
│  data/hotel.log         ─ hp_log                                │
└──────────────────────────────────────────────────────────────────┘
```

---

## Architecture Backend C

```
backend/
├── Makefile
└── src/
    ├── types.h          ← Structures de données centrales
    │   ├── Chambre      (id, type, prix, statut, capacite, etage, equip)
    │   ├── Client       (id, nom, prenom, identite, tel, email, nationalite)
    │   ├── Reservation  (id, client, dates, chambre, montant, statut)
    │   ├── Date         (jour, mois, annee)
    │   └── StatsHotel   (taux_occupation, revenu_total, etc.)
    │
    ├── utils.h/.c       ← Utilitaires transversaux
    │   ├── Gestion des dates (julien, diff, validation)
    │   ├── Validation (email, telephone, chaines)
    │   ├── Saisie sécurisée (lire_entier, lire_chaine, lire_float)
    │   ├── Affichage coloré ANSI (titre, succès, erreur, tableaux)
    │   └── Journal (log_action → data/hotel.log)
    │
    ├── fichiers.h/.c    ← Persistance CSV
    │   ├── charger/sauvegarder chambres
    │   ├── charger/sauvegarder/ajouter réservations
    │   ├── charger/sauvegarder/upsert clients
    │   ├── exporter CSV
    │   └── initialiser_fichiers (création automatique)
    │
    ├── chambres.h/.c    ← Module chambres
    │   ├── CRUD complet (ajouter/modifier/supprimer)
    │   ├── Tri insertion (prix), fusion (type), sélection (capacité)
    │   ├── Recherche binaire (ID), linéaire (type, prix)
    │   └── Statistiques
    │
    ├── reservations.h/.c ← Module réservations
    │   ├── Nouvelle réservation (guidée, validée)
    │   ├── Annulation avec libération chambre
    │   ├── Check-out et clôture
    │   ├── Tri insertion (nom, montant), fusion (date), rapide (ID)
    │   ├── Recherche (client, chambre, période)
    │   └── Statistiques (revenu, taux, durée moyenne)
    │
    ├── clients.h/.c     ← Module clients
    │   ├── Registre auto (alimenté par réservations)
    │   ├── Fidélité et historique
    │   └── Recherche partielle
    │
    └── main.c           ← Point d'entrée
        ├── Splash / Tableau de bord au démarrage
        ├── Menu principal (5 modules)
        └── Menu rapports & export CSV
```

---

## Architecture Frontend Web

```
frontend/
├── index.html     ← Structure SPA + 7 modals
├── style.css      ← Design système complet (~700 lignes)
└── app.js         ← Logique complète (~700 lignes)

Pages :
  dashboard    → KPIs + 3 graphiques Chart.js + table récente
  chambres     → Grille filtrée + CRUD + 4 algorithmes de tri
  reservations → Table filtrée/triée + formulaire guidé + actions
  clients      → Table auto-construite depuis réservations
  rapports     → Graphiques avancés + tableau performances
  journal      → Historique horodaté de toutes les actions

Stockage :
  localStorage (navigateur) — persistant entre sessions
  Clés : hp_chambres, hp_reservations, hp_log, hp_init
```

---

## Algorithmes implémentés

### Backend C

| Algorithme        | Complexité   | Localisation      | Utilisé pour                   |
|-------------------|-------------|-------------------|-------------------------------|
| Tri insertion     | O(n²)       | chambres.c        | Prix, ID                      |
| Tri fusion        | O(n log n)  | chambres.c        | Type alphabétique             |
| Tri sélection     | O(n²)       | chambres.c        | Capacité                      |
| Tri insertion     | O(n²)       | reservations.c    | Nom client, montant           |
| Tri fusion        | O(n log n)  | reservations.c    | Date d'arrivée               |
| Tri rapide        | O(n log n)  | reservations.c    | ID réservation                |
| Recherche binaire | O(log n)    | chambres.c        | Chambre par ID (trié)         |
| Recherche linéaire| O(n)        | reservations.c    | Client, période, chambre      |

### Frontend JavaScript

| Algorithme        | Complexité   | Fonction JS       | Utilisé pour                   |
|-------------------|-------------|-------------------|-------------------------------|
| triInsertion()    | O(n²)       | app.js            | Prix, nom, montant            |
| triFusion()       | O(n log n)  | app.js            | Type, date                    |
| triSelection()    | O(n²)       | app.js            | Capacité                      |
| triRapide()       | O(n log n)  | app.js            | ID (QuickSort)                |
| rechercheBinaire()| O(log n)    | app.js            | Chambre par ID                |

---

## Flux de données — Nouvelle réservation

```
Utilisateur saisit les informations
         │
         ▼
Validation (nom, email, dates, capacité)
         │
         ▼
chambreLibrePeriode() ← Vérifie les chevauchements
         │
    ┌────┴────┐
    │         │
  Libre     Occupée
    │         │
    ▼         ▼
Calcul      Message
montant     d'erreur
    │
    ▼
Sauvegarde réservation
+ Mise à jour statut chambre
+ Mise à jour registre client (upsert)
+ Journal (log_action)
    │
    ▼
Confirmation affichée
```
