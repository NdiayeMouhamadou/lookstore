/* ============================================================
   LOOKSTORE v1.0 — auth.c
   Gestion de l'inscription, connexion, et persistance
   des clients (tableau dynamique) et admins (tableau statique).
   ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "auth.h"
#include "utils.h"

/* ============================================================
   SECTION 1 : PERSISTANCE — Lecture/écriture des fichiers .dat
   On utilise fwrite/fread pour écrire en BINAIRE (exigence prof).
   ============================================================ */

/* ------------------------------------------------------------
   charger_clients : lit clients.dat et remplit le tableau dynamique
   Si le fichier n'existe pas, le tableau reste vide → pas d'erreur.
   ------------------------------------------------------------ */
void charger_clients(TabDynClient *tdc) {
    FILE *f = fopen("data/clients.dat", "rb"); /* "rb" = lecture binaire       */
    if (f == NULL) {
        /* le fichier n'existe pas encore → tableau vide, c'est normal         */
        tdc->nb       = 0;
        tdc->capacite = 4;   /* capacité initiale : 4 places                  */
        tdc->tab = (Client **)malloc(tdc->capacite * sizeof(Client *));
        return;
    }

    /* lit d'abord le nombre de clients stockés dans le fichier               */
    int nb;
    fread(&nb, sizeof(int), 1, f);

    /* alloue le tableau dynamique avec la bonne capacité                      */
    tdc->nb       = 0;
    tdc->capacite = nb + 4;  /* un peu plus grand pour éviter un realloc immédiat */
    tdc->tab = (Client **)malloc(tdc->capacite * sizeof(Client *));

    /* lit chaque client un par un et l'alloue en mémoire                     */
    for (int i = 0; i < nb; i++) {
        Client *c = (Client *)malloc(sizeof(Client)); /* alloue 1 client       */
        fread(c, sizeof(Client), 1, f);               /* lit ses données       */
        tdc->tab[tdc->nb] = c;                        /* ajoute au tableau     */
        tdc->nb++;
    }
    fclose(f);
}

/* ------------------------------------------------------------
   sauvegarder_clients : écrit tous les clients dans clients.dat
   ------------------------------------------------------------ */
void sauvegarder_clients(TabDynClient *tdc) {
    FILE *f = fopen("data/clients.dat", "wb"); /* "wb" = écriture binaire      */
    if (f == NULL) {
        printf("ERREUR : impossible d'ouvrir data/clients.dat\n");
        return;
    }
    /* écrit d'abord le nombre de clients (pour savoir combien lire au prochain chargement) */
    fwrite(&tdc->nb, sizeof(int), 1, f);
    /* écrit chaque client */
    for (int i = 0; i < tdc->nb; i++) {
        fwrite(tdc->tab[i], sizeof(Client), 1, f);
    }
    fclose(f);
}

/* ------------------------------------------------------------
   charger_admins : lit admins.dat et remplit le tableau statique
   ------------------------------------------------------------ */
void charger_admins(TabStatAdmin *tsa) {
    tsa->nb = 0; /* initialise le compteur à 0                                */
    FILE *f = fopen("data/admins.dat", "rb");
    if (f == NULL) {
        return; /* pas de fichier → tableau vide, normal                       */
    }
    int nb;
    fread(&nb, sizeof(int), 1, f);
    /* ne dépasse jamais MAX_ADMINS (tableau statique de taille fixe)          */
    if (nb > MAX_ADMINS) nb = MAX_ADMINS;
    for (int i = 0; i < nb; i++) {
        fread(&tsa->tab[i], sizeof(Admin), 1, f);
        tsa->nb++;
    }
    fclose(f);
}

/* ------------------------------------------------------------
   sauvegarder_admins : écrit tous les admins dans admins.dat
   ------------------------------------------------------------ */
void sauvegarder_admins(TabStatAdmin *tsa) {
    FILE *f = fopen("data/admins.dat", "wb");
    if (f == NULL) {
        printf("ERREUR : impossible d'ouvrir data/admins.dat\n");
        return;
    }
    fwrite(&tsa->nb, sizeof(int), 1, f);
    for (int i = 0; i < tsa->nb; i++) {
        fwrite(&tsa->tab[i], sizeof(Admin), 1, f);
    }
    fclose(f);
}

/* ============================================================
   SECTION 2 : UTILITAIRES — Vérification d'unicité des emails
   ============================================================ */

/* ------------------------------------------------------------
   email_client_existe : retourne 1 si l'email est déjà utilisé
   par un client, 0 sinon.
   ------------------------------------------------------------ */
int email_client_existe(TabDynClient *tdc, char *email) {
    for (int i = 0; i < tdc->nb; i++) {
        /* strcmp compare deux chaînes : retourne 0 si elles sont identiques   */
        if (strcmp(tdc->tab[i]->email, email) == 0) {
            return 1; /* email trouvé → il existe déjà                         */
        }
    }
    return 0; /* email non trouvé → disponible                                 */
}

/* ------------------------------------------------------------
   email_admin_existe : retourne 1 si l'email est déjà utilisé
   par un admin, 0 sinon.
   ------------------------------------------------------------ */
int email_admin_existe(TabStatAdmin *tsa, char *email) {
    for (int i = 0; i < tsa->nb; i++) {
        if (strcmp(tsa->tab[i].email, email) == 0) {
            return 1;
        }
    }
    return 0;
}

/* ============================================================
   SECTION 3 : INSCRIPTION
   ============================================================ */

/* ------------------------------------------------------------
   inscrire_client : demande les infos, vérifie l'email,
   ajoute le client dans le tableau dynamique.
   Retourne l'id du nouveau client, ou -1 en cas d'erreur.
   ------------------------------------------------------------ */
int inscrire_client(TabDynClient *tdc) {
    Client *c = (Client *)malloc(sizeof(Client)); /* alloue un nouveau client  */
    if (c == NULL) {
        printf("ERREUR : memoire insuffisante.\n");
        return -1;
    }

    printf("\n--- INSCRIPTION CLIENT ---\n");

    /* lecture du nom */
    printf("Nom complet : ");
    lire_chaine(c->nom, MAX_NOM);

    /* lecture et vérification de l'email */
    printf("Email       : ");
    lire_chaine(c->email, MAX_EMAIL);
    if (email_client_existe(tdc, c->email)) {
        printf("ERREUR : cet email est deja utilise. Inscrivez-vous avec un autre email.\n");
        free(c); /* libère la mémoire allouée inutilement                      */
        return -1;
    }

    /* lecture du mot de passe et calcul du hash */
    char mdp[50];
    printf("Mot de passe (min 6 caracteres) : ");
    lire_chaine(mdp, 50);
    if ((int)strlen(mdp) < 6) {
        printf("ERREUR : mot de passe trop court (minimum 6 caracteres).\n");
        free(c);
        return -1;
    }
    c->mdp_hash   = hash_mdp(mdp); /* stocke le hash, jamais le mot de passe en clair */
    c->tentatives = 0;             /* 0 tentative échouée au départ             */
    c->bloque     = 0;             /* compte actif au départ                    */

    /* attribution d'un id unique : nb actuel + 1                              */
    c->id = tdc->nb + 1;

    /* --- REDIMENSIONNEMENT DU TABLEAU DYNAMIQUE ---
       Si le tableau est plein, on double sa capacité avec realloc().
       C'est le principe du tableau dynamique à facteur de croissance 2.       */
    if (tdc->nb >= tdc->capacite) {
        tdc->capacite *= FACTEUR_CROISSANCE; /* double la capacité             */
        tdc->tab = (Client **)realloc(tdc->tab, tdc->capacite * sizeof(Client *));
        if (tdc->tab == NULL) {
            printf("ERREUR : realloc a echoue.\n");
            free(c);
            return -1;
        }
    }

    /* ajoute le nouveau client à la fin du tableau */
    tdc->tab[tdc->nb] = c;
    int idx = tdc->nb; /* mémorise l'index AVANT d'incrémenter */
    tdc->nb++;

    /* sauvegarde immédiate dans le fichier */
    sauvegarder_clients(tdc);

    printf("Inscription reussie ! Bienvenue %s !\n", c->nom);
    return idx; /* retourne l'index pour accéder directement au menu */
}

/* ------------------------------------------------------------
   inscrire_admin : demande les infos + le code secret,
   ajoute l'admin dans le tableau statique.
   Retourne l'id du nouvel admin, ou -1 en cas d'erreur.
   ------------------------------------------------------------ */
int inscrire_admin(TabStatAdmin *tsa) {
    /* vérification que le tableau statique n'est pas plein */
    if (tsa->nb >= MAX_ADMINS) {
        printf("ERREUR : nombre maximum d'admins atteint (%d).\n", MAX_ADMINS);
        return -1;
    }

    printf("\n--- INSCRIPTION ADMIN ---\n");

    Admin a; /* on crée un admin sur la pile (tableau statique → pas de malloc) */

    /* lecture du code secret */
    char code[20];
    printf("Code d'acces admin : ");
    lire_chaine(code, 20);
    if (strcmp(code, CODE_ADMIN) != 0) {
        printf("ERREUR : code incorrect. Acces refuse.\n");
        return -1;
    }

    /* lecture du nom */
    printf("Nom complet : ");
    lire_chaine(a.nom, MAX_NOM);

    /* lecture et vérification de l'email */
    printf("Email       : ");
    lire_chaine(a.email, MAX_EMAIL);
    if (email_admin_existe(tsa, a.email)) {
        printf("ERREUR : cet email admin est deja utilise.\n");
        return -1;
    }

    /* lecture du mot de passe */
    char mdp[50];
    printf("Mot de passe (min 6 caracteres) : ");
    lire_chaine(mdp, 50);
    if ((int)strlen(mdp) < 6) {
        printf("ERREUR : mot de passe trop court.\n");
        return -1;
    }
    a.mdp_hash   = hash_mdp(mdp);
    a.tentatives = 0;
    a.bloque     = 0;
    a.id         = tsa->nb + 1;

    /* ajout dans le tableau statique (simple affectation par indice)          */
    tsa->tab[tsa->nb] = a;
    int idx = tsa->nb; /* mémorise l'index AVANT d'incrémenter */
    tsa->nb++;

    /* sauvegarde */
    sauvegarder_admins(tsa);

    printf("Inscription admin reussie ! Bienvenue %s !\n", a.nom);
    return idx; /* retourne l'index pour accéder directement au menu */
}

/* ============================================================
   SECTION 4 : CONNEXION
   ============================================================ */

/* ------------------------------------------------------------
   connecter_client : vérifie email + hash du mot de passe.
   Gère le blocage après 3 tentatives.
   Retourne l'index du client dans le tableau, ou -1 si échec.
   ------------------------------------------------------------ */
int connecter_client(TabDynClient *tdc) {
    printf("\n--- CONNEXION CLIENT ---\n");
    char email[MAX_EMAIL];
    char mdp[50];

    printf("Email       : ");
    lire_chaine(email, MAX_EMAIL);
    printf("Mot de passe: ");
    lire_chaine(mdp, 50);

    unsigned int h = hash_mdp(mdp); /* calcule le hash du mot de passe saisi   */

    /* parcourt tout le tableau pour trouver l'email correspondant             */
    for (int i = 0; i < tdc->nb; i++) {
        if (strcmp(tdc->tab[i]->email, email) == 0) {
            /* email trouvé → vérifie si le compte est bloqué                  */
            if (tdc->tab[i]->bloque) {
                printf("ERREUR : compte bloque apres %d tentatives. Contactez l'administrateur.\n",
                       MAX_TENTATIVES);
                return -1;
            }
            /* vérifie le hash du mot de passe */
            if (tdc->tab[i]->mdp_hash == h) {
                /* mot de passe correct → réinitialise les tentatives          */
                tdc->tab[i]->tentatives = 0;
                sauvegarder_clients(tdc);
                printf("Connexion reussie ! Bienvenue %s !\n", tdc->tab[i]->nom);
                return i; /* retourne l'index du client dans le tableau        */
            } else {
                /* mauvais mot de passe → incrémente le compteur de tentatives */
                tdc->tab[i]->tentatives++;
                if (tdc->tab[i]->tentatives >= MAX_TENTATIVES) {
                    tdc->tab[i]->bloque = 1; /* bloque le compte               */
                    printf("ERREUR : trop de tentatives. Compte bloque.\n");
                } else {
                    printf("ERREUR : mot de passe incorrect. (%d/%d tentatives)\n",
                           tdc->tab[i]->tentatives, MAX_TENTATIVES);
                }
                sauvegarder_clients(tdc);
                return -1;
            }
        }
    }
    /* email non trouvé dans la liste */
    printf("ERREUR : email non trouve. Veuillez vous inscrire d'abord.\n");
    return -1;
}

/* ------------------------------------------------------------
   connecter_admin : même logique mais pour les admins
   (tableau statique → accès direct par indice).
   ------------------------------------------------------------ */
int connecter_admin(TabStatAdmin *tsa) {
    printf("\n--- CONNEXION ADMIN ---\n");
    char email[MAX_EMAIL];
    char mdp[50];

    printf("Email       : ");
    lire_chaine(email, MAX_EMAIL);
    printf("Mot de passe: ");
    lire_chaine(mdp, 50);

    unsigned int h = hash_mdp(mdp);

    for (int i = 0; i < tsa->nb; i++) {
        if (strcmp(tsa->tab[i].email, email) == 0) {
            if (tsa->tab[i].bloque) {
                printf("ERREUR : compte admin bloque.\n");
                return -1;
            }
            if (tsa->tab[i].mdp_hash == h) {
                tsa->tab[i].tentatives = 0;
                sauvegarder_admins(tsa);
                printf("Connexion admin reussie ! Bienvenue %s !\n", tsa->tab[i].nom);
                return i;
            } else {
                tsa->tab[i].tentatives++;
                if (tsa->tab[i].tentatives >= MAX_TENTATIVES) {
                    tsa->tab[i].bloque = 1;
                    printf("ERREUR : trop de tentatives. Compte admin bloque.\n");
                } else {
                    printf("ERREUR : mot de passe incorrect. (%d/%d tentatives)\n",
                           tsa->tab[i].tentatives, MAX_TENTATIVES);
                }
                sauvegarder_admins(tsa);
                return -1;
            }
        }
    }
    printf("ERREUR : email admin non trouve.\n");
    return -1;
}
