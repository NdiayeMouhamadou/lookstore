#ifndef STRUCTURES_H
#define STRUCTURES_H

/* ============================================================
   LOOKSTORE v1.0 — structures.h
   Définition de TOUS les types de données utilisés dans le projet.
   Ce fichier est inclus par tous les autres fichiers .c
   ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

/* ------------------------------------------------------------
   CONSTANTES GLOBALES
   ------------------------------------------------------------ */
#define MAX_ADMINS        50       /* capacité fixe du tableau statique d'admins   */
#define MAX_NOM           50       /* longueur max d'un nom                        */
#define MAX_EMAIL         50       /* longueur max d'un email                      */
#define MAX_DESC         100       /* longueur max d'une description produit       */
#define MAX_CATEGORIE     30       /* longueur max d'une catégorie                 */
#define MAX_STATUT        20       /* longueur max d'un statut de commande         */
#define MAX_DATE          11       /* format "JJ/MM/AAAA" + '\0' = 11 caractères  */
#define CODE_ADMIN  "look2026"     /* code secret pour s'inscrire comme admin      */
#define MAX_TENTATIVES     3       /* nb max de tentatives de connexion            */
#define FACTEUR_CROISSANCE 2       /* facteur de redimensionnement tableau dyn.    */

/* ------------------------------------------------------------
   STRUCT PRODUIT
   Représente un article en vente dans la boutique.
   C'est le type principal manipulé par les deux structures.
   ------------------------------------------------------------ */
typedef struct {
    int   id;                    /* identifiant unique du produit (clé primaire) */
    char  nom[MAX_NOM];          /* nom du produit ex: "Nike Air Max"            */
    char  description[MAX_DESC]; /* description courte du produit                */
    float prix;                  /* prix en FCFA (flottant obligatoire prof)     */
    int   quantite;              /* quantité disponible en stock                 */
    char  categorie[MAX_CATEGORIE]; /* Vetement / Chaussure / Accessoire / Sac / Bijou */
    char  date_ajout[MAX_DATE];  /* date d'ajout au catalogue "JJ/MM/AAAA"      */
} Produit;

/* ------------------------------------------------------------
   STRUCT CLIENT
   Représente un utilisateur inscrit comme client.
   Stocké dans un tableau dynamique (realloc).
   ------------------------------------------------------------ */
typedef struct {
    int          id;               /* identifiant unique du client               */
    char         nom[MAX_NOM];     /* nom complet du client                      */
    char         email[MAX_EMAIL]; /* email = clé unique de connexion            */
    unsigned int mdp_hash;         /* hash du mot de passe (somme ASCII)         */
    int          tentatives;       /* nb de tentatives de connexion échouées     */
    int          bloque;           /* 0 = compte actif, 1 = compte bloqué        */
} Client;

/* ------------------------------------------------------------
   STRUCT ADMIN
   Représente un administrateur de la boutique.
   Stocké dans un tableau STATIQUE (capacité fixe MAX_ADMINS).
   ------------------------------------------------------------ */
typedef struct {
    int          id;               /* identifiant unique de l'admin              */
    char         nom[MAX_NOM];     /* nom complet de l'admin                     */
    char         email[MAX_EMAIL]; /* email = clé unique de connexion            */
    unsigned int mdp_hash;         /* hash du mot de passe (somme ASCII)         */
    int          tentatives;       /* nb de tentatives de connexion échouées     */
    int          bloque;           /* 0 = compte actif, 1 = compte bloqué        */
} Admin;

/* ------------------------------------------------------------
   STRUCT COMMANDE
   Représente une commande passée par un client.
   CONTIENT UN POINTEUR vers Produit (exigence prof : relation 1-N).
   Stockée dans un tableau dynamique.
   ------------------------------------------------------------ */
typedef struct {
    int      id;                  /* identifiant unique de la commande           */
    int      id_client;           /* lien vers le client qui a commandé         */
    Produit *produit;             /* POINTEUR vers le produit commandé           */
    int      quantite;            /* quantité commandée                          */
    char     statut[MAX_STATUT];  /* "en attente" ou "livree"                   */
    char     date[MAX_DATE];      /* date de la commande "JJ/MM/AAAA"           */
} Commande;

/* ------------------------------------------------------------
   STRUCT TABLEAU STATIQUE D'ADMINS
   Tableau de taille fixe définie à la compilation.
   Utilisé pour stocker les admins (peu nombreux).
   ------------------------------------------------------------ */
typedef struct {
    Admin tab[MAX_ADMINS]; /* tableau fixe de MAX_ADMINS admins               */
    int   nb;              /* nombre d'admins actuellement stockés            */
} TabStatAdmin;

/* ------------------------------------------------------------
   STRUCT TABLEAU DYNAMIQUE DE PRODUITS
   Tableau dont la taille grandit avec realloc() quand il est plein.
   Facteur de croissance = 2 (on double la capacité à chaque fois).
   ------------------------------------------------------------ */
typedef struct {
    Produit **tab;      /* tableau de POINTEURS vers des Produits            */
    int       nb;       /* nombre de produits actuellement stockés           */
    int       capacite; /* capacité actuelle allouée (peut grandir)          */
} TabDynProduit;

/* ------------------------------------------------------------
   STRUCT TABLEAU DYNAMIQUE DE CLIENTS
   Même principe que TabDynProduit mais pour les clients.
   ------------------------------------------------------------ */
typedef struct {
    Client **tab;       /* tableau de POINTEURS vers des Clients             */
    int      nb;        /* nombre de clients actuellement stockés            */
    int      capacite;  /* capacité actuelle allouée                         */
} TabDynClient;

/* ------------------------------------------------------------
   STRUCT TABLEAU DYNAMIQUE DE COMMANDES
   Même principe mais pour les commandes.
   ------------------------------------------------------------ */
typedef struct {
    Commande **tab;     /* tableau de POINTEURS vers des Commandes           */
    int        nb;      /* nombre de commandes actuellement stockées         */
    int        capacite;/* capacité actuelle allouée                         */
} TabDynCommande;

#endif /* STRUCTURES_H */
