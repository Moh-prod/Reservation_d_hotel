/* ============================================================
   HÔTEL PRESTIGE — app.js
   Toute la logique applicative : données, algorithmes, UI
   ============================================================ */

'use strict';

/* ══════════════════════════════════════════════════════════
   1. DONNÉES INITIALES
══════════════════════════════════════════════════════════ */

const CAPACITES = { Simple:1, Double:2, Triple:3, Familial:4, Suite:2, Luxe:2 };
const TYPE_COLORS = {
  Simple:'#7EB8F7', Double:'#C9A84C', Triple:'#52B788',
  Familial:'#E07B7B', Suite:'#B77EEC', Luxe:'#F4A935'
};

function initData() {
  if (!localStorage.getItem('hp_init')) {
    localStorage.setItem('hp_chambres', JSON.stringify([
      {id:1,  type:'Simple',   prix:25000, statut:0, etage:1, desc:'Chambre simple standard',       equip:'Climatisation, TV'},
      {id:2,  type:'Double',   prix:35000, statut:0, etage:1, desc:'Chambre double confortable',    equip:'Climatisation, TV, Minibar'},
      {id:3,  type:'Suite',    prix:60000, statut:0, etage:2, desc:'Suite de luxe avec vue',        equip:'Clim, TV, Jacuzzi, Minibar'},
      {id:4,  type:'Simple',   prix:25000, statut:1, etage:1, desc:'Chambre simple standard',       equip:'Climatisation, TV'},
      {id:5,  type:'Suite',    prix:60000, statut:1, etage:2, desc:'Suite premium',                 equip:'Clim, TV, Jacuzzi, Minibar'},
      {id:6,  type:'Simple',   prix:25000, statut:1, etage:1, desc:'Chambre simple',                equip:'Climatisation, TV'},
      {id:7,  type:'Double',   prix:35000, statut:0, etage:1, desc:'Chambre double vue jardin',     equip:'Clim, TV, Minibar'},
      {id:8,  type:'Suite',    prix:60000, statut:0, etage:2, desc:'Grande suite',                  equip:'Clim, TV, Jacuzzi'},
      {id:9,  type:'Simple',   prix:25000, statut:1, etage:1, desc:'Chambre simple',                equip:'Climatisation, TV'},
      {id:10, type:'Double',   prix:35000, statut:1, etage:1, desc:'Chambre double',                equip:'Clim, TV, Minibar'},
      {id:11, type:'Suite',    prix:60000, statut:0, etage:3, desc:'Suite panoramique',             equip:'Clim, TV, Jacuzzi, Terrasse'},
      {id:12, type:'Triple',   prix:70000, statut:1, etage:2, desc:'Chambre triple familiale',      equip:'Clim, TV, Minibar'},
      {id:13, type:'Familial', prix:100000,statut:0, etage:2, desc:'Suite familiale',               equip:'Clim, TV, Cuisine, Salon'},
      {id:14, type:'Triple',   prix:70000, statut:0, etage:2, desc:'Chambre triple',                equip:'Clim, TV'},
      {id:15, type:'Familial', prix:150000,statut:0, etage:3, desc:'Grande suite familiale',        equip:'Clim, TV, Cuisine, Salon, Jacuzzi'},
      {id:16, type:'Suite',    prix:60000, statut:1, etage:3, desc:'Suite executive',               equip:'Clim, TV, Minibar, Bureau'},
      {id:17, type:'Luxe',     prix:300000,statut:0, etage:4, desc:'Penthouse',                     equip:'Clim, TV, Jacuzzi, Terrasse, Butler'},
      {id:18, type:'Double',   prix:35000, statut:1, etage:1, desc:'Chambre double standard',       equip:'Clim, TV'},
      {id:19, type:'Luxe',     prix:300000,statut:0, etage:4, desc:'Suite royale',                  equip:'Clim, TV, Jacuzzi, Terrasse, Butler'},
      {id:20, type:'Simple',   prix:25000, statut:1, etage:1, desc:'Chambre simple',                equip:'Clim, TV'},
      {id:21, type:'Familial', prix:150000,statut:0, etage:3, desc:'Suite familiale deluxe',        equip:'Clim, TV, Cuisine, Salon'}
    ]));
    localStorage.setItem('hp_reservations', JSON.stringify([
      {id:1002, nom:'Modibo Koné',   prenom:'Modibo',  identite:'123456789', nationalite:'Malienne',
       tel:'05006058', email:'modibokone@gmail.com',
       arrivee:'2025-09-15', depart:'2025-09-20', chambre:15, personnes:3,
       montant:750000, acompte:200000, statut:'confirmee', obs:'VIP client', created:'2025-08-01'},
      {id:1001, nom:'Amadou Koné',   prenom:'Amadou',  identite:'231456987', nationalite:'Malienne',
       tel:'45698712', email:'amadoukone@gmail.com',
       arrivee:'2025-09-07', depart:'2025-09-27', chambre:2,  personnes:2,
       montant:700000, acompte:0, statut:'terminee', obs:'', created:'2025-08-05'},
      {id:1003, nom:'Fatoumata Diallo', prenom:'Fatoumata', identite:'987654321', nationalite:'Guinéenne',
       tel:'+224621234567', email:'fatoumata@email.com',
       arrivee:'2025-10-01', depart:'2025-10-05', chambre:10, personnes:2,
       montant:140000, acompte:70000, statut:'confirmee', obs:'', created:'2025-09-10'},
      {id:1004, nom:'Ibrahim Traoré', prenom:'Ibrahim', identite:'456123789', nationalite:'Burkinabè',
       tel:'+22670123456', email:'ibrahim.traore@mail.com',
       arrivee:'2025-10-10', depart:'2025-10-14', chambre:16, personnes:1,
       montant:240000, acompte:120000, statut:'confirmee', obs:'Arrivée tardive', created:'2025-09-15'},
      {id:1005, nom:'Aissatou Bah',  prenom:'Aissatou',identite:'321654987', nationalite:'Sénégalaise',
       tel:'+221771234567', email:'aissatou.bah@gmail.com',
       arrivee:'2025-11-01', depart:'2025-11-08', chambre:5,  personnes:2,
       montant:420000, acompte:0, statut:'confirmee', obs:'Lune de miel', created:'2025-10-01'}
    ]));
    localStorage.setItem('hp_log', JSON.stringify([]));
    localStorage.setItem('hp_init', '1');
  }
}

/* ── Accesseurs données ─────────────────────────────────── */
const getChambres     = () => JSON.parse(localStorage.getItem('hp_chambres')    || '[]');
const getReservations = () => JSON.parse(localStorage.getItem('hp_reservations')|| '[]');
const getLog          = () => JSON.parse(localStorage.getItem('hp_log')         || '[]');
const saveChambres     = d => localStorage.setItem('hp_chambres',    JSON.stringify(d));
const saveReservations = d => localStorage.setItem('hp_reservations', JSON.stringify(d));
const saveLog          = d => localStorage.setItem('hp_log',          JSON.stringify(d));

let nextId = () => {
  const ids = getReservations().map(r => r.id);
  return ids.length ? Math.max(...ids) + 1 : 1001;
};

/* ── Journal ─────────────────────────────────────────────── */
function logAction(action, detail) {
  const logs = getLog();
  logs.unshift({ ts: new Date().toISOString(), action, detail });
  if (logs.length > 200) logs.splice(200);
  saveLog(logs);
}

/* ══════════════════════════════════════════════════════════
   2. ALGORITHMES DE TRI
══════════════════════════════════════════════════════════ */

/* --- Tri par insertion (générique, comparateur) --- */
function triInsertion(arr, cmp) {
  const a = [...arr];
  for (let i = 1; i < a.length; i++) {
    const cle = a[i]; let j = i - 1;
    while (j >= 0 && cmp(a[j], cle) > 0) { a[j+1] = a[j]; j--; }
    a[j+1] = cle;
  }
  return a;
}

/* --- Tri par fusion (générique) --- */
function triFusion(arr, cmp) {
  if (arr.length <= 1) return [...arr];
  const m = Math.floor(arr.length / 2);
  const L = triFusion(arr.slice(0, m), cmp);
  const R = triFusion(arr.slice(m),    cmp);
  const res = []; let i = 0, j = 0;
  while (i < L.length && j < R.length)
    res.push(cmp(L[i], R[j]) <= 0 ? L[i++] : R[j++]);
  return res.concat(L.slice(i)).concat(R.slice(j));
}

/* --- Tri par sélection (générique) --- */
function triSelection(arr, cmp) {
  const a = [...arr];
  for (let i = 0; i < a.length - 1; i++) {
    let min = i;
    for (let j = i+1; j < a.length; j++) if (cmp(a[j], a[min]) < 0) min = j;
    if (min !== i) [a[i], a[min]] = [a[min], a[i]];
  }
  return a;
}

/* --- Tri rapide (QuickSort, générique) --- */
function triRapide(arr, cmp) {
  if (arr.length <= 1) return [...arr];
  const pivot = arr[Math.floor(arr.length / 2)];
  const L = arr.filter(x => cmp(x, pivot) <  0);
  const M = arr.filter(x => cmp(x, pivot) === 0);
  const R = arr.filter(x => cmp(x, pivot) >  0);
  return [...triRapide(L, cmp), ...M, ...triRapide(R, cmp)];
}

/* --- Recherche binaire par ID chambre --- */
function rechercheBinaireId(arr, id) {
  const sorted = triInsertion(arr, (a,b) => a.id - b.id);
  let g = 0, d = sorted.length - 1;
  while (g <= d) {
    const m = (g + d) >> 1;
    if (sorted[m].id === id) return sorted[m];
    sorted[m].id < id ? g = m+1 : d = m-1;
  }
  return null;
}

/* ══════════════════════════════════════════════════════════
   3. UTILITAIRES
══════════════════════════════════════════════════════════ */

function fmt(n) {
  if (n >= 1e6) return (n/1e6).toFixed(2) + ' M FCFA';
  return n.toLocaleString('fr-FR') + ' FCFA';
}
function fmtShort(n) {
  if (n >= 1e6) return (n/1e6).toFixed(1)+'M';
  if (n >= 1e3) return (n/1e3).toFixed(0)+'k';
  return n;
}
function fmtDate(iso) {
  if (!iso) return '—';
  const [y,m,d] = iso.split('-');
  return `${d}/${m}/${y}`;
}
function isoToDisplay(iso) { return fmtDate(iso); }
function nbNuits(a, d) {
  const da = new Date(a), dd = new Date(d);
  return Math.max(0, Math.round((dd-da)/(86400000)));
}
function statutBadge(s) {
  const map = {
    confirmee: ['badge-green','Confirmée'],
    en_cours:  ['badge-blue', 'En cours'],
    terminee:  ['badge-dim',  'Terminée'],
    annulee:   ['badge-red',  'Annulée']
  };
  const [cls, lbl] = map[s] || ['badge-dim', s];
  return `<span class="badge ${cls}">${lbl}</span>`;
}
function statutChamBadge(s) {
  if (s === 1) return `<span class="badge badge-green">Disponible</span>`;
  if (s === 2) return `<span class="badge badge-yellow">Maintenance</span>`;
  return `<span class="badge badge-red">Occupée</span>`;
}
function chambreLibrePeriode(idCh, arrivee, depart, exclureId=-1) {
  return getReservations().every(r => {
    if (r.chambre !== idCh) return true;
    if (r.id === exclureId) return true;
    if (r.statut === 'annulee' || r.statut === 'terminee') return true;
    return !(new Date(arrivee) < new Date(r.depart) && new Date(r.arrivee) < new Date(depart));
  });
}

/* ══════════════════════════════════════════════════════════
   4. NAVIGATION
══════════════════════════════════════════════════════════ */

const headings = {
  dashboard: 'Tableau de bord', chambres: 'Chambres',
  reservations: 'Réservations', clients: 'Clients',
  rapports: 'Rapports & Analytics', journal: 'Journal des actions'
};

function navigate(page, el) {
  document.querySelectorAll('.page').forEach(p => p.classList.remove('active'));
  document.querySelectorAll('.nav-link').forEach(n => n.classList.remove('active'));
  document.getElementById(`page-${page}`).classList.add('active');
  if (el) el.classList.add('active');
  else document.querySelector(`[data-page="${page}"]`)?.classList.add('active');
  document.getElementById('page-heading').textContent = headings[page] || page;
  const renders = {
    dashboard:    renderDashboard,
    chambres:     renderChambres,
    reservations: renderReservations,
    clients:      renderClients,
    rapports:     renderRapports,
    journal:      renderJournal
  };
  renders[page]?.();
}

function toggleSidebar() {
  const sb = document.getElementById('sidebar');
  if (window.innerWidth <= 640) sb.classList.toggle('mobile-open');
  else sb.classList.toggle('collapsed');
}

/* ══════════════════════════════════════════════════════════
   5. DASHBOARD
══════════════════════════════════════════════════════════ */

let chartOcc=null, chartTypes=null, chartRev=null;

function renderDashboard() {
  const chs = getChambres();
  const res = getReservations();
  const dispo = chs.filter(c=>c.statut===1).length;
  const occup = chs.filter(c=>c.statut===0).length;
  const revTotal = res.filter(r=>r.statut!=='annulee').reduce((s,r)=>s+r.montant,0);
  const actives = res.filter(r=>r.statut==='confirmee'||r.statut==='en_cours').length;

  document.getElementById('nav-badge-res').textContent = actives || '';

  const kpis = [
    { label:'Chambres disponibles', value:dispo,  sub:`sur ${chs.length} total`, color:'var(--success-t)',
      icon:`<svg viewBox="0 0 24 24"><path d="M3 9l9-7 9 7v11a2 2 0 01-2 2H5a2 2 0 01-2-2z"/><polyline points="9 22 9 12 15 12 15 22"/></svg>` },
    { label:'Taux d\'occupation',    value:Math.round(occup/chs.length*100)+'%', sub:`${occup} chambres occupées`, color:'var(--gold)',
      icon:`<svg viewBox="0 0 24 24"><path d="M17 21v-2a4 4 0 00-4-4H5a4 4 0 00-4 4v2"/><circle cx="9" cy="7" r="4"/></svg>` },
    { label:'Réservations actives',  value:actives, sub:`${res.length} au total`, color:'var(--info-t)',
      icon:`<svg viewBox="0 0 24 24"><rect x="3" y="4" width="18" height="18" rx="2"/><line x1="3" y1="10" x2="21" y2="10"/></svg>` },
    { label:'Revenu total',          value:fmtShort(revTotal), sub:'FCFA', color:'var(--warning-t)',
      icon:`<svg viewBox="0 0 24 24"><line x1="12" y1="1" x2="12" y2="23"/><path d="M17 5H9.5a3.5 3.5 0 000 7h5a3.5 3.5 0 010 7H6"/></svg>` }
  ];

  document.getElementById('kpi-grid').innerHTML = kpis.map(k => `
    <div class="kpi-card" style="--kpi-color:${k.color}">
      <div class="kpi-icon">${k.icon}</div>
      <div class="kpi-label">${k.label}</div>
      <div class="kpi-value">${k.value}</div>
      <div class="kpi-sub">${k.sub}</div>
    </div>`).join('');

  renderCharts(chs, res);

  // Recent reservations table
  const recentRes = [...res].sort((a,b) => b.id - a.id).slice(0,6);
  const thead = `<thead><tr>
    <th>N° RES</th><th>Client</th><th>Chambre</th>
    <th>Arrivée</th><th>Départ</th><th>Nuits</th><th>Montant</th><th>Statut</th>
  </tr></thead>`;
  const tbody = recentRes.map(r => {
    const ch = rechercheBinaireId(chs, r.chambre);
    const n = nbNuits(r.arrivee, r.depart);
    return `<tr onclick="showResDetail(${r.id})">
      <td><span class="badge badge-gold">RES-${r.id}</span></td>
      <td class="bold">${r.nom}</td>
      <td><span class="text-gold">${r.chambre}</span> <span class="text-dim">${ch?.type||'?'}</span></td>
      <td>${fmtDate(r.arrivee)}</td><td>${fmtDate(r.depart)}</td>
      <td><span class="badge badge-blue">${n}n</span></td>
      <td class="bold">${fmt(r.montant)}</td>
      <td>${statutBadge(r.statut)}</td>
    </tr>`;
  }).join('') || `<tr class="no-hover"><td colspan="8"><div class="empty-state"><p>Aucune réservation</p></div></td></tr>`;
  document.getElementById('table-dash-res').innerHTML = thead + `<tbody>${tbody}</tbody>`;
}

function renderCharts(chs, res) {
  const chartDefaults = {
    color: '#A89880',
    plugins: { legend: { display: false } },
    elements: { arc: { borderWidth: 0 } }
  };

  // Chart 1 : occupation donut
  const occCtx = document.getElementById('chart-occ');
  if (chartOcc) chartOcc.destroy();
  chartOcc = new Chart(occCtx, {
    type: 'doughnut',
    data: {
      labels: ['Occupées','Disponibles','Maintenance'],
      datasets:[{ data:[
        chs.filter(c=>c.statut===0).length,
        chs.filter(c=>c.statut===1).length,
        chs.filter(c=>c.statut===2).length
      ], backgroundColor:['#E07B7B','#52B788','#D4A017'] }]
    },
    options: { responsive:true, maintainAspectRatio:false,
      plugins:{ legend:{ display:true, position:'bottom', labels:{ color:'#A89880', boxWidth:10, font:{size:11} } } } }
  });

  // Chart 2 : types donut
  const typeCount = {};
  chs.forEach(c => typeCount[c.type] = (typeCount[c.type]||0)+1);
  const tLabels = Object.keys(typeCount);
  const tColors = tLabels.map(l => TYPE_COLORS[l] || '#888');
  const typCtx = document.getElementById('chart-types');
  if (chartTypes) chartTypes.destroy();
  chartTypes = new Chart(typCtx, {
    type: 'doughnut',
    data: { labels:tLabels, datasets:[{ data:tLabels.map(l=>typeCount[l]), backgroundColor:tColors }] },
    options: { responsive:true, maintainAspectRatio:false,
      plugins:{ legend:{ display:true, position:'bottom', labels:{ color:'#A89880', boxWidth:10, font:{size:11} } } } }
  });

  // Chart 3 : revenu par type bar
  const revByType = {};
  res.filter(r=>r.statut!=='annulee').forEach(r => {
    const ch = chs.find(c=>c.id===r.chambre);
    if (ch) revByType[ch.type] = (revByType[ch.type]||0) + r.montant;
  });
  const rLabels = Object.keys(revByType);
  const revCtx = document.getElementById('chart-rev');
  if (chartRev) chartRev.destroy();
  chartRev = new Chart(revCtx, {
    type: 'bar',
    data: {
      labels: rLabels.length ? rLabels : ['Aucune donnée'],
      datasets:[{ data: rLabels.map(l=>revByType[l]), backgroundColor: rLabels.map(l=>TYPE_COLORS[l]||'#C9A84C'), borderRadius:5, borderWidth:0 }]
    },
    options: { responsive:true, maintainAspectRatio:false,
      plugins:{ legend:{ display:false }, tooltip:{ callbacks:{ label: c=>`${(c.raw/1000).toFixed(0)}k FCFA` } } },
      scales:{
        x:{ ticks:{ color:'#6A5E50' }, grid:{ display:false } },
        y:{ ticks:{ color:'#6A5E50', callback:v=>fmtShort(v) }, grid:{ color:'rgba(201,168,76,.06)' } }
      }
    }
  });
}

/* ══════════════════════════════════════════════════════════
   6. CHAMBRES
══════════════════════════════════════════════════════════ */

let chambreFilter = 'all';
let chambreSort   = 'id';

function renderChambres() {
  let chs = getChambres();
  if (chambreFilter === 'dispo') chs = chs.filter(c=>c.statut===1);
  else if (chambreFilter === 'occup')  chs = chs.filter(c=>c.statut===0);
  else if (chambreFilter === 'maint')  chs = chs.filter(c=>c.statut===2);
  chs = sortChambreArray(chs, chambreSort);

  const grid = document.getElementById('room-grid');
  if (!chs.length) {
    grid.innerHTML = `<div class="empty-state" style="grid-column:1/-1">
      <svg viewBox="0 0 24 24"><rect x="2" y="3" width="20" height="14" rx="2"/><line x1="8" y1="21" x2="16" y2="21"/><line x1="12" y1="17" x2="12" y2="21"/></svg>
      <p>Aucune chambre dans ce filtre</p></div>`;
    return;
  }
  grid.innerHTML = chs.map(c => {
    const cap = CAPACITES[c.type]||1;
    const cls = c.statut===0?'occupied':c.statut===2?'maintenance':'';
    return `<div class="room-card ${cls}" onclick="showChambreDetail(${c.id})">
      <div class="room-status-badge">${statutChamBadge(c.statut)}</div>
      <div class="room-num">${c.id}</div>
      <div class="room-type">${c.type} · Ét.${c.etage}</div>
      <div class="room-price">${(c.prix).toLocaleString('fr-FR')} FCFA/nuit</div>
      <div class="room-cap">
        <svg viewBox="0 0 24 24" width="11" height="11"><path d="M17 21v-2a4 4 0 00-4-4H5a4 4 0 00-4 4v2"/><circle cx="9" cy="7" r="4"/></svg>
        ${cap} pers. max
      </div>
      <div class="room-actions">
        <button class="room-btn" onclick="event.stopPropagation();editChambre(${c.id})">Modifier</button>
        ${c.statut===1?`<button class="room-btn primary" onclick="event.stopPropagation();preFillChambre(${c.id})">Réserver</button>`:''}
      </div>
    </div>`;
  }).join('');
}

function sortChambreArray(arr, mode) {
  if (mode==='prix-asc')  return triInsertion(arr, (a,b)=>a.prix-b.prix);
  if (mode==='prix-desc') return triInsertion(arr, (a,b)=>b.prix-a.prix);
  if (mode==='type')      return triFusion(arr, (a,b)=>a.type.localeCompare(b.type));
  if (mode==='cap')       return triSelection(arr, (a,b)=>(CAPACITES[a.type]||1)-(CAPACITES[b.type]||1));
  return triInsertion(arr, (a,b)=>a.id-b.id);
}

function filterChambres(f, el) {
  document.querySelectorAll('#filter-chambres .pill').forEach(p=>p.classList.remove('active'));
  el.classList.add('active');
  chambreFilter = f;
  renderChambres();
}
function sortChambres(v) { chambreSort = v; renderChambres(); }

function showChambreDetail(id) {
  const ch = rechercheBinaireId(getChambres(), id);
  if (!ch) return;
  const res = getReservations().filter(r=>r.chambre===id && r.statut!=='annulee');
  document.getElementById('detail-ch-title').textContent = `Chambre ${id} — ${ch.type}`;
  document.getElementById('detail-ch-body').innerHTML = `
    <div class="detail-grid">
      <div class="detail-block">
        <div class="detail-block-title">Informations</div>
        <div class="detail-row"><span class="detail-key">Type</span><span class="detail-val">${ch.type}</span></div>
        <div class="detail-row"><span class="detail-key">Prix/nuit</span><span class="detail-val text-gold">${fmt(ch.prix)}</span></div>
        <div class="detail-row"><span class="detail-key">Capacité</span><span class="detail-val">${CAPACITES[ch.type]||1} personne(s)</span></div>
        <div class="detail-row"><span class="detail-key">Étage</span><span class="detail-val">${ch.etage}</span></div>
        <div class="detail-row"><span class="detail-key">Statut</span><span class="detail-val">${statutChamBadge(ch.statut)}</span></div>
      </div>
      <div class="detail-block">
        <div class="detail-block-title">Équipements</div>
        <div style="color:var(--text2);font-size:12.5px;line-height:1.7">${ch.equip||'—'}</div>
        <div class="detail-block-title" style="margin-top:12px">Description</div>
        <div style="color:var(--text2);font-size:12.5px;line-height:1.6">${ch.desc||'—'}</div>
      </div>
    </div>
    <div class="detail-block">
      <div class="detail-block-title">Réservations sur cette chambre (${res.length})</div>
      ${res.length ? res.map(r=>`
        <div style="display:flex;justify-content:space-between;align-items:center;padding:7px 0;border-bottom:.5px solid var(--border)">
          <span class="badge badge-gold" style="margin-right:8px">RES-${r.id}</span>
          <span style="flex:1;color:var(--text2);font-size:12px">${r.nom}</span>
          <span style="color:var(--text3);font-size:11px">${fmtDate(r.arrivee)} → ${fmtDate(r.depart)}</span>
          <span style="color:var(--gold);font-size:12px;margin-left:12px">${fmt(r.montant)}</span>
        </div>`).join('') : '<p style="color:var(--text3);font-size:12px;padding:8px 0">Aucune réservation</p>'}
    </div>`;
  document.getElementById('modal-detail-chambre').classList.add('open');
  document.getElementById('btn-ch-id-hidden') && (document.getElementById('btn-ch-id-hidden').value = id);
  document.getElementById('modal-detail-chambre').dataset.chId = id;
}

function reserverDepuisChambre() {
  const id = parseInt(document.getElementById('modal-detail-chambre').dataset.chId);
  closeModal('modal-detail-chambre');
  preFillChambre(id);
}

function preFillChambre(id) {
  openModal('modal-reservation');
  setTimeout(() => {
    selectRoomPick(id);
    updateResCalc();
  }, 100);
}

function editChambre(id) {
  const ch = rechercheBinaireId(getChambres(), id);
  if (!ch) return;
  document.getElementById('edit-ch-id').value   = id;
  document.getElementById('edit-ch-type').value  = ch.type;
  document.getElementById('edit-ch-prix').value  = ch.prix;
  document.getElementById('edit-ch-etage').value = ch.etage;
  document.getElementById('edit-ch-statut').value= ch.statut;
  document.getElementById('edit-ch-desc').value  = ch.desc;
  document.getElementById('edit-ch-equip').value = ch.equip;
  document.getElementById('edit-ch-title').textContent = `Modifier — Chambre ${id}`;
  openModal('modal-edit-chambre');
}

function sauvegarderChambre() {
  const id   = parseInt(document.getElementById('edit-ch-id').value);
  const chs  = getChambres();
  const idx  = chs.findIndex(c=>c.id===id);
  if (idx===-1) return;
  chs[idx].type   = document.getElementById('edit-ch-type').value;
  chs[idx].prix   = parseFloat(document.getElementById('edit-ch-prix').value)||chs[idx].prix;
  chs[idx].etage  = parseInt(document.getElementById('edit-ch-etage').value)||chs[idx].etage;
  chs[idx].statut = parseInt(document.getElementById('edit-ch-statut').value);
  chs[idx].desc   = document.getElementById('edit-ch-desc').value;
  chs[idx].equip  = document.getElementById('edit-ch-equip').value;
  saveChambres(chs);
  closeModal('modal-edit-chambre');
  toast(`Chambre ${id} mise à jour.`, 'success');
  logAction('MODIF_CHAMBRE', `Chambre ${id} (${chs[idx].type}) modifiée`);
  renderChambres();
}

function supprimerChambreEdit() {
  const id = parseInt(document.getElementById('edit-ch-id').value);
  const chs = getChambres();
  const ch = chs.find(c=>c.id===id);
  if (ch && ch.statut===0) { toast('Impossible de supprimer une chambre occupée.','error'); return; }
  if (!confirm(`Supprimer définitivement la chambre ${id} ?`)) return;
  saveChambres(chs.filter(c=>c.id!==id));
  closeModal('modal-edit-chambre');
  toast(`Chambre ${id} supprimée.`, 'success');
  logAction('SUPPR_CHAMBRE', `Chambre ${id} supprimée`);
  renderChambres();
}

function ajouterChambre() {
  const type  = document.getElementById('nc-type').value;
  const prix  = parseFloat(document.getElementById('nc-prix').value);
  const etage = parseInt(document.getElementById('nc-etage').value)||1;
  const statut= parseInt(document.getElementById('nc-statut').value);
  const desc  = document.getElementById('nc-desc').value;
  const equip = document.getElementById('nc-equip').value;
  if (!prix || prix < 5000) { toast('Prix invalide (min. 5 000 FCFA)', 'error'); return; }
  const chs = getChambres();
  const newId = chs.length ? Math.max(...chs.map(c=>c.id)) + 1 : 1;
  chs.push({ id:newId, type, prix, statut, etage, desc, equip });
  saveChambres(chs);
  closeModal('modal-add-chambre');
  toast(`Chambre ${newId} (${type}) ajoutée avec succès.`, 'success');
  logAction('AJOUT_CHAMBRE', `Chambre ${newId} (${type}) — ${prix.toLocaleString('fr-FR')} FCFA/nuit`);
  renderChambres();
}

/* ══════════════════════════════════════════════════════════
   7. RÉSERVATIONS
══════════════════════════════════════════════════════════ */

let resFilter = 'all';
let resSort   = 'id';
let resSearch = '';
let currentResId = null;

function filteredRes() {
  let arr = getReservations();
  if (resFilter !== 'all') arr = arr.filter(r => r.statut === resFilter);
  if (resSearch) {
    const q = resSearch.toLowerCase();
    arr = arr.filter(r =>
      r.nom.toLowerCase().includes(q) ||
      r.email.toLowerCase().includes(q) ||
      String(r.id).includes(q) ||
      String(r.chambre).includes(q) ||
      r.identite.toLowerCase().includes(q)
    );
  }
  return sortResArray(arr, resSort);
}

function sortResArray(arr, mode) {
  if (mode==='nom')     return triInsertion(arr, (a,b)=>a.nom.localeCompare(b.nom));
  if (mode==='date')    return triFusion(arr, (a,b)=>new Date(a.arrivee)-new Date(b.arrivee));
  if (mode==='montant') return triInsertion(arr, (a,b)=>b.montant-a.montant);
  return triRapide(arr, (a,b)=>a.id-b.id);
}

function renderReservations(list) {
  const arr  = list || filteredRes();
  const chs  = getChambres();
  const thead = `<thead><tr>
    <th>N° RES</th><th>Client</th><th>Identité</th><th>Chambre</th>
    <th>Arrivée</th><th>Départ</th><th>Nuits</th><th>Montant</th><th>Statut</th><th>Actions</th>
  </tr></thead>`;
  const tbody = arr.map(r => {
    const ch = rechercheBinaireId(chs, r.chambre);
    const n  = nbNuits(r.arrivee, r.depart);
    return `<tr onclick="showResDetail(${r.id})">
      <td><span class="badge badge-gold">RES-${r.id}</span></td>
      <td>
        <div class="bold">${r.nom}</div>
        <div style="font-size:11px;color:var(--text3)">${r.email}</div>
      </td>
      <td class="text-dim">${r.identite}</td>
      <td><span class="text-gold bold">${r.chambre}</span> <span class="text-dim">${ch?.type||'?'}</span></td>
      <td>${fmtDate(r.arrivee)}</td>
      <td>${fmtDate(r.depart)}</td>
      <td><span class="badge badge-blue">${n} nuit${n>1?'s':''}</span></td>
      <td class="bold">${fmt(r.montant)}</td>
      <td>${statutBadge(r.statut)}</td>
      <td onclick="event.stopPropagation()" style="white-space:nowrap">
        <button class="btn-outline btn-sm" onclick="showResDetail(${r.id})" style="margin-right:4px">Détails</button>
        ${(r.statut==='confirmee'||r.statut==='en_cours')?
          `<button class="btn-outline btn-sm" style="color:var(--danger-t);border-color:rgba(224,123,123,.3)" onclick="openAnnulation(${r.id})">Annuler</button>`:''}
      </td>
    </tr>`;
  }).join('') || `<tr class="no-hover"><td colspan="10"><div class="empty-state">
    <svg viewBox="0 0 24 24"><rect x="3" y="4" width="18" height="18" rx="2"/><line x1="3" y1="10" x2="21" y2="10"/></svg>
    <p>Aucune réservation trouvée</p></div></td></tr>`;
  document.getElementById('table-reservations').innerHTML = thead + `<tbody>${tbody}</tbody>`;
}

function filterRes(f, el) {
  document.querySelectorAll('#filter-res .pill').forEach(p=>p.classList.remove('active'));
  el.classList.add('active');
  resFilter = f; renderReservations();
}
function sortReservations(v) { resSort = v; renderReservations(); }
function searchReservations(q) { resSearch = q; renderReservations(); }

function showResDetail(id) {
  currentResId = id;
  const r   = getReservations().find(x=>x.id===id);
  if (!r) return;
  const ch  = rechercheBinaireId(getChambres(), r.chambre);
  const n   = nbNuits(r.arrivee, r.depart);
  document.getElementById('detail-res-title').textContent = `RES-${r.id}`;
  document.getElementById('detail-res-body').innerHTML = `
    <div class="detail-grid">
      <div class="detail-block">
        <div class="detail-block-title">Client</div>
        <div class="detail-row"><span class="detail-key">Nom</span><span class="detail-val">${r.nom} ${r.prenom||''}</span></div>
        <div class="detail-row"><span class="detail-key">Identité</span><span class="detail-val">${r.identite}</span></div>
        <div class="detail-row"><span class="detail-key">Nationalité</span><span class="detail-val">${r.nationalite||'—'}</span></div>
        <div class="detail-row"><span class="detail-key">Tél.</span><span class="detail-val">${r.tel}</span></div>
        <div class="detail-row"><span class="detail-key">Email</span><span class="detail-val">${r.email}</span></div>
      </div>
      <div class="detail-block">
        <div class="detail-block-title">Séjour</div>
        <div class="detail-row"><span class="detail-key">Chambre</span><span class="detail-val text-gold">${r.chambre} (${ch?.type||'?'})</span></div>
        <div class="detail-row"><span class="detail-key">Arrivée</span><span class="detail-val">${fmtDate(r.arrivee)}</span></div>
        <div class="detail-row"><span class="detail-key">Départ</span><span class="detail-val">${fmtDate(r.depart)}</span></div>
        <div class="detail-row"><span class="detail-key">Durée</span><span class="detail-val">${n} nuit${n>1?'s':''}</span></div>
        <div class="detail-row"><span class="detail-key">Personnes</span><span class="detail-val">${r.personnes}</span></div>
        <div class="detail-row"><span class="detail-key">Statut</span><span class="detail-val">${statutBadge(r.statut)}</span></div>
      </div>
    </div>
    <div class="amount-box">
      <div class="amount-label">Montant total</div>
      <div class="amount-value">${fmt(r.montant)}</div>
      <div class="amount-detail">
        ${ch ? fmt(ch.prix)+'/nuit × '+n+' nuit'+( n>1?'s':'') : ''}
        ${r.acompte>0 ? ` · Acompte versé : ${fmt(r.acompte)}` : ''}
        ${r.acompte>0 ? ` · Solde restant : ${fmt(r.montant-r.acompte)}` : ''}
      </div>
    </div>
    ${r.obs?`<div class="detail-block"><div class="detail-block-title">Observations</div><p style="color:var(--text2);font-size:12.5px;line-height:1.6">${r.obs}</p></div>`:''}`;

  const annBtn  = document.getElementById('btn-annuler-res');
  const outBtn  = document.getElementById('btn-checkout-res');
  const canAnn  = r.statut==='confirmee'||r.statut==='en_cours';
  const canOut  = r.statut==='confirmee'||r.statut==='en_cours';
  annBtn.style.display = canAnn ? '' : 'none';
  outBtn.style.display = canOut ? '' : 'none';
  openModal('modal-detail-res');
}

function annulerDepuisDetail() {
  closeModal('modal-detail-res');
  openAnnulation(currentResId);
}
function checkoutDepuisDetail() {
  closeModal('modal-detail-res');
  checkoutReservation(currentResId);
}

function openAnnulation(id) {
  currentResId = id;
  const r = getReservations().find(x=>x.id===id);
  if (!r) return;
  document.getElementById('cancel-confirm-text').innerHTML =
    `Vous êtes sur le point d'annuler la réservation <strong>RES-${r.id}</strong> de <strong>${r.nom}</strong>
    (Chambre ${r.chambre} · ${fmtDate(r.arrivee)} → ${fmtDate(r.depart)}).
    <br><br>Montant : <strong style="color:var(--danger-t)">${fmt(r.montant)}</strong>
    <br><br>Cette action est irréversible.`;
  openModal('modal-confirm-cancel');
}

function executerAnnulation() {
  const res  = getReservations();
  const idx  = res.findIndex(r=>r.id===currentResId);
  if (idx===-1) return;
  const chId = res[idx].chambre;
  res[idx].statut = 'annulee';
  saveReservations(res);
  // Libérer chambre si plus de réservation active dessus
  const encoreOccupee = res.some(r=>r.chambre===chId&&r.id!==currentResId&&(r.statut==='confirmee'||r.statut==='en_cours'));
  if (!encoreOccupee) {
    const chs = getChambres();
    const ci = chs.findIndex(c=>c.id===chId);
    if (ci!==-1) { chs[ci].statut=1; saveChambres(chs); }
  }
  logAction('ANNULATION', `RES-${currentResId} annulée — Chambre ${chId} libérée`);
  closeModal('modal-confirm-cancel');
  toast(`Réservation RES-${currentResId} annulée.`, 'success');
  renderReservations();
  renderDashboard();
}

function checkoutReservation(id) {
  const res = getReservations();
  const idx = res.findIndex(r=>r.id===id);
  if (idx===-1) return;
  if (!confirm(`Confirmer le check-out pour RES-${id} ?`)) return;
  res[idx].statut = 'terminee';
  const chId = res[idx].chambre;
  saveReservations(res);
  const chs = getChambres();
  const ci  = chs.findIndex(c=>c.id===chId);
  if (ci!==-1) { chs[ci].statut=1; saveChambres(chs); }
  logAction('CHECKOUT', `RES-${id} clôturée — Chambre ${chId} libérée`);
  toast(`Check-out RES-${id} effectué. Chambre ${chId} libérée.`, 'success');
  renderReservations();
  renderDashboard();
}

/* ── Nouvelle réservation ───────────────────────────────── */

let selectedRoomId = null;

function openModal(id) {
  if (id==='modal-reservation') {
    selectedRoomId = null;
    ['r-nom','r-prenom','r-identite','r-nationalite','r-tel','r-email','r-obs'].forEach(f=>{
      const el=document.getElementById(f); if(el) el.value='';
    });
    document.getElementById('r-arrivee').value = '';
    document.getElementById('r-depart').value  = '';
    document.getElementById('r-personnes').value = '1';
    document.getElementById('res-summary').classList.add('hidden');
    renderRoomPicker();
  }
  document.getElementById(id).classList.add('open');
}
function closeModal(id) { document.getElementById(id).classList.remove('open'); }
function closeOnOverlay(e, id) { if (e.target===document.getElementById(id)) closeModal(id); }

function renderRoomPicker() {
  const arrivee = document.getElementById('r-arrivee').value;
  const depart  = document.getElementById('r-depart').value;
  const pers    = parseInt(document.getElementById('r-personnes').value)||1;
  const chs     = getChambres();
  const picker  = document.getElementById('room-picker');
  picker.innerHTML = chs.sort((a,b)=>a.id-b.id).map(c => {
    const cap   = CAPACITES[c.type]||1;
    const libre = !arrivee || !depart ? c.statut===1 : c.statut!==0 && chambreLibrePeriode(c.id,arrivee,depart);
    const capOk = cap >= pers;
    const unavail = !libre || !capOk;
    const sel   = c.id===selectedRoomId;
    return `<div class="rpick ${unavail?'unavail':''} ${sel?'selected':''}" onclick="selectRoomPick(${c.id})" title="${c.equip}">
      <div class="rpick-id">${c.id}</div>
      <div class="rpick-type">${c.type}</div>
      <div class="rpick-price">${(c.prix/1000).toFixed(0)}k/n</div>
      <div style="font-size:9px;color:var(--text4)">${cap}p</div>
    </div>`;
  }).join('');
}

function selectRoomPick(id) {
  selectedRoomId = id;
  document.querySelectorAll('.rpick').forEach(el => el.classList.remove('selected'));
  const el = document.querySelector(`.rpick[onclick="selectRoomPick(${id})"]`);
  if (el) el.classList.add('selected');
  updateResCalc();
}

function updateResCalc() {
  renderRoomPicker();
  if (!selectedRoomId) { document.getElementById('res-summary').classList.add('hidden'); return; }
  const arrivee = document.getElementById('r-arrivee').value;
  const depart  = document.getElementById('r-depart').value;
  if (!arrivee||!depart) { document.getElementById('res-summary').classList.add('hidden'); return; }
  const n = nbNuits(arrivee, depart);
  if (n<=0) return;
  const ch = rechercheBinaireId(getChambres(), selectedRoomId);
  if (!ch) return;
  const total = ch.prix * n;
  document.getElementById('sum-nuits').textContent    = `${n} nuit${n>1?'s':''}`;
  document.getElementById('sum-prixnuit').textContent = fmt(ch.prix);
  document.getElementById('sum-total').textContent    = fmt(total);
  document.getElementById('res-summary').classList.remove('hidden');
}

function confirmerReservation() {
  const nom      = document.getElementById('r-nom').value.trim();
  const prenom   = document.getElementById('r-prenom').value.trim();
  const identite = document.getElementById('r-identite').value.trim();
  const nat      = document.getElementById('r-nationalite').value.trim();
  const tel      = document.getElementById('r-tel').value.trim();
  const email    = document.getElementById('r-email').value.trim();
  const arrivee  = document.getElementById('r-arrivee').value;
  const depart   = document.getElementById('r-depart').value;
  const pers     = parseInt(document.getElementById('r-personnes').value)||1;
  const obs      = document.getElementById('r-obs').value.trim();

  if (!nom)      { toast('Le nom est obligatoire.',           'error'); return; }
  if (!identite) { toast('Le numéro d\'identité est requis.', 'error'); return; }
  if (!tel)      { toast('Le téléphone est requis.',          'error'); return; }
  if (!email||!email.includes('@')) { toast('Email invalide.','error'); return; }
  if (!arrivee||!depart)  { toast('Veuillez sélectionner les dates.','error'); return; }
  if (new Date(depart)<=new Date(arrivee)) { toast('Le départ doit être après l\'arrivée.','error'); return; }
  if (!selectedRoomId)    { toast('Veuillez choisir une chambre.','error'); return; }

  const ch  = rechercheBinaireId(getChambres(), selectedRoomId);
  const cap = CAPACITES[ch.type]||1;
  if (pers > cap) { toast(`Chambre ${ch.type} : max ${cap} personne(s).`,'error'); return; }
  if (!chambreLibrePeriode(selectedRoomId, arrivee, depart)) { toast('Cette chambre n\'est pas libre pour ces dates.','error'); return; }

  const n     = nbNuits(arrivee, depart);
  const total = ch.prix * n;
  const id    = nextId();

  const res = getReservations();
  res.push({ id, nom, prenom, identite, nationalite:nat, tel, email,
    arrivee, depart, chambre:selectedRoomId,
    personnes:pers, montant:total, acompte:0,
    statut:'confirmee', obs, created:new Date().toISOString().slice(0,10) });
  saveReservations(res);

  // Marquer chambre occupée
  const chs = getChambres();
  const ci  = chs.findIndex(c=>c.id===selectedRoomId);
  if (ci!==-1) { chs[ci].statut=0; saveChambres(chs); }

  logAction('NOUVELLE_RES', `RES-${id} | ${nom} | Ch.${selectedRoomId} | ${fmtDate(arrivee)} → ${fmtDate(depart)} | ${fmt(total)}`);
  closeModal('modal-reservation');
  toast(`✓ Réservation RES-${id} confirmée pour ${nom}`, 'success');
  renderReservations();
  renderDashboard();
  document.getElementById('nav-badge-res').textContent = res.filter(r=>r.statut==='confirmee'||r.statut==='en_cours').length;
}

/* ══════════════════════════════════════════════════════════
   8. CLIENTS
══════════════════════════════════════════════════════════ */

let clientSort = 'nom';

function buildClientList() {
  const res = getReservations();
  const map = {};
  res.forEach(r => {
    if (!map[r.identite]) map[r.identite] = {
      nom:r.nom, prenom:r.prenom||'', identite:r.identite,
      nationalite:r.nationalite||'', tel:r.tel, email:r.email,
      sejours:0, total:0, lastVisit:''
    };
    map[r.identite].sejours++;
    if (r.statut!=='annulee') map[r.identite].total += r.montant;
    if (!map[r.identite].lastVisit || r.arrivee > map[r.identite].lastVisit)
      map[r.identite].lastVisit = r.arrivee;
  });
  return Object.values(map);
}

function renderClients(list) {
  let clients = list || buildClientList();
  if (clientSort==='sejours') clients = triInsertion(clients,(a,b)=>b.sejours-a.sejours);
  else if (clientSort==='depenses') clients = triInsertion(clients,(a,b)=>b.total-a.total);
  else clients = triInsertion(clients,(a,b)=>a.nom.localeCompare(b.nom));

  const sq = document.getElementById('search-clients')?.value.toLowerCase()||'';
  if (sq) clients = clients.filter(c=>c.nom.toLowerCase().includes(sq)||c.email.toLowerCase().includes(sq));

  const thead = `<thead><tr>
    <th>Client</th><th>Identité</th><th>Contact</th>
    <th>Nationalité</th><th>Séjours</th><th>Total dépensé</th><th>Dernière visite</th>
  </tr></thead>`;
  const tbody = clients.map(c => {
    const initials = (c.nom[0]||'') + (c.prenom?.[0]||c.nom[1]||'');
    return `<tr>
      <td>
        <div style="display:flex;align-items:center;gap:10px">
          <div style="width:32px;height:32px;border-radius:50%;background:var(--gold-glow);border:.5px solid var(--border2);display:flex;align-items:center;justify-content:center;font-size:11px;font-weight:500;color:var(--gold);flex-shrink:0">${initials.toUpperCase()}</div>
          <div>
            <div class="bold">${c.nom} ${c.prenom}</div>
            <div style="font-size:11px;color:var(--text3)">${c.email}</div>
          </div>
        </div>
      </td>
      <td class="text-dim">${c.identite}</td>
      <td class="text-dim">${c.tel}</td>
      <td class="text-dim">${c.nationalite||'—'}</td>
      <td><span class="badge badge-blue">${c.sejours} séjour${c.sejours>1?'s':''}</span></td>
      <td class="text-gold bold">${fmt(c.total)}</td>
      <td class="text-dim">${fmtDate(c.lastVisit)}</td>
    </tr>`;
  }).join('') || `<tr class="no-hover"><td colspan="7"><div class="empty-state">
    <svg viewBox="0 0 24 24"><path d="M17 21v-2a4 4 0 00-4-4H5a4 4 0 00-4 4v2"/><circle cx="9" cy="7" r="4"/></svg>
    <p>Aucun client enregistré</p></div></td></tr>`;
  document.getElementById('table-clients').innerHTML = thead + `<tbody>${tbody}</tbody>`;
}

function sortClients(v) { clientSort = v; renderClients(); }
function searchClients(q) { renderClients(); }

/* ══════════════════════════════════════════════════════════
   9. RAPPORTS
══════════════════════════════════════════════════════════ */

let chartMensuel=null;

function renderRapports() {
  const chs = getChambres();
  const res = getReservations().filter(r=>r.statut!=='annulee');
  const totalRev   = res.reduce((s,r)=>s+r.montant,0);
  const totalNuits = res.reduce((s,r)=>s+nbNuits(r.arrivee,r.depart),0);
  const avgNuits   = res.length ? (totalNuits/res.length).toFixed(1) : 0;
  const occup      = chs.filter(c=>c.statut===0).length;
  const tauxOcc    = chs.length ? Math.round(occup/chs.length*100) : 0;
  const revMoyNuit = totalNuits ? Math.round(totalRev/totalNuits) : 0;

  document.getElementById('kpi-rapports').innerHTML = [
    { label:'Revenu total',         value:fmtShort(totalRev), sub:'FCFA',         color:'var(--gold)',
      icon:`<svg viewBox="0 0 24 24"><line x1="12" y1="1" x2="12" y2="23"/><path d="M17 5H9.5a3.5 3.5 0 000 7h5a3.5 3.5 0 010 7H6"/></svg>` },
    { label:'Revenu moyen / nuit',  value:fmtShort(revMoyNuit), sub:'FCFA / nuit', color:'var(--warning-t)',
      icon:`<svg viewBox="0 0 24 24"><polyline points="22 12 18 12 15 21 9 3 6 12 2 12"/></svg>` },
    { label:'Durée moy. séjour',    value:avgNuits, sub:'nuits',               color:'var(--info-t)',
      icon:`<svg viewBox="0 0 24 24"><circle cx="12" cy="12" r="10"/><polyline points="12 6 12 12 16 14"/></svg>` },
    { label:'Taux d\'occupation',   value:tauxOcc+'%', sub:`${occup}/${chs.length} chambres`, color:'var(--success-t)',
      icon:`<svg viewBox="0 0 24 24"><rect x="3" y="3" width="18" height="18" rx="2"/><path d="M3 9h18M9 21V9"/></svg>` },
  ].map(k=>`<div class="kpi-card" style="--kpi-color:${k.color}">
    <div class="kpi-icon">${k.icon}</div>
    <div class="kpi-label">${k.label}</div>
    <div class="kpi-value">${k.value}</div>
    <div class="kpi-sub">${k.sub}</div>
  </div>`).join('');

  // Revenus par mois (12 derniers mois)
  const revParMois = {};
  const now = new Date();
  for (let i=11; i>=0; i--) {
    const d = new Date(now.getFullYear(), now.getMonth()-i, 1);
    const k = `${d.getFullYear()}-${String(d.getMonth()+1).padStart(2,'0')}`;
    revParMois[k] = 0;
  }
  res.forEach(r => {
    const k = r.arrivee?.slice(0,7);
    if (k && k in revParMois) revParMois[k] += r.montant;
  });
  const mois = Object.keys(revParMois);
  const moisLabels = mois.map(m => { const [y,mo]=m.split('-'); return ['Jan','Fév','Mar','Avr','Mai','Jun','Jul','Aoû','Sep','Oct','Nov','Déc'][parseInt(mo)-1]+' '+y.slice(2); });
  const mensCtx = document.getElementById('chart-mensuel');
  if (chartMensuel) chartMensuel.destroy();
  chartMensuel = new Chart(mensCtx, {
    type:'line',
    data:{
      labels:moisLabels,
      datasets:[{
        data:mois.map(m=>revParMois[m]),
        borderColor:'#C9A84C', backgroundColor:'rgba(201,168,76,.08)',
        borderWidth:2, fill:true, tension:.4,
        pointBackgroundColor:'#C9A84C', pointRadius:3
      }]
    },
    options:{
      responsive:true, maintainAspectRatio:false,
      plugins:{legend:{display:false}, tooltip:{callbacks:{label:c=>fmt(c.raw)}}},
      scales:{
        x:{ticks:{color:'#6A5E50',font:{size:10}}, grid:{display:false}},
        y:{ticks:{color:'#6A5E50',callback:v=>fmtShort(v)}, grid:{color:'rgba(201,168,76,.06)'}}
      }
    }
  });

  // Top chambres
  const revCh = {};
  const resCh = {};
  res.forEach(r=>{
    revCh[r.chambre]=(revCh[r.chambre]||0)+r.montant;
    resCh[r.chambre]=(resCh[r.chambre]||0)+1;
  });
  const topChs = Object.entries(revCh).sort((a,b)=>b[1]-a[1]).slice(0,5);
  document.getElementById('top-chambres-list').innerHTML = topChs.map(([id,rev],i)=>{
    const ch = rechercheBinaireId(chs, parseInt(id));
    return `<div class="top-ch-item">
      <div class="top-ch-rank">${i+1}</div>
      <div class="top-ch-info">
        <div class="top-ch-name">Chambre ${id} <span style="color:var(--text3)">${ch?.type||''}</span></div>
        <div class="top-ch-sub">${resCh[id]} séjour${resCh[id]>1?'s':''}</div>
      </div>
      <div class="top-ch-rev">${fmtShort(rev)}</div>
    </div>`;
  }).join('') || '<p style="color:var(--text3);font-size:12px;padding:8px 0">Aucune donnée</p>';

  // Tableau performances par type
  const typeStats = {};
  res.forEach(r=>{
    const ch = chs.find(c=>c.id===r.chambre);
    if (!ch) return;
    if (!typeStats[ch.type]) typeStats[ch.type]={type:ch.type,sejours:0,rev:0,nuits:0};
    typeStats[ch.type].sejours++;
    typeStats[ch.type].rev += r.montant;
    typeStats[ch.type].nuits += nbNuits(r.arrivee,r.depart);
  });
  const types = Object.values(typeStats).sort((a,b)=>b.rev-a.rev);
  const perfHead = `<thead><tr><th>Type</th><th>Séjours</th><th>Nuits totales</th><th>Revenu total</th><th>Rev. moy/séjour</th></tr></thead>`;
  const perfBody = types.map(t=>`<tr>
    <td><span class="badge" style="background:${TYPE_COLORS[t.type]+'22'};color:${TYPE_COLORS[t.type]}">${t.type}</span></td>
    <td>${t.sejours}</td><td>${t.nuits}</td>
    <td class="bold text-gold">${fmt(t.rev)}</td>
    <td>${fmt(Math.round(t.rev/t.sejours))}</td>
  </tr>`).join('') || `<tr class="no-hover"><td colspan="5" style="text-align:center;color:var(--text3);padding:24px">Aucune donnée</td></tr>`;
  document.getElementById('table-perf').innerHTML = perfHead + `<tbody>${perfBody}</tbody>`;
}

/* ══════════════════════════════════════════════════════════
   10. JOURNAL
══════════════════════════════════════════════════════════ */

function renderJournal() {
  const logs = getLog();
  const container = document.getElementById('log-list');
  if (!logs.length) {
    container.innerHTML = `<div class="log-empty">Aucune action enregistrée pour l'instant.</div>`;
    return;
  }
  container.innerHTML = logs.map(l=>{
    const d = new Date(l.ts);
    const time = `${d.toLocaleDateString('fr-FR')} ${d.toLocaleTimeString('fr-FR',{hour:'2-digit',minute:'2-digit'})}`;
    const icons = { NOUVELLE_RES:'✅', ANNULATION:'❌', CHECKOUT:'🏁', MODIF_CHAMBRE:'✏️',
                    AJOUT_CHAMBRE:'➕', SUPPR_CHAMBRE:'🗑️', EXPORT:'📥' };
    return `<div class="log-entry">
      <span class="log-time">${time}</span>
      <span class="log-action">${icons[l.action]||'•'} ${l.action}</span>
      <span class="log-detail">${l.detail}</span>
    </div>`;
  }).join('');
}

function clearLog() {
  if (!confirm('Vider le journal ?')) return;
  saveLog([]);
  renderJournal();
}

/* ══════════════════════════════════════════════════════════
   11. EXPORT CSV
══════════════════════════════════════════════════════════ */

function exportCSV() {
  const res = getReservations();
  const chs = getChambres();
  const lines = [['N_Reservation','Client','Identite','Tel','Email','Chambre','Type','Arrivee','Depart','Nuits','Personnes','Montant_FCFA','Acompte_FCFA','Statut','Observations'].join(';')];
  res.forEach(r=>{
    const ch = chs.find(c=>c.id===r.chambre);
    const n  = nbNuits(r.arrivee, r.depart);
    lines.push([`RES-${r.id}`,r.nom,r.identite,r.tel,r.email,r.chambre,ch?.type||'?',
      fmtDate(r.arrivee),fmtDate(r.depart),n,r.personnes,r.montant,r.acompte,r.statut,r.obs||''].join(';'));
  });
  const blob = new Blob(['\uFEFF'+lines.join('\n')], {type:'text/csv;charset=utf-8'});
  const a = document.createElement('a');
  a.href = URL.createObjectURL(blob);
  a.download = `hotel_prestige_reservations_${new Date().toISOString().slice(0,10)}.csv`;
  a.click();
  logAction('EXPORT', `${res.length} réservation(s) exportée(s) en CSV`);
  toast(`${res.length} réservations exportées en CSV.`, 'success');
}

/* ══════════════════════════════════════════════════════════
   12. TOASTS
══════════════════════════════════════════════════════════ */

function toast(msg, type='info') {
  const icons = { success:'✅', error:'❌', info:'ℹ️' };
  const t = document.createElement('div');
  t.className = `toast toast-${type}`;
  t.innerHTML = `<span class="toast-icon">${icons[type]||'•'}</span>
    <span class="toast-text">${msg}</span>
    <button class="toast-close" onclick="this.parentElement.remove()">✕</button>`;
  document.getElementById('toast-container').appendChild(t);
  requestAnimationFrame(()=>requestAnimationFrame(()=>t.classList.add('show')));
  setTimeout(()=>{ t.classList.remove('show'); setTimeout(()=>t.remove(),300); }, 4000);
}

/* ══════════════════════════════════════════════════════════
   13. DATE SIDEBAR
══════════════════════════════════════════════════════════ */

function updateSidebarDate() {
  const now = new Date();
  const jours = ['Dimanche','Lundi','Mardi','Mercredi','Jeudi','Vendredi','Samedi'];
  const mois  = ['jan','fév','mar','avr','mai','jun','jul','aoû','sep','oct','nov','déc'];
  document.getElementById('sidebar-date').textContent =
    `${jours[now.getDay()]} ${now.getDate()} ${mois[now.getMonth()]} ${now.getFullYear()}`;
}

/* ══════════════════════════════════════════════════════════
   14. INITIALISATION
══════════════════════════════════════════════════════════ */

window.addEventListener('DOMContentLoaded', () => {
  initData();
  updateSidebarDate();

  // Splash screen
  setTimeout(() => {
    document.getElementById('splash').classList.add('fade-out');
    setTimeout(() => {
      document.getElementById('splash').style.display = 'none';
      document.getElementById('app').classList.remove('hidden');
      renderDashboard();
    }, 600);
  }, 1800);
});
