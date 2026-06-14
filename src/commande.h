#ifndef COMMANDE_H
#define COMMANDE_H

/* ============================================================
   LOOKSTORE v1.0 — commande.h
   Déclarations des fonctions de gestion des commandes.
   Les commandes contiennent un POINTEUR vers Produit
   (exigence prof : relation entre 2 structs par pointeur).
   ============================================================ */

#include "structures.h"

/* --- PERSISTANCE --- */
void charger_commandes(TabDynCommande *tdc, TabDynProduit *tdp);
void sauvegarder_commandes(TabDynCommande *tdc);

/* --- OPÉRATIONS --- */
int  passer_commande(TabDynCommande *tdc, TabDynProduit *tdp, int id_client);
int  annuler_commande(TabDynCommande *tdc, TabDynProduit *tdp, int id_client);
void afficher_mes_commandes(TabDynCommande *tdc, int id_client);
void afficher_toutes_commandes(TabDynCommande *tdc);

#endif /* COMMANDE_H */
