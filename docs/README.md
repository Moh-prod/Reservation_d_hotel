# ✦ Hôtel Prestige — Système de Gestion Hôtelière Complet

> **Version 2.0** — Architecture double : Backend C console + Frontend Web HTML/CSS/JS

---

## 📁 Structure du projet

```
hotel_prestige_COMPLET/
│
├── 📂 backend/                  ← Application C (console professionnelle)
│   ├── Makefile
│   └── src/
│       ├── types.h              ← Structures centrales
│       ├── utils.h / utils.c    ← Dates, validation, affichage, logs
│       ├── fichiers.h / fichiers.c  ← Persistance CSV
│       ├── chambres.h / chambres.c  ← Module chambres
│       ├── reservations.h / reservations.c  ← Module réservations
│       ├── clients.h / clients.c    ← Module clients
│       └── main.c               ← Point d'entrée
│
├── 📂 frontend/                 ← Interface Web (ouvrir dans le navigateur)
│   ├── index.html               ← Application complète
│   ├── style.css                ← Thème Luxury Dark Gold
│   └── app.js                   ← Toute la logique JS
│
├── 📂 data_exemples/            ← Données de test pour le backend C
│   ├── chambres.dat
│   └── reservations.dat
│
└── 📂 docs/
    ├── README.md                ← Ce fichier
    └── ARCHITECTURE.md          ← Schémas et détails techniques
```

---

## 🚀 Démarrage rapide

### Interface Web (recommandé pour la démo)

```
1. Ouvrir le dossier frontend/
2. Double-cliquer sur index.html
3. L'application se lance dans le navigateur
```

> **Aucun serveur requis.** Fonctionne avec Chrome, Firefox, Edge, Safari.

---

### Application Console C

```bash
# 1. Aller dans le dossier backend
cd backend/

# 2. Compiler
make

# 3. Préparer les données de démo (optionnel)
mkdir -p data
cp ../data_exemples/chambres.dat    data/
cp ../data_exemples/reservations.dat data/

# 4. Lancer
./hotel
```

**Commandes Makefile disponibles :**

| Commande        | Action                              |
|-----------------|-------------------------------------|
| `make`          | Compiler le projet                  |
| `make run`      | Compiler et lancer directement      |
| `make debug`    | Compiler avec symboles de debug     |
| `make valgrind` | Analyser les fuites mémoire         |
| `make clean`    | Supprimer les fichiers compilés     |

---

## ✦ Fonctionnalités

### 🏨 Gestion des chambres

| Fonctionnalité                    | Backend C       | Frontend Web    |
|----------------------------------|-----------------|-----------------|
| Afficher les chambres            | ✅ Console table | ✅ Grille visuelle |
| Filtrer (dispo / occupée / maint)| ✅               | ✅               |
| Trier par prix                   | ✅ Tri insertion | ✅ Tri insertion |
| Trier par type                   | ✅ Tri fusion    | ✅ Tri fusion    |
| Trier par capacité               | ✅ Tri sélection | ✅ Tri sélection |
| Ajouter une chambre              | ✅               | ✅               |
| Modifier une chambre             | ✅               | ✅               |
| Supprimer une chambre            | ✅               | ✅               |
| Recherche binaire par ID         | ✅ O(log n)      | ✅ O(log n)      |
| Statistiques & répartition       | ✅               | ✅ Graphiques    |

### 📅 Gestion des réservations

| Fonctionnalité                        | Backend C        | Frontend Web     |
|--------------------------------------|------------------|------------------|
| Nouvelle réservation guidée           | ✅               | ✅               |
| Validation complète (dates, capacité) | ✅               | ✅               |
| Vérification chevauchement de période | ✅               | ✅               |
| Calcul automatique du montant         | ✅               | ✅ Temps réel    |
| Trier par nom client                  | ✅ Tri insertion  | ✅ Tri insertion |
| Trier par date d'arrivée             | ✅ Tri fusion     | ✅ Tri fusion    |
| Trier par montant                     | ✅ Tri insertion  | ✅ Tri insertion |
| Trier par ID                          | ✅ QuickSort      | ✅ QuickSort     |
| Recherche par client (partielle)      | ✅               | ✅               |
| Recherche par chambre                 | ✅               | ✅               |
| Recherche par période                 | ✅               | —               |
| Modifier une réservation              | ✅               | —               |
| Annuler + libérer chambre             | ✅               | ✅               |
| Check-out / clôture de séjour        | ✅               | ✅               |

### 👥 Gestion des clients

| Fonctionnalité                | Backend C | Frontend Web       |
|------------------------------|-----------|--------------------|
| Registre automatique         | ✅        | ✅                 |
| Historique des séjours       | ✅        | ✅                 |
| Clients les plus fidèles     | ✅        | ✅ Tri sélection   |
| Recherche partielle          | ✅        | ✅                 |
| Total dépenses par client    | ✅        | ✅                 |

### 📊 Rapports & Analytics

| Fonctionnalité                    | Backend C | Frontend Web      |
|----------------------------------|-----------|-------------------|
| Tableau de bord temps réel       | ✅        | ✅ KPIs + charts  |
| Taux d'occupation                | ✅        | ✅ Donut chart    |
| Répartition par type             | ✅        | ✅ Donut chart    |
| Revenus par type                 | ✅        | ✅ Bar chart      |
| Revenus cumulés par mois         | —         | ✅ Line chart     |
| Top chambres les plus rentables  | ✅        | ✅               |
| Tableau performances par type    | —         | ✅               |
| Export CSV                       | ✅        | ✅               |
| Journal d'actions horodaté       | ✅ .log   | ✅ Interface      |

---

## 🔧 Détails techniques

### Backend C

- **Standard :** C99 (`-std=c99`)
- **Compilateur :** GCC ≥ 9, Clang ≥ 11
- **Plateformes :** Linux, macOS, Windows (MinGW/MSYS2)
- **Dépendances :** Aucune (bibliothèque standard uniquement)
- **Persistance :** Fichiers CSV textuels (`data/`)
- **Interface :** Console ANSI couleur (Unicode, tableaux, couleurs)
- **Zéro warning** avec `-Wall -Wextra -Wpedantic`

### Frontend Web

- **Technologies :** HTML5, CSS3, JavaScript ES6+ (vanilla)
- **Bibliothèque :** Chart.js 4.4.1 (graphiques)
- **Polices :** Cormorant Garamond + DM Sans (Google Fonts)
- **Stockage :** localStorage (persistant entre sessions)
- **Compatibilité :** Chrome 90+, Firefox 88+, Edge 90+, Safari 14+
- **Aucun framework** — code pur, sans dépendances serveur
- **Responsive :** Adapté mobile et tablette

---

## 📐 Algorithmes implémentés

### 4 algorithmes de tri

```c
/* 1. Tri par insertion — O(n²) — stable */
// Prix chambres, nom client, montant réservation
void tri_insertion_prix(Chambre t[], int n);
void tri_insertion_nom(Reservation t[], int n);

/* 2. Tri par fusion — O(n log n) — stable */
// Type chambre (alphabétique), date d'arrivée
void tri_fusion_type(Chambre t[], int g, int d);
void tri_fusion_date(Reservation t[], int g, int d);

/* 3. Tri par sélection — O(n²) */
// Capacité des chambres
void tri_selection_capacite(Chambre t[], int n);

/* 4. Tri rapide (QuickSort) — O(n log n) moy. */
// ID des réservations
void tri_rapide_id(Reservation t[], int g, int d);
```

### Recherche binaire

```c
/* O(log n) — tableau trié par ID */
int recherche_binaire_id(Chambre chambres[], int nb, int id);
```

---

## 📋 Format des fichiers CSV

### chambres.dat
```
id;type;prix;disponible;capacite;description;etage;equipements
1;Simple;25000.00;1;1;Chambre simple standard;1;Climatisation,TV
```

### reservations.dat
```
id;nom;prenom;identite;tel;email;nationalite;
j_arr;m_arr;a_arr;j_dep;m_dep;a_dep;
id_chambre;nb_pers;montant;acompte;statut;
j_creat;m_creat;a_creat;nb_nuits;observations
```

---

## 👨‍💻 Auteur

**Hôtel Prestige Management Suite v2.0**
Projet académique — Système de gestion hôtelière complet
Architecture double : Application C console + Interface Web professionnelle

---

*"L'excellence dans chaque détail"* ✦
