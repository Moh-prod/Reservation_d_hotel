#!/usr/bin/env python3
"""
============================================================
  HÔTEL PRESTIGE — sync_data.py
  Pont de synchronisation entre le backend C et le frontend Web

  Usage :
    python3 sync_data.py c_to_web   → Convertit les .dat C → JSON Web
    python3 sync_data.py web_to_c   → Convertit le JSON Web → .dat C
    python3 sync_data.py status     → Affiche l'état des deux côtés

  Nécessite Python 3.7+, aucune dépendance externe.
============================================================
"""

import json
import sys
import os
from datetime import datetime

# ── Chemins ──────────────────────────────────────────────
BASE_DIR    = os.path.dirname(os.path.abspath(__file__))
DAT_DIR     = os.path.join(BASE_DIR, 'backend', 'data')
WEB_DIR     = os.path.join(BASE_DIR, 'frontend')
EXPORT_FILE = os.path.join(WEB_DIR, 'data_sync.json')

CHAMBRES_DAT    = os.path.join(DAT_DIR, 'chambres.dat')
RESERVATIONS_DAT= os.path.join(DAT_DIR, 'reservations.dat')

GOLD  = '\033[38;5;220m'
GREEN = '\033[32m'
RED   = '\033[31m'
DIM   = '\033[2m'
RESET = '\033[0m'
BOLD  = '\033[1m'

# ══════════════════════════════════════════════════════════
#   LECTURE C → PYTHON
# ══════════════════════════════════════════════════════════

def lire_chambres_c():
    """Lit data/chambres.dat et retourne une liste de dicts."""
    chambres = []
    if not os.path.exists(CHAMBRES_DAT):
        print(f"{RED}  ✗ Fichier introuvable : {CHAMBRES_DAT}{RESET}")
        return chambres
    with open(CHAMBRES_DAT, encoding='utf-8') as f:
        for ligne in f:
            ligne = ligne.strip()
            if not ligne:
                continue
            parts = ligne.split(';')
            if len(parts) < 4:
                continue
            try:
                chambre = {
                    'id':     int(parts[0]),
                    'type':   parts[1],
                    'prix':   float(parts[2]),
                    'statut': int(parts[3]),
                    'capacite': int(parts[4]) if len(parts) > 4 else 1,
                    'desc':   parts[5] if len(parts) > 5 else '',
                    'etage':  int(parts[6]) if len(parts) > 6 else 1,
                    'equip':  parts[7] if len(parts) > 7 else '',
                }
                chambres.append(chambre)
            except (ValueError, IndexError):
                continue
    return chambres


def lire_reservations_c():
    """Lit data/reservations.dat et retourne une liste de dicts."""
    reservations = []
    if not os.path.exists(RESERVATIONS_DAT):
        print(f"{RED}  ✗ Fichier introuvable : {RESERVATIONS_DAT}{RESET}")
        return reservations

    statuts = {'1':'confirmee','2':'annulee','3':'terminee','4':'en_cours'}

    with open(RESERVATIONS_DAT, encoding='utf-8') as f:
        for ligne in f:
            ligne = ligne.strip()
            if not ligne:
                continue
            p = ligne.split(';')
            try:
                j_arr, m_arr, a_arr = int(p[7]),  int(p[8]),  int(p[9])
                j_dep, m_dep, a_dep = int(p[10]), int(p[11]), int(p[12])
                arrivee = f"{a_arr:04d}-{m_arr:02d}-{j_arr:02d}"
                depart  = f"{a_dep:04d}-{m_dep:02d}-{j_dep:02d}"

                j_c, m_c, a_c = int(p[18]), int(p[19]), int(p[20])
                created = f"{a_c:04d}-{m_c:02d}-{j_c:02d}"

                res = {
                    'id':         int(p[0]),
                    'nom':        p[1],
                    'prenom':     p[2],
                    'identite':   p[3],
                    'tel':        p[4],
                    'email':      p[5],
                    'nationalite':p[6],
                    'arrivee':    arrivee,
                    'depart':     depart,
                    'chambre':    int(p[13]),
                    'personnes':  int(p[14]),
                    'montant':    float(p[15]),
                    'acompte':    float(p[16]),
                    'statut':     statuts.get(p[17], 'confirmee'),
                    'created':    created,
                    'nb_nuits':   int(p[21]) if len(p) > 21 else 0,
                    'obs':        p[22].strip() if len(p) > 22 else '',
                }
                reservations.append(res)
            except (ValueError, IndexError) as e:
                print(f"{DIM}  ⚠ Ligne ignorée : {ligne[:50]}… ({e}){RESET}")
                continue
    return reservations


# ══════════════════════════════════════════════════════════
#   ÉCRITURE PYTHON → C
# ══════════════════════════════════════════════════════════

def ecrire_chambres_c(chambres):
    os.makedirs(DAT_DIR, exist_ok=True)
    with open(CHAMBRES_DAT, 'w', encoding='utf-8') as f:
        for c in chambres:
            f.write(f"{c['id']};{c['type']};{c['prix']:.2f};{c['statut']};"
                    f"{c.get('capacite',1)};{c.get('desc','')};{c.get('etage',1)};"
                    f"{c.get('equip','')}\n")


def ecrire_reservations_c(reservations):
    statuts_inv = {'confirmee':'1','annulee':'2','terminee':'3','en_cours':'4'}
    os.makedirs(DAT_DIR, exist_ok=True)
    with open(RESERVATIONS_DAT, 'w', encoding='utf-8') as f:
        for r in reservations:
            arr = r['arrivee'].split('-')   # YYYY-MM-DD
            dep = r['depart'].split('-')
            cre = r.get('created', datetime.today().strftime('%Y-%m-%d')).split('-')
            stat = statuts_inv.get(r.get('statut','confirmee'), '1')
            nb_nuits = r.get('nb_nuits', 0)
            f.write(
                f"{r['id']};{r['nom']};{r.get('prenom','')};{r['identite']};"
                f"{r['tel']};{r['email']};{r.get('nationalite','')};"
                f"{int(arr[2])};{int(arr[1])};{int(arr[0])};"
                f"{int(dep[2])};{int(dep[1])};{int(dep[0])};"
                f"{r['chambre']};{r['personnes']};{r['montant']:.2f};"
                f"{r.get('acompte',0):.2f};{stat};"
                f"{int(cre[2])};{int(cre[1])};{int(cre[0])};"
                f"{nb_nuits};{r.get('obs','')}\n"
            )


# ══════════════════════════════════════════════════════════
#   CONVERSION C → WEB (génère data_sync.json)
# ══════════════════════════════════════════════════════════

def c_to_web():
    print(f"\n{GOLD}{BOLD}  ✦ C → Web : Synchronisation des données{RESET}\n")

    chambres     = lire_chambres_c()
    reservations = lire_reservations_c()

    if not chambres:
        print(f"{RED}  ✗ Aucune chambre trouvée dans {CHAMBRES_DAT}{RESET}")
        return False

    sync = {
        'generated': datetime.now().isoformat(),
        'source': 'backend_C',
        'chambres': chambres,
        'reservations': reservations,
    }

    with open(EXPORT_FILE, 'w', encoding='utf-8') as f:
        json.dump(sync, f, ensure_ascii=False, indent=2)

    print(f"{GREEN}  ✅  {len(chambres)} chambres exportées{RESET}")
    print(f"{GREEN}  ✅  {len(reservations)} réservations exportées{RESET}")
    print(f"{GREEN}  ✅  Fichier généré : {EXPORT_FILE}{RESET}")

    # Générer aussi un snippet JS pour coller dans la console du navigateur
    snippet_path = os.path.join(WEB_DIR, 'load_data.js')
    with open(snippet_path, 'w', encoding='utf-8') as f:
        f.write("// ============================================================\n")
        f.write("// Hôtel Prestige — Chargeur de données depuis backend C\n")
        f.write("// Ouvrir la console du navigateur (F12) et coller ce script\n")
        f.write("// ============================================================\n\n")
        f.write(f"localStorage.setItem('hp_chambres', JSON.stringify({json.dumps(chambres, ensure_ascii=False)}));\n")
        f.write(f"localStorage.setItem('hp_reservations', JSON.stringify({json.dumps(reservations, ensure_ascii=False)}));\n")
        f.write("localStorage.setItem('hp_init', '1');\n")
        f.write("console.log('✅ Données C chargées dans le frontend Web. Rechargez la page.');\n")
        f.write("location.reload();\n")

    print(f"{GREEN}  ✅  Script JS généré : {snippet_path}{RESET}")
    print(f"\n{DIM}  Pour charger ces données dans le frontend :\n"
          f"  1. Ouvrir frontend/index.html dans le navigateur\n"
          f"  2. Appuyer sur F12 (console développeur)\n"
          f"  3. Copier-coller le contenu de frontend/load_data.js{RESET}\n")
    return True


# ══════════════════════════════════════════════════════════
#   CONVERSION WEB → C (lit data_sync.json)
# ══════════════════════════════════════════════════════════

def web_to_c():
    print(f"\n{GOLD}{BOLD}  ✦ Web → C : Import des données frontend{RESET}\n")

    if not os.path.exists(EXPORT_FILE):
        print(f"{RED}  ✗ Fichier introuvable : {EXPORT_FILE}")
        print(f"  Exportez d'abord depuis le frontend Web :{RESET}")
        print(f"  Dans la console du navigateur :")
        print(f"  copy(JSON.stringify({{chambres:JSON.parse(localStorage.hp_chambres),")
        print(f"    reservations:JSON.parse(localStorage.hp_reservations)}}));")
        print(f"  Puis coller dans {EXPORT_FILE}")
        return False

    with open(EXPORT_FILE, encoding='utf-8') as f:
        data = json.load(f)

    chambres     = data.get('chambres', [])
    reservations = data.get('reservations', [])

    # Backup avant écrasement
    import shutil
    if os.path.exists(CHAMBRES_DAT):
        shutil.copy(CHAMBRES_DAT, CHAMBRES_DAT + '.bak')
    if os.path.exists(RESERVATIONS_DAT):
        shutil.copy(RESERVATIONS_DAT, RESERVATIONS_DAT + '.bak')

    ecrire_chambres_c(chambres)
    ecrire_reservations_c(reservations)

    print(f"{GREEN}  ✅  {len(chambres)} chambres importées → {CHAMBRES_DAT}{RESET}")
    print(f"{GREEN}  ✅  {len(reservations)} réservations importées → {RESERVATIONS_DAT}{RESET}")
    print(f"{DIM}  Anciens fichiers sauvegardés en .bak{RESET}\n")
    return True


# ══════════════════════════════════════════════════════════
#   STATUS
# ══════════════════════════════════════════════════════════

def status():
    print(f"\n{GOLD}{BOLD}  ✦ État du système — Hôtel Prestige{RESET}\n")

    # Backend C
    print(f"{BOLD}  Backend C :{RESET}")
    for path, label in [(CHAMBRES_DAT,'chambres.dat'), (RESERVATIONS_DAT,'reservations.dat')]:
        if os.path.exists(path):
            size = os.path.getsize(path)
            mtime = datetime.fromtimestamp(os.path.getmtime(path)).strftime('%d/%m/%Y %H:%M')
            with open(path) as f:
                nb = sum(1 for l in f if l.strip())
            print(f"{GREEN}    ✅ {label:<25}{RESET} {nb} entrées · {size} octets · modifié {mtime}")
        else:
            print(f"{RED}    ✗  {label:<25} introuvable{RESET}")

    # Frontend Web
    print(f"\n{BOLD}  Frontend Web :{RESET}")
    for path, label in [
        (os.path.join(WEB_DIR,'index.html'), 'index.html'),
        (os.path.join(WEB_DIR,'style.css'),  'style.css'),
        (os.path.join(WEB_DIR,'app.js'),     'app.js'),
    ]:
        if os.path.exists(path):
            size = os.path.getsize(path)
            print(f"{GREEN}    ✅ {label:<25}{RESET} {size:,} octets")
        else:
            print(f"{RED}    ✗  {label}{RESET}")

    if os.path.exists(EXPORT_FILE):
        mtime = datetime.fromtimestamp(os.path.getmtime(EXPORT_FILE)).strftime('%d/%m/%Y %H:%M')
        print(f"\n{GOLD}    Dernier sync : {mtime} ({EXPORT_FILE}){RESET}")
    print()


# ══════════════════════════════════════════════════════════
#   MAIN
# ══════════════════════════════════════════════════════════

def aide():
    print(f"""
{GOLD}{BOLD}  Hôtel Prestige — Outil de synchronisation{RESET}

  Usage :
    python3 sync_data.py {GOLD}c_to_web{RESET}   Convertit les fichiers C → JSON pour le frontend
    python3 sync_data.py {GOLD}web_to_c{RESET}   Importe data_sync.json dans les fichiers C
    python3 sync_data.py {GOLD}status{RESET}     Affiche l'état des fichiers des deux côtés
    python3 sync_data.py {GOLD}help{RESET}       Affiche cette aide
""")

if __name__ == '__main__':
    cmd = sys.argv[1] if len(sys.argv) > 1 else 'help'
    cmds = {'c_to_web': c_to_web, 'web_to_c': web_to_c, 'status': status, 'help': aide}
    action = cmds.get(cmd)
    if action:
        action()
    else:
        print(f"{RED}  Commande inconnue : {cmd}{RESET}")
        aide()
