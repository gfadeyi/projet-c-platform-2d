#ifndef CARTE_H
#define CARTE_H

#include <SDL.h>

#define CARTE_COLONNES 20
#define CARTE_LIGNES 15
#define TAILLE_CASE 40

#define TAILLE_NOM_CARTE 32
#define TAILLE_CHEMIN 80
#define MAX_CARTES 50

typedef struct {
    char cases[CARTE_LIGNES][CARTE_COLONNES];
} Carte;

void carte_initialiser(Carte *carte);
int carte_charger(Carte *carte, const char *chemin);
int carte_sauvegarder(const Carte *carte, const char *chemin);
void carte_dessiner(SDL_Surface *ecran, const Carte *carte);

int carte_nom_valide(const char *nom);
int carte_chemin(const char *nom, char chemin[TAILLE_CHEMIN]);
int carte_lister(char noms[MAX_CARTES][TAILLE_NOM_CARTE]);
int carte_ennemis_valides(const Carte *carte);

#endif