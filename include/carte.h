#ifndef CARTE_H
#define CARTE_H

#include <SDL.h>
#include "camera.h"

#define CASE_VIDE   0
#define CASE_SOLIDE 1

typedef struct {
    int largeur, hauteur;
    int *cases;
} Carte;

int carte_creer(Carte *carte, int largeur, int hauteur);

void carte_liberer(Carte *carte);

void carte_changer_case(Carte *carte, int colonne, int rangee, int valeur);

int carte_creer_niveau_test(Carte *carte);

int carte_case_solide(const Carte *carte, int colonne, int rangee);

int carte_rectangle_touche_solide(const Carte *carte, float x, float y, int largeur, int hauteur);

int carte_largeur_pixels(const Carte *carte);
int carte_hauteur_pixels(const Carte *carte);

void carte_dessiner(const Carte *carte, SDL_Surface *ecran, const Camera *camera);

#endif
