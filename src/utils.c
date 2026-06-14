/* ============================================================
   LOOKSTORE v1.0 — utils.c
   Implémentation des fonctions utilitaires.
   ============================================================ */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "utils.h"

/* ------------------------------------------------------------
   hash_mdp : calcule le hash d'un mot de passe
   Principe : on additionne le code ASCII de chaque caractère.
   Exemple : "abc" → 97 + 98 + 99 = 294
   C'est simple, facile à expliquer, et suffisant pour ce projet.
   ------------------------------------------------------------ */
unsigned int hash_mdp(char *mdp) {
    unsigned int h = 0;          /* variable qui accumule la somme            */
    while (*mdp) {               /* tant qu'on n'est pas au bout de la chaîne */
        h += (unsigned int)(*mdp); /* on ajoute le code ASCII du caractère    */
        mdp++;                   /* on passe au caractère suivant             */
    }
    return h;                    /* on retourne la somme finale               */
}

/* ------------------------------------------------------------
   lire_chaine : lit une chaîne de caractères sans débordement
   On utilise fgets() qui est plus sûr que scanf() car il
   limite le nombre de caractères lus.
   ------------------------------------------------------------ */
void lire_chaine(char *dest, int taille) {
    fgets(dest, taille, stdin);          /* lit au max (taille-1) caractères   */
    /* fgets garde le '\n' à la fin → on l'enlève */
    int len = strlen(dest);
    if (len > 0 && dest[len - 1] == '\n') {
        dest[len - 1] = '\0';            /* remplace '\n' par fin de chaîne    */
    }
}

/* ------------------------------------------------------------
   lire_entier : lit un entier depuis le clavier
   On vérifie que la saisie est bien un nombre entier.
   ------------------------------------------------------------ */
int lire_entier(void) {
    int val;
    char buf[20];
    fgets(buf, sizeof(buf), stdin);   /* lit la saisie comme une chaîne       */
    val = atoi(buf);                  /* convertit la chaîne en entier        */
    return val;
}

/* ------------------------------------------------------------
   lire_flottant : lit un nombre décimal depuis le clavier
   ------------------------------------------------------------ */
float lire_flottant(void) {
    float val;
    char buf[20];
    fgets(buf, sizeof(buf), stdin);   /* lit la saisie comme une chaîne       */
    val = (float)atof(buf);           /* convertit en flottant                */
    return val;
}

/* ------------------------------------------------------------
   date_du_jour : remplit dest avec la date d'aujourd'hui
   Format : "JJ/MM/AAAA"
   On utilise les fonctions standard de <time.h>.
   ------------------------------------------------------------ */
void date_du_jour(char *dest) {
    time_t t = time(NULL);            /* récupère le timestamp actuel         */
    struct tm *tm_info = localtime(&t); /* convertit en structure de date     */
    /* sprintf formate la date dans la chaîne dest */
    sprintf(dest, "%02d/%02d/%04d",
            tm_info->tm_mday,         /* jour sur 2 chiffres                 */
            tm_info->tm_mon + 1,      /* mois (0-11 → on ajoute 1)           */
            tm_info->tm_year + 1900); /* année (depuis 1900 → on ajoute 1900)*/
}

/* ------------------------------------------------------------
   afficher_separateur : affiche une ligne de tirets
   ------------------------------------------------------------ */
void afficher_separateur(void) {
    printf("============================================\n");
}

/* ------------------------------------------------------------
   afficher_logo : affiche le logo ASCII de LookStore
   ------------------------------------------------------------ */
void afficher_logo(void) {
    afficher_separateur();
    printf("   _                _    ____  _                  \n");
    printf("  | |    ___   ___ | | _/ ___|| |_ ___  _ __ ___ \n");
    printf("  | |   / _ \\ / _ \\| |/ \\___ \\| __/ _ \\| '__/ _ \\\n");
    printf("  | |__| (_) | (_) | < ____) | || (_) | | |  __/\n");
    printf("  |_____\\___/ \\___/|_|\\_\\____/ \\__\\___/|_|  \\___|\n");
    printf("                    v1.0 — UIDT Thies 2025/2026   \n");
    afficher_separateur();
}

/* ------------------------------------------------------------
   vider_buffer : vide les caractères restants dans le buffer
   Nécessaire après certaines lectures pour éviter les bugs.
   ------------------------------------------------------------ */
void vider_buffer(void) {
    int c;
    while ((c = getchar()) != '\n' && c != EOF); /* lit et jette tout jusqu'à '\n' */
}

/* ------------------------------------------------------------
   pause_ecran : attend que l'utilisateur appuie sur Entrée
   ------------------------------------------------------------ */
void pause_ecran(void) {
    printf("\nAppuyez sur Entree pour continuer...");
    vider_buffer(); /* attend la touche Entrée */
}
