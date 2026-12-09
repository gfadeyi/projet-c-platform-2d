#ifndef CARTE_H
#define CARTE_H

#include <SDL.h>
#include "camera.h"

/* ================= PARTIE GAEL ================= */

#define CASE_VIDE    0
#define CASE_SOLIDE  1
#define CASE_ENNEMI  2
#define CASE_GEMME   3
#define CASE_DRAPEAU 4

typedef struct {
    int largeur, hauteur;
    int *cases;
} Carte;

int carte_creer(Carte *carte, int largeur, int hauteur);
void carte_liberer(Carte *carte);
void carte_changer_case(Carte *carte, int colonne, int rangee, int valeur);
int carte_creer_niveau(Carte *carte, int numero);
int carte_creer_niveau_test(Carte *carte);
int carte_case_solide(const Carte *carte, int colonne, int rangee);
int carte_rectangle_touche_solide(const Carte *carte, float x, float y, int largeur, int hauteur);
int carte_largeur_pixels(const Carte *carte);
int carte_hauteur_pixels(const Carte *carte);
void carte_dessiner(const Carte *carte, SDL_Surface *ecran, const Camera *camera);

/* ================= PARTIE CALVIN ================= */

#define CARTE_COLONNES 40
#define CARTE_LIGNES   19
#define TAILLE_CASE    32

#define TAILLE_NOM_CARTE 32
#define TAILLE_CHEMIN    80
#define MAX_CARTES       50

void carte_initialiser(Carte *carte);
int carte_charger(Carte *carte, const char *chemin);
int carte_sauvegarder(const Carte *carte, const char *chemin);
int carte_nom_valide(const char *nom);
int carte_chemin(const char *nom, char chemin[TAILLE_CHEMIN]);
int carte_lister(char noms[MAX_CARTES][TAILLE_NOM_CARTE]);
int carte_ennemis_valides(const Carte *carte);
int carte_a_drapeau(const Carte *carte);

#endif