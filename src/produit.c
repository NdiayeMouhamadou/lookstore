/* ============================================================
   LOOKSTORE v1.0 — produit.c
   Gestion complète des produits :
   - Persistance (fwrite/fread binaire)
   - CRUD (ajout, modification, suppression, recherche)
   - Tri par insertion (prix) et tri rapide (nom)
   - Affichage catalogue
   ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "produit.h"
#include "utils.h"

/* ============================================================
   SECTION 1 : PERSISTANCE
   ============================================================ */

/* ------------------------------------------------------------
   charger_produits : lit produits.dat et remplit le tableau dynamique.
   Si le fichier est vide ou inexistant → charge les données démo.
   ------------------------------------------------------------ */
void charger_produits(TabDynProduit *tdp) {
    FILE *f = fopen("data/produits.dat", "rb");

    /* initialisation du tableau dynamique */
    tdp->nb       = 0;
    tdp->capacite = 8;
    tdp->tab = (Produit **)malloc(tdp->capacite * sizeof(Produit *));

    if (f == NULL) {
        /* fichier inexistant → on charge les produits de démo               */
        charger_donnees_demo(tdp);
        return;
    }

    int nb;
    fread(&nb, sizeof(int), 1, f);

    if (nb == 0) {
        fclose(f);
        charger_donnees_demo(tdp); /* fichier vide → données démo            */
        return;
    }

    /* redimensionne si nécessaire */
    if (nb > tdp->capacite) {
        tdp->capacite = nb * FACTEUR_CROISSANCE;
        tdp->tab = (Produit **)realloc(tdp->tab, tdp->capacite * sizeof(Produit *));
    }

    for (int i = 0; i < nb; i++) {
        Produit *p = (Produit *)malloc(sizeof(Produit)); /* alloue 1 produit  */
        fread(p, sizeof(Produit), 1, f);                  /* lit depuis fichier*/
        tdp->tab[tdp->nb] = p;
        tdp->nb++;
    }
    fclose(f);
}

/* ------------------------------------------------------------
   sauvegarder_produits : écrit tous les produits en binaire
   ------------------------------------------------------------ */
void sauvegarder_produits(TabDynProduit *tdp) {
    FILE *f = fopen("data/produits.dat", "wb");
    if (f == NULL) {
        printf("ERREUR : impossible d'ecrire dans data/produits.dat\n");
        return;
    }
    fwrite(&tdp->nb, sizeof(int), 1, f);          /* écrit le nombre de produits */
    for (int i = 0; i < tdp->nb; i++) {
        fwrite(tdp->tab[i], sizeof(Produit), 1, f); /* écrit chaque produit      */
    }
    fclose(f);
}

/* ------------------------------------------------------------
   charger_donnees_demo : injecte 5 produits exemples
   pour pouvoir tester l'application sans rien saisir.
   ------------------------------------------------------------ */
void charger_donnees_demo(TabDynProduit *tdp) {
    /* tableau de données de démo définies en dur */
    const char *noms[]        = {"Nike Air Max", "Robe Wax", "Sac Cuir Noir",
                                  "Bracelet Or", "Sandales Tresse"};
    const char *descs[]       = {"Chaussure de sport confortable",
                                  "Robe en tissu wax coloré",
                                  "Sac à main en cuir véritable",
                                  "Bracelet en or 18 carats",
                                  "Sandales tressées légères"};
    float       prix[]        = {45000.0f, 12000.0f, 35000.0f, 28000.0f, 8500.0f};
    int         quantites[]   = {10, 25, 5, 8, 30};
    const char *categories[]  = {"Chaussure", "Vetement", "Sac", "Bijou", "Chaussure"};

    for (int i = 0; i < 5; i++) {
        Produit *p = (Produit *)malloc(sizeof(Produit));
        p->id = i + 1;
        strcpy(p->nom,        noms[i]);
        strcpy(p->description,descs[i]);
        p->prix     = prix[i];
        p->quantite = quantites[i];
        strcpy(p->categorie,  categories[i]);
        date_du_jour(p->date_ajout); /* date d'aujourd'hui                    */

        /* redimensionne si besoin */
        if (tdp->nb >= tdp->capacite) {
            tdp->capacite *= FACTEUR_CROISSANCE;
            tdp->tab = (Produit **)realloc(tdp->tab, tdp->capacite * sizeof(Produit *));
        }
        tdp->tab[tdp->nb] = p;
        tdp->nb++;
    }
    sauvegarder_produits(tdp); /* sauvegarde les données démo dans le fichier */
    printf("[INFO] Donnees de demo chargees (%d produits).\n", tdp->nb);
}

/* ============================================================
   SECTION 2 : AFFICHAGE
   ============================================================ */

/* ------------------------------------------------------------
   afficher_produit : affiche les détails d'un seul produit
   ------------------------------------------------------------ */
void afficher_produit(Produit *p) {
    printf("  [%d] %-25s | %-12s | %8.0f FCFA | Stock: %d\n",
           p->id, p->nom, p->categorie, p->prix, p->quantite);
}

/* ------------------------------------------------------------
   afficher_catalogue : affiche tous les produits disponibles
   (stock > 0 uniquement — pas la peine d'afficher ce qu'on ne peut pas acheter)
   ------------------------------------------------------------ */
void afficher_catalogue(TabDynProduit *tdp) {
    printf("\n========== CATALOGUE LOOKSTORE ==========\n");
    printf("  ID  %-25s | %-12s | %8s | Stock\n", "NOM", "CATEGORIE", "PRIX");
    printf("-----------------------------------------\n");

    int compte = 0; /* compteur pour détecter si le catalogue est vide        */
    for (int i = 0; i < tdp->nb; i++) {
        if (tdp->tab[i]->quantite > 0) { /* affiche seulement si en stock     */
            afficher_produit(tdp->tab[i]);
            compte++;
        }
    }
    if (compte == 0) {
        printf("  Le catalogue est vide pour le moment.\n");
    }
    printf("=========================================\n");
    printf("  %d produit(s) disponible(s).\n\n", compte);
}

/* ============================================================
   SECTION 3 : RECHERCHE
   ============================================================ */

/* ------------------------------------------------------------
   rechercher_produit_par_id : retourne le pointeur vers le
   produit dont l'id correspond, ou NULL si non trouvé.
   Complexité : O(n) — on parcourt tout le tableau.
   ------------------------------------------------------------ */
Produit *rechercher_produit_par_id(TabDynProduit *tdp, int id) {
    for (int i = 0; i < tdp->nb; i++) {
        if (tdp->tab[i]->id == id) {
            return tdp->tab[i]; /* trouvé → retourne le pointeur             */
        }
    }
    return NULL; /* non trouvé                                                */
}

/* ------------------------------------------------------------
   rechercher_produit : recherche interactive par nom OU catégorie
   - Par nom : on vérifie si le nom COMMENCE par le préfixe saisi
   - Par catégorie : on compare directement la catégorie
   ------------------------------------------------------------ */
void rechercher_produit(TabDynProduit *tdp) {
    printf("\n--- RECHERCHER UN PRODUIT ---\n");
    printf("[1] Par nom\n");
    printf("[2] Par categorie\n");
    printf("Votre choix : ");
    int choix = lire_entier();

    int trouve = 0; /* compteur de résultats                                  */

    if (choix == 1) {
        /* --- Recherche par préfixe de nom --- */
        char prefixe[MAX_NOM];
        printf("Entrez le debut du nom : ");
        lire_chaine(prefixe, MAX_NOM);
        int len = strlen(prefixe); /* longueur du préfixe saisi               */

        printf("\n--- Resultats pour \"%s\" ---\n", prefixe);
        for (int i = 0; i < tdp->nb; i++) {
            /* strncmp compare les len premiers caractères */
            if (strncmp(tdp->tab[i]->nom, prefixe, len) == 0) {
                afficher_produit(tdp->tab[i]);
                trouve++;
            }
        }

    } else if (choix == 2) {
        /* --- Recherche par catégorie exacte --- */
        printf("Categories disponibles : Vetement / Chaussure / Accessoire / Sac / Bijou\n");
        char cat[MAX_CATEGORIE];
        printf("Entrez la categorie : ");
        lire_chaine(cat, MAX_CATEGORIE);

        printf("\n--- Resultats pour categorie \"%s\" ---\n", cat);
        for (int i = 0; i < tdp->nb; i++) {
            if (strcmp(tdp->tab[i]->categorie, cat) == 0) {
                afficher_produit(tdp->tab[i]);
                trouve++;
            }
        }
    } else {
        printf("Choix invalide.\n");
        return;
    }

    if (trouve == 0) {
        printf("Aucun produit trouve.\n");
    } else {
        printf("%d produit(s) trouve(s).\n", trouve);
    }
}

/* ============================================================
   SECTION 4 : CRUD — Ajout, Modification, Suppression
   ============================================================ */

/* ------------------------------------------------------------
   ajouter_produit : saisie interactive d'un nouveau produit
   par l'administrateur. Retourne l'id ou -1 si erreur.
   ------------------------------------------------------------ */
int ajouter_produit(TabDynProduit *tdp) {
    Produit *p = (Produit *)malloc(sizeof(Produit));
    if (p == NULL) {
        printf("ERREUR : memoire insuffisante.\n");
        return -1;
    }

    printf("\n--- AJOUTER UN PRODUIT ---\n");

    printf("Nom du produit      : ");
    lire_chaine(p->nom, MAX_NOM);

    printf("Description         : ");
    lire_chaine(p->description, MAX_DESC);

    printf("Prix (FCFA)         : ");
    p->prix = lire_flottant();

    printf("Quantite en stock   : ");
    p->quantite = lire_entier();

    printf("Categorie (Vetement/Chaussure/Accessoire/Sac/Bijou) : ");
    lire_chaine(p->categorie, MAX_CATEGORIE);

    date_du_jour(p->date_ajout); /* date d'ajout = aujourd'hui                */

    /* l'id = le plus grand id existant + 1 */
    int max_id = 0;
    for (int i = 0; i < tdp->nb; i++) {
        if (tdp->tab[i]->id > max_id) max_id = tdp->tab[i]->id;
    }
    p->id = max_id + 1;

    /* redimensionnement si tableau plein */
    if (tdp->nb >= tdp->capacite) {
        tdp->capacite *= FACTEUR_CROISSANCE; /* on double la capacité          */
        tdp->tab = (Produit **)realloc(tdp->tab, tdp->capacite * sizeof(Produit *));
        if (tdp->tab == NULL) {
            printf("ERREUR : realloc a echoue.\n");
            free(p);
            return -1;
        }
    }

    tdp->tab[tdp->nb] = p;
    tdp->nb++;
    sauvegarder_produits(tdp);

    printf("Produit '%s' ajoute avec succes (ID: %d).\n", p->nom, p->id);
    return p->id;
}

/* ------------------------------------------------------------
   modifier_produit : l'admin choisit un produit par ID
   puis modifie les champs souhaités.
   Retourne 1 si ok, 0 si produit non trouvé.
   ------------------------------------------------------------ */
int modifier_produit(TabDynProduit *tdp) {
    printf("\n--- MODIFIER UN PRODUIT ---\n");
    afficher_catalogue(tdp);
    printf("ID du produit a modifier : ");
    int id = lire_entier();

    Produit *p = rechercher_produit_par_id(tdp, id);
    if (p == NULL) {
        printf("ERREUR : produit ID %d non trouve.\n", id);
        return 0;
    }

    printf("Produit trouve : %s\n", p->nom);
    printf("[1] Modifier le nom\n");
    printf("[2] Modifier le prix\n");
    printf("[3] Modifier la quantite en stock\n");
    printf("[4] Modifier la description\n");
    printf("Votre choix : ");
    int choix = lire_entier();

    switch (choix) {
        case 1:
            printf("Nouveau nom : ");
            lire_chaine(p->nom, MAX_NOM);
            break;
        case 2:
            printf("Nouveau prix (FCFA) : ");
            p->prix = lire_flottant();
            break;
        case 3:
            printf("Nouvelle quantite : ");
            p->quantite = lire_entier();
            break;
        case 4:
            printf("Nouvelle description : ");
            lire_chaine(p->description, MAX_DESC);
            break;
        default:
            printf("Choix invalide.\n");
            return 0;
    }

    sauvegarder_produits(tdp);
    printf("Produit modifie avec succes.\n");
    return 1;
}

/* ------------------------------------------------------------
   supprimer_produit : supprime un produit par son ID.
   On décale tous les éléments suivants d'une case vers la gauche
   pour combler le trou — c'est la suppression dans un tableau.
   Retourne 1 si ok, 0 si non trouvé.
   ------------------------------------------------------------ */
int supprimer_produit(TabDynProduit *tdp) {
    printf("\n--- SUPPRIMER UN PRODUIT ---\n");
    afficher_catalogue(tdp);
    printf("ID du produit a supprimer : ");
    int id = lire_entier();

    for (int i = 0; i < tdp->nb; i++) {
        if (tdp->tab[i]->id == id) {
            free(tdp->tab[i]); /* libère la mémoire du produit supprimé       */

            /* décalage : on remplace la case i par i+1, i+2... jusqu'à la fin */
            for (int j = i; j < tdp->nb - 1; j++) {
                tdp->tab[j] = tdp->tab[j + 1];
            }
            tdp->nb--;   /* le tableau a maintenant un élément de moins       */
            tdp->tab[tdp->nb] = NULL; /* sécurité : efface la dernière case   */

            sauvegarder_produits(tdp);
            printf("Produit ID %d supprime avec succes.\n", id);
            return 1;
        }
    }
    printf("ERREUR : produit ID %d non trouve.\n", id);
    return 0;
}

/* ============================================================
   SECTION 5 : TRI
   Deux algorithmes de tri obligatoires (exigence prof).
   ============================================================ */

/* ------------------------------------------------------------
   tri_insertion_prix : trie les produits par PRIX CROISSANT
   Algorithme : Tri par insertion
   Complexité : O(n²) pire cas, O(n) meilleur cas (déjà trié)
   Principe : on prend chaque élément et on l'insère
              à sa bonne place dans la partie déjà triée.
   ------------------------------------------------------------ */
void tri_insertion_prix(TabDynProduit *tdp) {
    for (int i = 1; i < tdp->nb; i++) {
        Produit *cle = tdp->tab[i]; /* on mémorise l'élément à insérer        */
        int j = i - 1;
        /* on décale vers la droite tant que les éléments sont plus grands     */
        while (j >= 0 && tdp->tab[j]->prix > cle->prix) {
            tdp->tab[j + 1] = tdp->tab[j]; /* décale d'une case vers la droite*/
            j--;
        }
        tdp->tab[j + 1] = cle; /* on place l'élément à sa bonne position      */
    }
    printf("Produits tries par prix croissant.\n");
}

/* ------------------------------------------------------------
   partitionner : fonction auxiliaire du tri rapide.
   Choisit un pivot (dernier élément), place les éléments
   plus petits à gauche et plus grands à droite.
   Retourne l'indice final du pivot.
   ------------------------------------------------------------ */
static int partitionner(TabDynProduit *tdp, int g, int d) {
    Produit *pivot = tdp->tab[d]; /* le pivot est le dernier élément           */
    int i = g - 1;                /* indice du plus petit élément              */

    for (int j = g; j < d; j++) {
        /* strcmp compare deux chaînes alphabétiquement */
        if (strcmp(tdp->tab[j]->nom, pivot->nom) <= 0) {
            i++;
            /* échange tab[i] et tab[j] */
            Produit *tmp = tdp->tab[i];
            tdp->tab[i]  = tdp->tab[j];
            tdp->tab[j]  = tmp;
        }
    }
    /* place le pivot à sa position finale */
    Produit *tmp   = tdp->tab[i + 1];
    tdp->tab[i + 1] = tdp->tab[d];
    tdp->tab[d]     = tmp;
    return i + 1;
}

/* ------------------------------------------------------------
   tri_rapide_nom : trie les produits par NOM ALPHABÉTIQUE
   Algorithme : Tri rapide (QuickSort)
   Complexité : O(n log n) cas moyen, O(n²) pire cas
   Principe : diviser pour régner — on choisit un pivot,
              on partitionne, on trie récursivement chaque partie.
   ------------------------------------------------------------ */
void tri_rapide_nom(TabDynProduit *tdp, int g, int d) {
    if (g < d) { /* condition d'arrêt : sous-tableau d'au moins 2 éléments    */
        int pivot = partitionner(tdp, g, d); /* trouve la position du pivot   */
        tri_rapide_nom(tdp, g, pivot - 1);   /* trie la partie gauche         */
        tri_rapide_nom(tdp, pivot + 1, d);   /* trie la partie droite         */
    }
}
