/* ============================================================
   LOOKSTORE v1.0 — stats.c
   Calcul des statistiques sur les prix des produits.
   Fonctions : min, max, moyenne, médiane, écart-type.
   ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <math.h>
#include <string.h>
#include "stats.h"
#include "produit.h"

/* ============================================================
   SECTION 1 : AGRÉGATIONS STATISTIQUES
   ============================================================ */

/* ------------------------------------------------------------
   stats_min_prix : retourne le prix minimum parmi tous les produits.
   Complexité : O(n) — on parcourt tout le tableau une seule fois.
   ------------------------------------------------------------ */
float stats_min_prix(TabDynProduit *tdp) {
    if (tdp->nb == 0) return 0.0f;
    float min = tdp->tab[0]->prix; /* on commence avec le premier élément     */
    for (int i = 1; i < tdp->nb; i++) {
        if (tdp->tab[i]->prix < min) {
            min = tdp->tab[i]->prix; /* on met à jour si on trouve plus petit */
        }
    }
    return min;
}

/* ------------------------------------------------------------
   stats_max_prix : retourne le prix maximum.
   Complexité : O(n)
   ------------------------------------------------------------ */
float stats_max_prix(TabDynProduit *tdp) {
    if (tdp->nb == 0) return 0.0f;
    float max = tdp->tab[0]->prix;
    for (int i = 1; i < tdp->nb; i++) {
        if (tdp->tab[i]->prix > max) {
            max = tdp->tab[i]->prix;
        }
    }
    return max;
}

/* ------------------------------------------------------------
   stats_moyenne_prix : retourne la moyenne des prix.
   Formule : somme de tous les prix / nombre de produits
   Complexité : O(n)
   ------------------------------------------------------------ */
float stats_moyenne_prix(TabDynProduit *tdp) {
    if (tdp->nb == 0) return 0.0f;
    float somme = 0.0f;
    for (int i = 0; i < tdp->nb; i++) {
        somme += tdp->tab[i]->prix; /* accumule la somme des prix             */
    }
    return somme / (float)tdp->nb; /* divise par le nombre d'éléments         */
}

/* ------------------------------------------------------------
   stats_mediane_prix : retourne la médiane des prix.
   Principe : on copie les prix dans un tableau temporaire,
   on le trie par insertion, puis on prend l'élément du milieu.
   Complexité : O(n²) à cause du tri par insertion.
   ------------------------------------------------------------ */
float stats_mediane_prix(TabDynProduit *tdp) {
    if (tdp->nb == 0) return 0.0f;

    /* copie des prix dans un tableau temporaire de flottants */
    float *prix_copy = (float *)malloc(tdp->nb * sizeof(float));
    for (int i = 0; i < tdp->nb; i++) {
        prix_copy[i] = tdp->tab[i]->prix;
    }

    /* tri par insertion pour ordonner les prix */
    for (int i = 1; i < tdp->nb; i++) {
        float cle = prix_copy[i];
        int j = i - 1;
        while (j >= 0 && prix_copy[j] > cle) {
            prix_copy[j + 1] = prix_copy[j];
            j--;
        }
        prix_copy[j + 1] = cle;
    }

    float mediane;
    int n = tdp->nb;
    if (n % 2 == 1) {
        /* nombre impair → l'élément du milieu est la médiane                  */
        mediane = prix_copy[n / 2];
    } else {
        /* nombre pair → moyenne des deux éléments du milieu                   */
        mediane = (prix_copy[n / 2 - 1] + prix_copy[n / 2]) / 2.0f;
    }

    free(prix_copy); /* libère le tableau temporaire                           */
    return mediane;
}

/* ------------------------------------------------------------
   stats_ecart_type_prix : retourne l'écart-type des prix.
   Formule : sqrt( somme( (xi - moyenne)² ) / n )
   Complexité : O(n)
   ------------------------------------------------------------ */
float stats_ecart_type_prix(TabDynProduit *tdp) {
    if (tdp->nb == 0) return 0.0f;
    float moy = stats_moyenne_prix(tdp);
    float somme_carres = 0.0f;
    for (int i = 0; i < tdp->nb; i++) {
        float diff = tdp->tab[i]->prix - moy; /* écart à la moyenne           */
        somme_carres += diff * diff;           /* carré de l'écart             */
    }
    return (float)sqrt(somme_carres / (float)tdp->nb); /* racine carrée       */
}

/* ============================================================
   SECTION 2 : DASHBOARD ET VUES ADMIN
   ============================================================ */

/* ------------------------------------------------------------
   afficher_dashboard : affiche un résumé complet pour l'admin.
   Montre les stats produits + les infos commandes.
   ------------------------------------------------------------ */
void afficher_dashboard(TabDynProduit *tdp, TabDynCommande *tdc) {
    printf("\n========== DASHBOARD ADMIN ==========\n");

    /* --- Bloc produits --- */
    printf("\n  [ PRODUITS ]\n");
    printf("  Nombre de produits : %d\n", tdp->nb);
    if (tdp->nb > 0) {
        printf("  Prix minimum       : %.0f FCFA\n", stats_min_prix(tdp));
        printf("  Prix maximum       : %.0f FCFA\n", stats_max_prix(tdp));
        printf("  Prix moyen         : %.0f FCFA\n", stats_moyenne_prix(tdp));
    }

    /* --- Bloc commandes --- */
    printf("\n  [ COMMANDES ]\n");
    printf("  Nombre de commandes: %d\n", tdc->nb);

    /* compte les commandes par statut */
    int en_attente = 0, livrees = 0;
    float total_ventes = 0.0f;
    for (int i = 0; i < tdc->nb; i++) {
        if (strcmp(tdc->tab[i]->statut, "en attente") == 0) en_attente++;
        else livrees++;
        /* calcule le total des ventes */
        if (tdc->tab[i]->produit != NULL) {
            total_ventes += tdc->tab[i]->produit->prix * tdc->tab[i]->quantite;
        }
    }
    printf("  En attente         : %d\n", en_attente);
    printf("  Livrees            : %d\n", livrees);
    printf("  Total ventes       : %.0f FCFA\n", total_ventes);

    /* --- Produit le plus vendu --- */
    printf("\n  [ PRODUIT LE PLUS VENDU ]\n");
    /* on cherche le produit qui apparaît le plus dans les commandes          */
    if (tdc->nb == 0) {
        printf("  Aucune commande encore.\n");
    } else {
        /* tableau temporaire pour compter les ventes par produit             */
        int max_qte = 0;
        char meilleur_nom[MAX_NOM] = "Aucun";
        /* pour chaque produit, on somme les quantités commandées             */
        for (int i = 0; i < tdp->nb; i++) {
            int total_qte = 0;
            for (int j = 0; j < tdc->nb; j++) {
                if (tdc->tab[j]->produit != NULL &&
                    tdc->tab[j]->produit->id == tdp->tab[i]->id) {
                    total_qte += tdc->tab[j]->quantite;
                }
            }
            if (total_qte > max_qte) {
                max_qte = total_qte;
                strcpy(meilleur_nom, tdp->tab[i]->nom);
            }
        }
        printf("  Produit: %-20s | Quantite totale vendue: %d\n",
               meilleur_nom, max_qte);
    }

    printf("\n=====================================\n");
}

/* ------------------------------------------------------------
   afficher_liste_clients : affiche tous les clients inscrits
   (vue réservée à l'admin).
   ------------------------------------------------------------ */
void afficher_liste_clients(TabDynClient *tdc) {
    printf("\n========== LISTE DES CLIENTS ==========\n");
    if (tdc->nb == 0) {
        printf("  Aucun client inscrit.\n");
    }
    for (int i = 0; i < tdc->nb; i++) {
        Client *c = tdc->tab[i];
        printf("  [%d] %-25s | %-30s | %s\n",
               c->id,
               c->nom,
               c->email,
               c->bloque ? "BLOQUE" : "Actif");
    }
    printf("========================================\n");
    printf("  Total : %d client(s).\n\n", tdc->nb);
}
