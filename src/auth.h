#ifndef AUTH_H
#define AUTH_H

/* ============================================================
   LOOKSTORE v1.0 — auth.h
   Déclarations des fonctions d'inscription et de connexion.
   Gère clients et admins séparément.
   ============================================================ */

#include "structures.h"

/* ---- PERSISTANCE : chargement et sauvegarde des fichiers .dat ---- */
void charger_clients(TabDynClient *tdc);
void sauvegarder_clients(TabDynClient *tdc);
void charger_admins(TabStatAdmin *tsa);
void sauvegarder_admins(TabStatAdmin *tsa);

/* ---- INSCRIPTION ---- */
int inscrire_client(TabDynClient *tdc);   /* retourne l'id du nouveau client ou -1 */
int inscrire_admin(TabStatAdmin *tsa);    /* retourne l'id du nouvel admin ou -1   */

/* ---- CONNEXION ---- */
/* retourne l'index dans le tableau si OK, -1 sinon */
int connecter_client(TabDynClient *tdc);
int connecter_admin(TabStatAdmin *tsa);

/* ---- UTILITAIRES AUTH ---- */
/* vérifie si un email existe déjà dans les clients */
int email_client_existe(TabDynClient *tdc, char *email);
/* vérifie si un email existe déjà dans les admins */
int email_admin_existe(TabStatAdmin *tsa, char *email);

#endif /* AUTH_H */
