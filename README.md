# Hôtel Prestige 🏨

Projet de gestion hôtelière hybride combinant un backend performant en **C** pour la gestion des données locales et un frontend moderne en **Web (HTML/CSS/JS)** pour l'interface utilisateur graphique.

Un script de synchronisation en **Python** fait le pont entre les deux environnements.

---

## 📁 Structure du Projet

```text
├── backend/                  # Application console en C
│   ├── src/                  # Code source (.c, .h)
│   ├── data/                 # Fichiers de données (.dat)
│   └── Makefile              # Compilation automatisée
│
├── frontend/                 # Interface Web utilisateur
│   ├── index.html            # Structure principale
│   ├── style.css             # Design & Styling
│   ├── app.js                # Logique frontend (Local Storage)
│   └── load_data.js          # Script d'import rapide pour la console
│
├── docs/                     # Documentation du projet
│   ├── ARCHITECTURE.md       # Détails de l'architecture
│   └── README.md             # Guide d'utilisation d'origine
│
├── sync_data.py              # Script Python de synchronisation C <-> Web
└── .gitignore                # Exclusion des fichiers compilés et temporaires
```

---

## 🚀 Démarrage Rapide

### 1. Le Backend en C
Pour compiler et lancer le programme en C :
```bash
cd backend
make run
```
*Commandes disponibles dans le Makefile :*
- `make` : Compile le projet.
- `make run` : Compile et lance l'application.
- `make clean` : Supprime les fichiers d'objets et l'exécutable.

### 2. Le Frontend Web
Ouvrez simplement le fichier `frontend/index.html` dans votre navigateur web préféré.

---

## 🔄 Synchronisation des données (C ↔ Web)

Pour synchroniser les chambres et réservations entre le backend C et le frontend Web, utilisez le script `sync_data.py` situé à la racine :

* **C → Web (Exporter vers le site)** :
  ```bash
  python sync_data.py c_to_web
  ```
  Cela lit les fichiers `.dat` du C et génère le fichier `frontend/data_sync.json` ainsi qu'un script d'import `frontend/load_data.js`.

* **Web → C (Importer depuis le site)** :
  ```bash
  python sync_data.py web_to_c
  ```
  Cela importe les données exportées du frontend depuis `frontend/data_sync.json` pour mettre à jour les fichiers `.dat` du C.

* **Voir le statut des fichiers** :
  ```bash
  python sync_data.py status
  ```
