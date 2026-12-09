#ifndef JOUEUR_H
#define JOUEUR_H

#include <SDL.h>
#include "carte.h"
#include "camera.h"

typedef enum {
    ETAT_IMMOBILE,
    ETAT_COURSE,
    ETAT_SAUT,
    ETAT_CHUTE
} EtatJoueur;

typedef struct {
    float x, y;
    float vx, vy;
    int largeur, hauteur;
    int au_sol;
    EtatJoueur etat;
    int direction;
    int skin;
    int pv, pv_max;
    float invincibilite;
    float depart_x, depart_y;
} Joueur;

int joueur_initialiser(Joueur *joueur, const Carte *carte);

void joueur_charger_sprites(void);
void joueur_liberer_sprites(void);
SDL_Surface *joueur_obtenir_apercu(int skin);

void joueur_lire_clavier(Joueur *joueur, const Uint8 *touches);

void joueur_mettre_a_jour(Joueur *joueur, const Carte *carte, float dt);

void joueur_changer_pv(Joueur *joueur, int delta);

void joueur_dessiner(const Joueur *joueur, SDL_Surface *ecran, const Camera *camera);

#endif
