# LookStore v1.0
**Projet ASD — LMI2 — UIDT Thiès 2025/2026**

Système de gestion d'un commerce en ligne (vêtements, chaussures, accessoires).

## Compilation et exécution

```bash
# 1. Crée les dossiers nécessaires
make init

# 2. Compile tout le projet
make

# 3. Lance la boutique
./lookstore

# 4. Nettoie les fichiers compilés
make clean
```

## Lancer le benchmark Python

```bash
# Installe les dépendances si besoin
pip install matplotlib numpy

# Lance le benchmark
python3 benchmark.py
```
Les courbes sont sauvegardées dans `docs/`.

## Organisation du projet

```
LookStore/
├── src/             ← Code source C
│   ├── main.c       ← Menu principal et navigation
│   ├── auth.c/h     ← Inscription, connexion, hash
│   ├── produit.c/h  ← Gestion produits + tri
│   ├── commande.c/h ← Gestion commandes
│   ├── stats.c/h    ← Statistiques et dashboard
│   ├── structures.h ← Toutes les structs
│   └── utils.c/h    ← Fonctions utilitaires
├── data/            ← Fichiers binaires .dat
├── docs/            ← Rapport LaTeX + courbes
├── benchmark.py     ← Benchmark + courbes Python
├── Makefile
└── README.md
```

## Structures de données utilisées

| Structure | Utilisation |
|-----------|-------------|
| Tableau statique | Admins (capacité fixe MAX_ADMINS=50) |
| Tableau dynamique | Produits, Clients, Commandes (realloc × 2) |

## Code admin
Le code d'accès administrateur est : **look2026**
