/* ============================================================
   LOOKSTORE v1.0 — commande.c
   Gestion des commandes :
   - Persistance binaire avec fwrite/fread
   - Passer une commande (avec pointeur vers Produit)
   - Annuler une commande (si statut = "en attente")
   - Affichage des commandes client et admin
   ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "commande.h"
#include "produit.h"
#include "utils.h"

/* ============================================================
   SECTION 1 : PERSISTANCE
   Attention : on ne peut pas sauvegarder un pointeur brut
   dans un fichier (l'adresse mémoire change à chaque exécution).
   On sauvegarde donc l'ID du produit, et on reconstruit
   le pointeur au chargement en cherchant le produit par son ID.
   ============================================================ */

/* ------------------------------------------------------------
   charger_commandes : lit commandes.dat et reconstruit les
   pointeurs vers les produits grâce aux IDs sauvegardés.
   ------------------------------------------------------------ */
void charger_commandes(TabDynCommande *tdc, TabDynProduit *tdp) {
    tdc->nb       = 0;
    tdc->capacite = 8;
    tdc->tab = (Commande **)malloc(tdc->capacite * sizeof(Commande *));

    FILE *f = fopen("data/commandes.dat", "rb");
    if (f == NULL) return; /* pas de fichier → tableau vide                   */

    int nb;
    fread(&nb, sizeof(int), 1, f);

    if (nb > tdc->capacite) {
        tdc->capacite = nb * FACTEUR_CROISSANCE;
        tdc->tab = (Commande **)realloc(tdc->tab, tdc->capacite * sizeof(Commande *));
    }

    for (int i = 0; i < nb; i++) {
        Commande *c = (Commande *)malloc(sizeof(Commande));

        /* lit tous les champs SAUF le pointeur */
        fread(&c->id,        sizeof(int),          1, f);
        fread(&c->id_client, sizeof(int),          1, f);
        int id_produit;
        fread(&id_produit,   sizeof(int),          1, f); /* lit l'ID du produit */
        fread(&c->quantite,  sizeof(int),          1, f);
        fread(c->statut,     sizeof(char), MAX_STATUT, f);
        fread(c->date,       sizeof(char), MAX_DATE,   f);

        /* reconstruit le pointeur en cherchant le produit par son ID         */
        c->produit = rechercher_produit_par_id(tdp, id_produit);

        tdc->tab[tdc->nb] = c;
        tdc->nb++;
    }
    fclose(f);
}

/* ------------------------------------------------------------
   sauvegarder_commandes : écrit les commandes en binaire.
   On sauvegarde l'ID du produit à la place du pointeur.
   ------------------------------------------------------------ */
void sauvegarder_commandes(TabDynCommande *tdc) {
    FILE *f = fopen("data/commandes.dat", "wb");
    if (f == NULL) {
        printf("ERREUR : impossible d'ecrire dans data/commandes.dat\n");
        return;
    }

    fwrite(&tdc->nb, sizeof(int), 1, f); /* nombre de commandes               */

    for (int i = 0; i < tdc->nb; i++) {
        Commande *c = tdc->tab[i];
        /* on sauvegarde l'ID du produit, pas le pointeur (invalide hors mémoire) */
        int id_produit = (c->produit != NULL) ? c->produit->id : -1;

        fwrite(&c->id,        sizeof(int),          1, f);
        fwrite(&c->id_client, sizeof(int),          1, f);
        fwrite(&id_produit,   sizeof(int),          1, f);
        fwrite(&c->quantite,  sizeof(int),          1, f);
        fwrite(c->statut,     sizeof(char), MAX_STATUT, f);
        fwrite(c->date,       sizeof(char), MAX_DATE,   f);
    }
    fclose(f);
}

/* ============================================================
   SECTION 2 : OPÉRATIONS
   ============================================================ */

/* ------------------------------------------------------------
   passer_commande : le client choisit un produit et une quantité.
   On vérifie le stock, on crée la commande avec un POINTEUR
   vers le produit, et on décrémente le stock.
   Retourne l'id de la commande ou -1 si erreur.
   ------------------------------------------------------------ */
int passer_commande(TabDynCommande *tdc, TabDynProduit *tdp, int id_client) {
    printf("\n--- PASSER UNE COMMANDE ---\n");

    /* affiche le catalogue pour que le client puisse choisir */
    afficher_catalogue(tdp);

    printf("ID du produit a commander : ");
    int id_prod = lire_entier();

    /* cherche le produit par son ID dans le tableau dynamique                 */
    Produit *p = rechercher_produit_par_id(tdp, id_prod);
    if (p == NULL) {
        printf("ERREUR : produit ID %d non trouve.\n", id_prod);
        return -1;
    }

    printf("Quantite souhaitee (stock disponible : %d) : ", p->quantite);
    int qte = lire_entier();

    if (qte <= 0) {
        printf("ERREUR : quantite invalide.\n");
        return -1;
    }
    if (qte > p->quantite) {
        printf("ERREUR : stock insuffisant. Disponible : %d\n", p->quantite);
        return -1;
    }

    /* crée la commande */
    Commande *c = (Commande *)malloc(sizeof(Commande));
    if (c == NULL) {
        printf("ERREUR : memoire insuffisante.\n");
        return -1;
    }

    /* calcule l'id : max existant + 1 */
    int max_id = 0;
    for (int i = 0; i < tdc->nb; i++) {
        if (tdc->tab[i]->id > max_id) max_id = tdc->tab[i]->id;
    }
    c->id        = max_id + 1;
    c->id_client = id_client;
    c->produit   = p;           /* POINTEUR vers le produit — relation 1-N    */
    c->quantite  = qte;
    strcpy(c->statut, "en attente");
    date_du_jour(c->date);

    /* décrémente le stock du produit */
    p->quantite -= qte;

    /* redimensionnement du tableau de commandes si nécessaire */
    if (tdc->nb >= tdc->capacite) {
        tdc->capacite *= FACTEUR_CROISSANCE;
        tdc->tab = (Commande **)realloc(tdc->tab, tdc->capacite * sizeof(Commande *));
    }
    tdc->tab[tdc->nb] = c;
    tdc->nb++;

    /* sauvegarde les deux fichiers modifiés */
    sauvegarder_commandes(tdc);
    sauvegarder_produits(tdp);

    printf("Commande #%d passee avec succes !\n", c->id);
    printf("  Produit  : %s\n", p->nom);
    printf("  Quantite : %d\n", qte);
    printf("  Statut   : en attente\n");
    printf("  Date     : %s\n", c->date);
    printf("  Total    : %.0f FCFA\n", p->prix * qte);
    return c->id;
}

/* ------------------------------------------------------------
   annuler_commande : le client peut annuler une commande
   UNIQUEMENT si son statut est encore "en attente".
   On remet la quantité dans le stock du produit.
   ------------------------------------------------------------ */
int annuler_commande(TabDynCommande *tdc, TabDynProduit *tdp, int id_client) {
    printf("\n--- ANNULER UNE COMMANDE ---\n");
    afficher_mes_commandes(tdc, id_client);

    printf("ID de la commande a annuler : ");
    int id_cmd = lire_entier();

    for (int i = 0; i < tdc->nb; i++) {
        if (tdc->tab[i]->id == id_cmd && tdc->tab[i]->id_client == id_client) {
            /* vérifie que la commande appartient bien à ce client */
            if (strcmp(tdc->tab[i]->statut, "en attente") != 0) {
                printf("ERREUR : impossible d'annuler une commande deja '%s'.\n",
                       tdc->tab[i]->statut);
                return 0;
            }

            /* remet la quantité dans le stock */
            if (tdc->tab[i]->produit != NULL) {
                tdc->tab[i]->produit->quantite += tdc->tab[i]->quantite;
                sauvegarder_produits(tdp); /* sauvegarde le stock mis à jour   */
            }

            /* supprime la commande du tableau (décalage) */
            free(tdc->tab[i]);
            for (int j = i; j < tdc->nb - 1; j++) {
                tdc->tab[j] = tdc->tab[j + 1];
            }
            tdc->nb--;
            tdc->tab[tdc->nb] = NULL;

            sauvegarder_commandes(tdc);
            printf("Commande #%d annulee. Stock remis a jour.\n", id_cmd);
            return 1;
        }
    }
    printf("ERREUR : commande #%d non trouvee ou ne vous appartient pas.\n", id_cmd);
    return 0;
}

/* ------------------------------------------------------------
   afficher_mes_commandes : affiche uniquement les commandes
   du client connecté (filtrage par id_client).
   ------------------------------------------------------------ */
void afficher_mes_commandes(TabDynCommande *tdc, int id_client) {
    printf("\n========== MES COMMANDES ==========\n");
    int compte = 0;
    for (int i = 0; i < tdc->nb; i++) {
        if (tdc->tab[i]->id_client == id_client) {
            Commande *c = tdc->tab[i];
            printf("  Commande #%d | Produit: %-20s | Qte: %d | Statut: %-12s | Date: %s\n",
                   c->id,
                   (c->produit != NULL) ? c->produit->nom : "Inconnu",
                   c->quantite,
                   c->statut,
                   c->date);
            compte++;
        }
    }
    if (compte == 0) printf("  Aucune commande pour le moment.\n");
    printf("====================================\n");
    printf("  %d commande(s) au total.\n\n", compte);
}

/* ------------------------------------------------------------
   afficher_toutes_commandes : affiche toutes les commandes
   de tous les clients (vue admin uniquement).
   ------------------------------------------------------------ */
void afficher_toutes_commandes(TabDynCommande *tdc) {
    printf("\n========== TOUTES LES COMMANDES ==========\n");
    if (tdc->nb == 0) {
        printf("  Aucune commande enregistree.\n");
    }
    for (int i = 0; i < tdc->nb; i++) {
        Commande *c = tdc->tab[i];
        printf("  #%d | Client ID: %d | Produit: %-20s | Qte: %d | Statut: %-12s | Date: %s\n",
               c->id,
               c->id_client,
               (c->produit != NULL) ? c->produit->nom : "Inconnu",
               c->quantite,
               c->statut,
               c->date);
    }
    printf("==========================================\n");
    printf("  Total : %d commande(s).\n\n", tdc->nb);
}
