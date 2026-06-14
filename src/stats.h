#ifndef STATS_H
#define STATS_H

/* ============================================================
   LOOKSTORE v1.0 — stats.h
   Déclarations des fonctions de statistiques et dashboard.
   Calcule min, max, moyenne, médiane, écart-type sur les prix.
   ============================================================ */

#include "structures.h"

/* --- AGRÉGATIONS SUR LES PRIX DES PRODUITS --- */
float stats_min_prix(TabDynProduit *tdp);
float stats_max_prix(TabDynProduit *tdp);
float stats_moyenne_prix(TabDynProduit *tdp);
float stats_mediane_prix(TabDynProduit *tdp);
float stats_ecart_type_prix(TabDynProduit *tdp);

/* --- DASHBOARD ADMIN --- */
void afficher_dashboard(TabDynProduit *tdp, TabDynCommande *tdc);

/* --- GESTION CLIENTS (vue admin) --- */
void afficher_liste_clients(TabDynClient *tdc);

#endif /* STATS_H */
