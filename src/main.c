/* ============================================================
   LOOKSTORE v1.0 — main.c
   Point d'entrée du programme.
   Gère l'écran d'accueil, les menus client et admin,
   et la navigation complète de la boutique.
   ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "structures.h"
#include "utils.h"
#include "auth.h"
#include "produit.h"
#include "commande.h"
#include "stats.h"

/* ============================================================
   SECTION 1 : MENU CLIENT
   Appelé après une connexion réussie d'un client.
   ============================================================ */

/* ------------------------------------------------------------
   menu_client : affiche et gère le menu du client connecté.
   Paramètre idx_client = index du client dans le tableau dynamique.
   ------------------------------------------------------------ */
void menu_client(TabDynClient *tdc, TabDynProduit *tdp, TabDynCommande *tdc_cmd,
                 int idx_client) {

    Client *client = tdc->tab[idx_client]; /* raccourci vers le client connecté */
    int choix;

    do {
        /* affichage du menu */
        printf("\n");
        afficher_separateur();
        printf("   MENU CLIENT — Bonjour %s !\n", client->nom);
        afficher_separateur();
        printf("  [1] Voir le catalogue\n");
        printf("  [2] Rechercher un produit\n");
        printf("  [3] Passer une commande\n");
        printf("  [4] Mes commandes\n");
        printf("  [5] Mon profil\n");
        printf("  [0] Deconnexion\n");
        afficher_separateur();
        printf("  Votre choix : ");
        choix = lire_entier();

        switch (choix) {
            case 1:
                /* affiche tous les produits avec stock > 0 */
                afficher_catalogue(tdp);
                pause_ecran();
                break;

            case 2:
                /* recherche par nom (préfixe) ou par catégorie */
                rechercher_produit(tdp);
                pause_ecran();
                break;

            case 3:
                /* passe une commande (vérifie stock, crée Commande avec pointeur) */
                passer_commande(tdc_cmd, tdp, client->id);
                pause_ecran();
                break;

            case 4:
                /* affiche les commandes du client + option d'annulation */
                afficher_mes_commandes(tdc_cmd, client->id);
                printf("  Voulez-vous annuler une commande ? [1=Oui / 0=Non] : ");
                int rep = lire_entier();
                if (rep == 1) {
                    annuler_commande(tdc_cmd, tdp, client->id);
                }
                pause_ecran();
                break;

            case 5:
                /* affichage en lecture seule du profil */
                printf("\n========== MON PROFIL ==========\n");
                printf("  ID    : %d\n",   client->id);
                printf("  Nom   : %s\n",   client->nom);
                printf("  Email : %s\n",   client->email);
                printf("  Statut: %s\n",   client->bloque ? "Bloque" : "Actif");
                printf("================================\n");
                pause_ecran();
                break;

            case 0:
                /* déconnexion propre */
                printf("Au revoir %s ! A bientot sur LookStore.\n", client->nom);
                break;

            default:
                printf("Choix invalide. Veuillez entrer un nombre entre 0 et 5.\n");
        }

    } while (choix != 0); /* on reste dans le menu jusqu'à [0] Déconnexion    */
}

/* ============================================================
   SECTION 2 : MENU GESTION PRODUITS (sous-menu admin)
   ============================================================ */
void menu_gestion_produits(TabDynProduit *tdp) {
    int choix;
    do {
        printf("\n--- GESTION DES PRODUITS ---\n");
        printf("  [1] Voir tous les produits\n");
        printf("  [2] Ajouter un produit\n");
        printf("  [3] Modifier un produit\n");
        printf("  [4] Supprimer un produit\n");
        printf("  [5] Trier par prix (tri insertion)\n");
        printf("  [6] Trier par nom  (tri rapide)\n");
        printf("  [0] Retour\n");
        printf("  Votre choix : ");
        choix = lire_entier();

        switch (choix) {
            case 1:
                afficher_catalogue(tdp);
                pause_ecran();
                break;
            case 2:
                ajouter_produit(tdp);
                pause_ecran();
                break;
            case 3:
                modifier_produit(tdp);
                pause_ecran();
                break;
            case 4:
                supprimer_produit(tdp);
                pause_ecran();
                break;
            case 5:
                tri_insertion_prix(tdp);
                afficher_catalogue(tdp);
                pause_ecran();
                break;
            case 6:
                tri_rapide_nom(tdp, 0, tdp->nb - 1);
                printf("Produits tries par nom alphabetique.\n");
                afficher_catalogue(tdp);
                pause_ecran();
                break;
            case 0:
                break;
            default:
                printf("Choix invalide.\n");
        }
    } while (choix != 0);
}

/* ============================================================
   SECTION 3 : MENU ADMIN
   Appelé après une connexion réussie d'un admin.
   ============================================================ */

void menu_admin(TabStatAdmin *tsa, int idx_admin,
                TabDynProduit *tdp, TabDynCommande *tdc_cmd,
                TabDynClient *tdc) {

    Admin *admin = &tsa->tab[idx_admin]; /* raccourci vers l'admin connecté   */
    int choix;

    do {
        printf("\n");
        afficher_separateur();
        printf("   MENU ADMIN — Bonjour %s !\n", admin->nom);
        afficher_separateur();
        printf("  [1] Dashboard\n");
        printf("  [2] Gerer les produits\n");
        printf("  [3] Voir toutes les commandes\n");
        printf("  [4] Gerer les clients\n");
        printf("  [5] Statistiques produits\n");
        printf("  [0] Deconnexion\n");
        afficher_separateur();
        printf("  Votre choix : ");
        choix = lire_entier();

        switch (choix) {
            case 1:
                /* dashboard : résumé des stats + commandes + produit phare   */
                afficher_dashboard(tdp, tdc_cmd);
                pause_ecran();
                break;

            case 2:
                /* sous-menu CRUD produits */
                menu_gestion_produits(tdp);
                break;

            case 3:
                /* toutes les commandes de tous les clients */
                afficher_toutes_commandes(tdc_cmd);
                pause_ecran();
                break;

            case 4:
                /* liste des clients inscrits */
                afficher_liste_clients(tdc);
                pause_ecran();
                break;

            case 5:
                /* statistiques détaillées sur les prix */
                printf("\n========== STATISTIQUES PRODUITS ==========\n");
                printf("  Nombre de produits : %d\n",      tdp->nb);
                printf("  Prix minimum       : %.0f FCFA\n", stats_min_prix(tdp));
                printf("  Prix maximum       : %.0f FCFA\n", stats_max_prix(tdp));
                printf("  Prix moyen         : %.0f FCFA\n", stats_moyenne_prix(tdp));
                printf("  Mediane des prix   : %.0f FCFA\n", stats_mediane_prix(tdp));
                printf("  Ecart-type         : %.0f FCFA\n", stats_ecart_type_prix(tdp));
                printf("==========================================\n");
                pause_ecran();
                break;

            case 0:
                printf("Au revoir %s ! Deconnexion admin.\n", admin->nom);
                break;

            default:
                printf("Choix invalide. Entrez un nombre entre 0 et 5.\n");
        }

    } while (choix != 0);
}

/* ============================================================
   SECTION 4 : MENU SE CONNECTER
   L'utilisateur choisit s'il est client ou admin.
   ============================================================ */
void menu_connexion(TabStatAdmin *tsa, TabDynClient *tdc,
                    TabDynProduit *tdp, TabDynCommande *tdc_cmd) {

    printf("\n--- SE CONNECTER ---\n");
    printf("  [1] Client\n");
    printf("  [2] Admin\n");
    printf("  [0] Retour\n");
    printf("  Votre choix : ");
    int choix = lire_entier();

    if (choix == 1) {
        /* connexion client → tableau dynamique                               */
        int idx = connecter_client(tdc);
        if (idx >= 0) {
            menu_client(tdc, tdp, tdc_cmd, idx);
        }
    } else if (choix == 2) {
        /* connexion admin → tableau statique                                 */
        int idx = connecter_admin(tsa);
        if (idx >= 0) {
            menu_admin(tsa, idx, tdp, tdc_cmd, tdc);
        }
    } else if (choix != 0) {
        printf("Choix invalide.\n");
    }
}

/* ============================================================
   SECTION 5 : MENU S'INSCRIRE
   Après inscription réussie → on lance directement le menu,
   pas besoin de se reconnecter.
   ============================================================ */
void menu_inscription(TabStatAdmin *tsa, TabDynClient *tdc,
                      TabDynProduit *tdp, TabDynCommande *tdc_cmd) {
    printf("\n--- S'INSCRIRE ---\n");
    printf("  [1] Client\n");
    printf("  [2] Admin (code requis)\n");
    printf("  [0] Retour\n");
    printf("  Votre choix : ");
    int choix = lire_entier();

    if (choix == 1) {
        /* inscription → retourne l'index si ok, -1 si erreur */
        int idx = inscrire_client(tdc);
        if (idx >= 0) {
            /* inscription réussie → on entre directement dans le menu client  */
            menu_client(tdc, tdp, tdc_cmd, idx);
        }
    } else if (choix == 2) {
        /* inscription admin → retourne l'index si ok */
        int idx = inscrire_admin(tsa);
        if (idx >= 0) {
            /* inscription réussie → on entre directement dans le menu admin   */
            menu_admin(tsa, idx, tdp, tdc_cmd, tdc);
        }
    } else if (choix != 0) {
        printf("Choix invalide.\n");
    }
}

/* ============================================================
   SECTION 6 : MAIN — Point d'entrée du programme
   ============================================================ */
int main(void) {

    /* --- Déclaration et initialisation des structures de données --- */

    /* Tableau STATIQUE d'admins (capacité fixe MAX_ADMINS = 50) */
    TabStatAdmin tsa;
    tsa.nb = 0;

    /* Tableau DYNAMIQUE de clients (grandit avec realloc) */
    TabDynClient tdc;
    tdc.nb       = 0;
    tdc.capacite = 4;
    tdc.tab = (Client **)malloc(tdc.capacite * sizeof(Client *));

    /* Tableau DYNAMIQUE de produits */
    TabDynProduit tdp;
    tdp.nb       = 0;
    tdp.capacite = 8;
    tdp.tab = (Produit **)malloc(tdp.capacite * sizeof(Produit *));

    /* Tableau DYNAMIQUE de commandes */
    TabDynCommande tdc_cmd;
    tdc_cmd.nb       = 0;
    tdc_cmd.capacite = 8;
    tdc_cmd.tab = (Commande **)malloc(tdc_cmd.capacite * sizeof(Commande *));

    /* --- Chargement des données depuis les fichiers .dat --- */
    charger_admins(&tsa);           /* admins.dat → tableau statique           */
    charger_clients(&tdc);          /* clients.dat → tableau dynamique         */
    charger_produits(&tdp);         /* produits.dat → tableau dyn. (+ démo si vide) */
    charger_commandes(&tdc_cmd, &tdp); /* commandes.dat → tableau dyn.         */

    /* --- Boucle principale : écran d'accueil --- */
    int choix;
    do {
        afficher_logo();
        printf("  [1] Se connecter\n");
        printf("  [2] S'inscrire\n");
        printf("  [0] Quitter\n");
        afficher_separateur();
        printf("  Votre choix : ");
        choix = lire_entier();

        switch (choix) {
            case 1:
                menu_connexion(&tsa, &tdc, &tdp, &tdc_cmd);
                break;
            case 2:
                menu_inscription(&tsa, &tdc, &tdp, &tdc_cmd);
                break;
            case 0:
                printf("\nMerci d'avoir utilise LookStore. A bientot !\n");
                break;
            default:
                printf("Choix invalide. Entrez 0, 1 ou 2.\n");
        }

    } while (choix != 0);

    /* --- Libération de toute la mémoire allouée dynamiquement --- */

    /* libère chaque client alloué avec malloc */
    for (int i = 0; i < tdc.nb; i++) free(tdc.tab[i]);
    free(tdc.tab); /* libère le tableau lui-même                              */

    /* libère chaque produit */
    for (int i = 0; i < tdp.nb; i++) free(tdp.tab[i]);
    free(tdp.tab);

    /* libère chaque commande */
    for (int i = 0; i < tdc_cmd.nb; i++) free(tdc_cmd.tab[i]);
    free(tdc_cmd.tab);

    /* NB : le tableau statique des admins (tsa) n'a pas besoin de free()
       car il est alloué sur la pile (pas avec malloc).                        */

    return 0;
}
