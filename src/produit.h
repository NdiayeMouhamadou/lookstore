#ifndef PRODUIT_H
#define PRODUIT_H

/* ============================================================
   LOOKSTORE v1.0 — produit.h
   Déclarations des fonctions de gestion des produits.
   Les produits sont stockés dans un tableau dynamique.
   ============================================================ */

#include "structures.h"

/* --- PERSISTANCE --- */
void charger_produits(TabDynProduit *tdp);
void sauvegarder_produits(TabDynProduit *tdp);

/* --- DONNÉES DE DÉMO --- */
/* Charge 5 produits démo si le fichier est vide au démarrage */
void charger_donnees_demo(TabDynProduit *tdp);

/* --- OPÉRATIONS CRUD --- */
int   ajouter_produit(TabDynProduit *tdp);          /* retourne id ou -1       */
int   modifier_produit(TabDynProduit *tdp);         /* retourne 1=ok, 0=echec  */
int   supprimer_produit(TabDynProduit *tdp);        /* retourne 1=ok, 0=echec  */
Produit *rechercher_produit_par_id(TabDynProduit *tdp, int id);

/* --- AFFICHAGE --- */
void afficher_catalogue(TabDynProduit *tdp);        /* tous les produits dispo  */
void afficher_produit(Produit *p);                  /* un seul produit          */
void rechercher_produit(TabDynProduit *tdp);        /* par nom OU catégorie     */

/* --- TRI (2 algorithmes comme exigé par le prof) --- */
void tri_insertion_prix(TabDynProduit *tdp);        /* tri par insertion (prix croissant)  */
void tri_rapide_nom(TabDynProduit *tdp, int g, int d); /* tri rapide (nom alphabétique)   */

#endif /* PRODUIT_H */
