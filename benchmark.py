#!/usr/bin/env python3
# ============================================================
# LOOKSTORE v1.0 — benchmark.py
# Compare tableau statique vs tableau dynamique
# Opérations : Insertion, Recherche, Suppression, Tri
# Tailles     : n = 100, 1000, 10000, 100000
# Répétitions : 10 fois → moyenne + écart-type
# ============================================================

import time
import random
import math
import copy
import matplotlib.pyplot as plt
import numpy as np
import os

# Créer le dossier docs s'il n'existe pas
os.makedirs("docs", exist_ok=True)

# ============================================================
# 1. GÉNÉRATION DES DONNÉES
# ============================================================

def gen_produit(i):
    """Génère un produit simulant la struct Produit en C."""
    cats = ["Vetement", "Chaussure", "Accessoire", "Sac", "Bijou"]
    return {
        "id"       : i,
        "nom"      : f"Produit_{i:06d}",
        "prix"     : round(random.uniform(10.0, 500.0), 2),  # Prix plus réalistes
        "quantite" : random.randint(1, 100),
        "categorie": random.choice(cats)
    }

def gen_data(n):
    """Génère n produits mélangés (distribution uniforme)."""
    data = [gen_produit(i) for i in range(n)]
    random.shuffle(data)
    return data

# ============================================================
# 2. TABLEAU STATIQUE
# ============================================================

def insert_stat(tab, p, cap):
    """Insertion O(1) — échoue si plein."""
    if len(tab) < cap:
        tab.append(p)
        return True
    return False

def search_stat(tab, id_c):
    """Recherche linéaire O(n)."""
    for p in tab:
        if p["id"] == id_c:
            return p
    return None

def delete_stat(tab, id_c):
    """Suppression O(n) — décalage des éléments."""
    for i, p in enumerate(tab):
        if p["id"] == id_c:
            tab.pop(i)
            return True
    return False

def tri_insertion(tab):
    """Tri par insertion O(n²) sur le prix."""
    if not tab:
        return []
    arr = tab[:]
    for i in range(1, len(arr)):
        cle = arr[i]
        j = i - 1
        while j >= 0 and arr[j]["prix"] > cle["prix"]:
            arr[j+1] = arr[j]
            j -= 1
        arr[j+1] = cle
    return arr

# ============================================================
# 3. TABLEAU DYNAMIQUE
# ============================================================

class TabDyn:
    """Simule TabDynProduit en C avec realloc × 2."""
    def __init__(self):
        self.cap = 8
        self.nb  = 0
        self.tab = [None] * self.cap

    def inserer(self, p):
        """Insertion amortie O(1) — double si plein."""
        if self.nb >= self.cap:
            self.cap *= 2                    # REALLOC : capacité × 2
            nouveau = [None] * self.cap
            for i in range(self.nb):
                nouveau[i] = self.tab[i]
            self.tab = nouveau
        self.tab[self.nb] = p
        self.nb += 1

    def rechercher(self, id_c):
        """Recherche linéaire O(n)."""
        for i in range(self.nb):
            if self.tab[i]["id"] == id_c:
                return self.tab[i]
        return None

    def supprimer(self, id_c):
        """Suppression O(n) avec décalage."""
        for i in range(self.nb):
            if self.tab[i]["id"] == id_c:
                for j in range(i, self.nb-1):
                    self.tab[j] = self.tab[j+1]
                self.tab[self.nb-1] = None
                self.nb -= 1
                return True
        return False

    def tri_rapide(self, g=None, d=None):
        """Tri rapide O(n log n) sur le nom."""
        if self.nb <= 1:
            return
        if g is None:
            g = 0
        if d is None:
            d = self.nb - 1
        if g < d:
            p = self._part(g, d)
            self.tri_rapide(g, p-1)
            self.tri_rapide(p+1, d)

    def _part(self, g, d):
        pivot = self.tab[d]["nom"]
        i = g - 1
        for j in range(g, d):
            if self.tab[j]["nom"] <= pivot:
                i += 1
                self.tab[i], self.tab[j] = self.tab[j], self.tab[i]
        self.tab[i+1], self.tab[d] = self.tab[d], self.tab[i+1]
        return i + 1
    
    def to_list(self):
        """Convertit en liste pour le tri statique."""
        return [self.tab[i] for i in range(self.nb)]

# ============================================================
# 4. MESURE DU TEMPS (10 répétitions)
# ============================================================

REP = 10

def mesurer(func, *args, **kwargs):
    """Retourne (moyenne_ms, ecart_type_ms) sur REP répétitions."""
    temps = []
    for _ in range(REP):
        t0 = time.perf_counter()
        result = func(*args, **kwargs)
        temps.append(time.perf_counter() - t0)
    
    moy = sum(temps) / REP
    std = math.sqrt(sum((t - moy)**2 for t in temps) / REP)
    return moy * 1000, std * 1000  # en millisecondes

# ============================================================
# 5. BENCHMARK
# ============================================================

TAILLES = [100, 500, 1000, 5000, 10000]  # Tailles réduites pour exécution plus rapide
OPS = ["insertion", "recherche", "suppression", "tri"]

# Structure pour stocker les résultats
res = {
    "statique": {op: {"moy": [], "std": []} for op in OPS},
    "dynamique": {op: {"moy": [], "std": []} for op in OPS}
}

print("="*65)
print("   LOOKSTORE — BENCHMARK STRUCTURES DE DONNÉES")
print("="*65)
print(f"\nRépétitions par mesure : {REP}")
print(f"Tailles testées : {TAILLES}\n")

for n in TAILLES:
    print(f"\n>>> n = {n}")
    data = gen_data(n)
    id_c = data[n//2]["id"] if n > 0 else 0
    cap = n + 10

    # ----------------------------------------------------
    # STATIQUE
    # ----------------------------------------------------
    
    # Insertion
    def test_insert_stat():
        tab = []
        for p in data:
            insert_stat(tab, p, cap)
        return tab
    
    moy, std = mesurer(test_insert_stat)
    res["statique"]["insertion"]["moy"].append(moy)
    res["statique"]["insertion"]["std"].append(std)
    
    # Recherche
    tab_s = data.copy()
    moy, std = mesurer(search_stat, tab_s, id_c)
    res["statique"]["recherche"]["moy"].append(moy)
    res["statique"]["recherche"]["std"].append(std)
    
    # Suppression
    def test_delete_stat():
        tab = data.copy()
        delete_stat(tab, id_c)
        return tab
    
    moy, std = mesurer(test_delete_stat)
    res["statique"]["suppression"]["moy"].append(moy)
    res["statique"]["suppression"]["std"].append(std)
    
    # Tri
    moy, std = mesurer(tri_insertion, data)
    res["statique"]["tri"]["moy"].append(moy)
    res["statique"]["tri"]["std"].append(std)
    
    # ----------------------------------------------------
    # DYNAMIQUE
    # ----------------------------------------------------
    
    # Insertion
    def build_dyn():
        td = TabDyn()
        for p in data:
            td.inserer(p)
        return td
    
    moy, std = mesurer(build_dyn)
    res["dynamique"]["insertion"]["moy"].append(moy)
    res["dynamique"]["insertion"]["std"].append(std)
    
    # Recherche
    td = build_dyn()
    moy, std = mesurer(td.rechercher, id_c)
    res["dynamique"]["recherche"]["moy"].append(moy)
    res["dynamique"]["recherche"]["std"].append(std)
    
    # Suppression
    def test_delete_dyn():
        td = build_dyn()
        td.supprimer(id_c)
        return td
    
    moy, std = mesurer(test_delete_dyn)
    res["dynamique"]["suppression"]["moy"].append(moy)
    res["dynamique"]["suppression"]["std"].append(std)
    
    # Tri
    def test_tri_dyn():
        td = build_dyn()
        td.tri_rapide()
        return td
    
    moy, std = mesurer(test_tri_dyn)
    res["dynamique"]["tri"]["moy"].append(moy)
    res["dynamique"]["tri"]["std"].append(std)
    
    # Affichage résumé
    print(f"  {'Opération':12s} | {'Statique (ms)':>15s} | {'Dynamique (ms)':>15s}")
    print(f"  {'-'*12} | {'-'*15} | {'-'*15}")
    for op in OPS:
        ms = res["statique"][op]["moy"][-1]
        ss = res["statique"][op]["std"][-1]
        md = res["dynamique"][op]["moy"][-1]
        sd = res["dynamique"][op]["std"][-1]
        print(f"  {op:12s} | {ms:8.2f} ± {ss:5.2f} | {md:8.2f} ± {sd:5.2f}")

# ============================================================
# 6. COURBES
# ============================================================

print("\n" + "="*65)
print("   GÉNÉRATION DES COURBES")
print("="*65)

TITRES = {
    "insertion": "Insertion (fin de tableau)",
    "recherche": "Recherche par ID",
    "suppression": "Suppression par ID",
    "tri": "Tri (Insertion vs Rapide)"
}

COULEURS = {"statique": "steelblue", "dynamique": "tomato"}
STYLES = {"statique": "-", "dynamique": "--"}

# Figure 1 : Courbes de performance
fig, axes = plt.subplots(2, 2, figsize=(14, 10))
fig.suptitle("LookStore — Comparaison Tableau Statique vs Dynamique\n"
             "Université Iba Der Thiam de Thiès - LMI2 ASD 2025/2026",
             fontsize=14, fontweight='bold')

x = np.array(TAILLES)

for idx, op in enumerate(OPS):
    ax = axes[idx // 2, idx % 2]
    
    # Données statique
    ms = np.array(res["statique"][op]["moy"])
    ss = np.array(res["statique"][op]["std"])
    
    # Données dynamique
    md = np.array(res["dynamique"][op]["moy"])
    sd = np.array(res["dynamique"][op]["std"])
    
    # Tracé avec barres d'erreur
    ax.errorbar(x, ms, yerr=ss, marker='o', label='Tableau Statique',
                color=COULEURS["statique"], linestyle=STYLES["statique"], 
                lw=2, capsize=5, markersize=8)
    ax.errorbar(x, md, yerr=sd, marker='s', label='Tableau Dynamique',
                color=COULEURS["dynamique"], linestyle=STYLES["dynamique"], 
                lw=2, capsize=5, markersize=8)
    
    # Courbes théoriques
    if op == "tri":
        # O(n²) pour tri insertion (statique)
        if ms[-1] > 0 and x[-1] > 0:
            theo_n2 = ms[-1] * (x / x[-1])**2
            ax.plot(x, theo_n2, 'g:', lw=1.5, label='Théorique O(n²)', alpha=0.7)
        # O(n log n) pour tri rapide (dynamique)
        if md[-1] > 0 and x[-1] > 0:
            theo_nlogn = md[-1] * (x * np.log2(x)) / (x[-1] * np.log2(x[-1]))
            ax.plot(x, theo_nlogn, 'm--', lw=1.5, label='Théorique O(n log n)', alpha=0.7)
    else:
        # O(n) pour recherche et suppression
        if ms[-1] > 0 and x[-1] > 0:
            theo_n = ms[-1] * (x / x[-1])
            ax.plot(x, theo_n, 'g:', lw=1.5, label='Théorique O(n)', alpha=0.7)
    
    ax.set_xlabel('Nombre de produits (n)', fontsize=11)
    ax.set_ylabel('Temps (ms)', fontsize=11)
    ax.set_title(TITRES[op], fontsize=12, fontweight='bold')
    ax.legend(loc='upper left', fontsize=9)
    ax.grid(True, alpha=0.3, linestyle='--')
    ax.set_xscale('log')
    ax.set_yscale('log')
    ax.set_xlim([min(x)*0.9, max(x)*1.1])

plt.tight_layout()
plt.savefig("docs/benchmark.pdf", bbox_inches='tight', dpi=150)
plt.savefig("docs/benchmark.png", bbox_inches='tight', dpi=150)
print("✓ Courbes sauvegardées dans docs/benchmark.pdf et docs/benchmark.png")

# Figure 2 : Histogramme comparatif à la plus grande taille
fig2, ax2 = plt.subplots(figsize=(10, 6))

n_max = TAILLES[-1]
operations = []
stat_times = []
dyn_times = []

for op in OPS:
    operations.append(TITRES[op].split('(')[0].strip())
    stat_times.append(res["statique"][op]["moy"][-1])
    dyn_times.append(res["dynamique"][op]["moy"][-1])

x_pos = np.arange(len(operations))
width = 0.35

bars1 = ax2.bar(x_pos - width/2, stat_times, width, label='Tableau Statique', 
                color='steelblue', edgecolor='black')
bars2 = ax2.bar(x_pos + width/2, dyn_times, width, label='Tableau Dynamique', 
                color='tomato', edgecolor='black')

# Ajouter les valeurs sur les barres
for bar in bars1:
    height = bar.get_height()
    ax2.annotate(f'{height:.1f}ms', xy=(bar.get_x() + bar.get_width()/2, height),
                 xytext=(0, 3), textcoords="offset points", ha='center', va='bottom', fontsize=9)
for bar in bars2:
    height = bar.get_height()
    ax2.annotate(f'{height:.1f}ms', xy=(bar.get_x() + bar.get_width()/2, height),
                 xytext=(0, 3), textcoords="offset points", ha='center', va='bottom', fontsize=9)

ax2.set_xlabel('Opérations', fontsize=12)
ax2.set_ylabel('Temps (ms)', fontsize=12)
ax2.set_title(f'Comparaison des performances à n = {n_max} produits', fontsize=14, fontweight='bold')
ax2.set_xticks(x_pos)
ax2.set_xticklabels(operations)
ax2.legend(loc='upper left', fontsize=11)
ax2.grid(True, axis='y', alpha=0.3, linestyle='--')

plt.tight_layout()
plt.savefig("docs/histogramme.pdf", bbox_inches='tight', dpi=150)
plt.savefig("docs/histogramme.png", bbox_inches='tight', dpi=150)
print("✓ Histogramme sauvegardé dans docs/histogramme.pdf et docs/histogramme.png")

# Figure 3 : Facteur de ralentissement
fig3, ax3 = plt.subplots(figsize=(10, 6))

factors = []
op_names = []

for op in OPS:
    stat_t = res["statique"][op]["moy"][-1]
    dyn_t = res["dynamique"][op]["moy"][-1]
    if stat_t > 0 and dyn_t > 0:
        factor = max(stat_t, dyn_t) / min(stat_t, dyn_t)
        factors.append(factor)
        winner = "Statique" if stat_t < dyn_t else "Dynamique"
        op_names.append(f"{TITRES[op].split('(')[0].strip()}\n({winner})")

colors = ['steelblue' if 'Statique' in name else 'tomato' for name in op_names]
bars = ax3.bar(op_names, factors, color=colors, edgecolor='black', alpha=0.8)

for bar, factor in zip(bars, factors):
    ax3.annotate(f'×{factor:.1f}', xy=(bar.get_x() + bar.get_width()/2, bar.get_height()),
                 xytext=(0, 3), textcoords="offset points", ha='center', va='bottom', 
                 fontsize=10, fontweight='bold')

ax3.axhline(y=1.0, color='black', linestyle='--', lw=1.5, label='Égalité parfaite')
ax3.set_ylabel('Facteur de ralentissement', fontsize=12)
ax3.set_title(f'Quelle structure est la plus rapide ? (n = {n_max})', fontsize=14, fontweight='bold')
ax3.set_ylim(0, max(factors) * 1.2)
ax3.legend(loc='upper right', fontsize=10)
ax3.grid(True, axis='y', alpha=0.3, linestyle='--')

plt.tight_layout()
plt.savefig("docs/facteur_ralentissement.pdf", bbox_inches='tight', dpi=150)
plt.savefig("docs/facteur_ralentissement.png", bbox_inches='tight', dpi=150)
print("✓ Graphique des facteurs sauvegardé")

# Affichage à l'écran
plt.show()

print("\n" + "="*65)
print("   BENCHMARK TERMINÉ")
print(f"   Résultats sauvegardés dans le dossier 'docs/'")
print("="*65)

# Affichage d'un résumé final
print("\n📊 RÉSUMÉ DES PERFORMANCES (n = {}) :".format(n_max))
print("-" * 50)
for op in OPS:
    stat_t = res["statique"][op]["moy"][-1]
    dyn_t = res["dynamique"][op]["moy"][-1]
    fastest = "Statique" if stat_t < dyn_t else "Dynamique"
    ratio = max(stat_t, dyn_t) / min(stat_t, dyn_t)
    print(f"  {TITRES[op]:25s} : {fastest} (×{ratio:.2f} plus rapide)")