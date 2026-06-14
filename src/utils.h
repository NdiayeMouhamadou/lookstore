#ifndef UTILS_H
#define UTILS_H

/* ============================================================
   LOOKSTORE v1.0 — utils.h
   Déclarations des fonctions utilitaires utilisées partout.
   ============================================================ */

#include "structures.h"

/* --- Hachage du mot de passe --- */
unsigned int hash_mdp(char *mdp);

/* --- Lecture sécurisée d'une chaîne (évite les débordements) --- */
void lire_chaine(char *dest, int taille);

/* --- Lecture sécurisée d'un entier --- */
int lire_entier(void);

/* --- Lecture sécurisée d'un flottant --- */
float lire_flottant(void);

/* --- Obtenir la date du jour au format JJ/MM/AAAA --- */
void date_du_jour(char *dest);

/* --- Afficher une ligne de séparation --- */
void afficher_separateur(void);

/* --- Afficher le logo LookStore --- */
void afficher_logo(void);

/* --- Vider le buffer clavier --- */
void vider_buffer(void);

/* --- Pause : appuyer sur Entrée pour continuer --- */
void pause_ecran(void);

#endif /* UTILS_H */
