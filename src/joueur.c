#include "joueur.h"

#define VITESSE_COURSE 300.0f
#define VITESSE_SAUT 700.0f
#define GRAVITE 1800.0f
#define VITESSE_CHUTE_MAX 900.0f

#define LARGEUR_JOUEUR 32
#define HAUTEUR_JOUEUR 48
#define PV_MAX_JOUEUR 5

void joueur_initialiser(Joueur *joueur, float x, float y)
{
    joueur->x = x;
    joueur->y = y;
    joueur->vx = 0;
    joueur->vy = 0;
    joueur->largeur = LARGEUR_JOUEUR;
    joueur->hauteur = HAUTEUR_JOUEUR;
    joueur->au_sol = 0;
    joueur->pv_max = PV_MAX_JOUEUR;
    joueur->pv = PV_MAX_JOUEUR;
    joueur->invincibilite = 0;
}

int joueur_placer_depart(Joueur *joueur, const Carte *carte)
{
    for (int ligne = CARTE_LIGNES - 1; ligne >= 2; ligne--) {
        for (int colonne = 0; colonne < CARTE_COLONNES; colonne++) {
            if (carte->cases[ligne][colonne] == '#'
                && carte->cases[ligne - 1][colonne] == '.'
                && carte->cases[ligne - 2][colonne] == '.') {

                joueur_initialiser(
                    joueur,
                    colonne * TAILLE_CASE + 4,
                    ligne * TAILLE_CASE - HAUTEUR_JOUEUR
                );

                joueur->au_sol = 1;
                return 1;
            }
        }
    }

    return 0;
}

void joueur_changer_pv(Joueur *joueur, int delta)
{
    joueur->pv += delta;

    if (joueur->pv < 0) {
        joueur->pv = 0;
    }

    if (joueur->pv > joueur->pv_max) {
        joueur->pv = joueur->pv_max;
    }
}

void joueur_lire_clavier(Joueur *joueur, const Uint8 *touches)
{
    joueur->vx = 0;

    if (touches[SDLK_LEFT]) {
        joueur->vx -= VITESSE_COURSE;
    }

    if (touches[SDLK_RIGHT]) {
        joueur->vx += VITESSE_COURSE;
    }

    if ((touches[SDLK_SPACE] || touches[SDLK_UP]) && joueur->au_sol) {
        joueur->vy = -VITESSE_SAUT;
        joueur->au_sol = 0;
    }
}

static int collision_carte(const Joueur *joueur, const Carte *carte,
                           int *bloc_x, int *bloc_y)
{
    for (int ligne = 0; ligne < CARTE_LIGNES; ligne++) {
        for (int colonne = 0; colonne < CARTE_COLONNES; colonne++) {
            if (carte->cases[ligne][colonne] == '#') {
                int x = colonne * TAILLE_CASE;
                int y = ligne * TAILLE_CASE;

                if (joueur->x < x + TAILLE_CASE
                    && joueur->x + joueur->largeur > x
                    && joueur->y < y + TAILLE_CASE
                    && joueur->y + joueur->hauteur > y) {

                    *bloc_x = x;
                    *bloc_y = y;

                    return 1;
                }
            }
        }
    }

    return 0;
}

void joueur_mettre_a_jour(Joueur *joueur, float dt, const Carte *carte)
{
    if (dt <= 0) {
        return;
    }

    if (dt > 0.05f) {
        dt = 0.05f;
    }

    int etapes = 1 + (int)(dt / 0.01f);
    float pas = dt / etapes;

    for (int i = 0; i < etapes; i++) {
        int bloc_x;
        int bloc_y;

        joueur->vy += GRAVITE * pas;

        if (joueur->vy > VITESSE_CHUTE_MAX) {
            joueur->vy = VITESSE_CHUTE_MAX;
        }

        joueur->x += joueur->vx * pas;

        if (joueur->vx != 0
            && collision_carte(joueur, carte, &bloc_x, &bloc_y)) {

            if (joueur->vx > 0) {
                joueur->x = bloc_x - joueur->largeur;
            } else {
                joueur->x = bloc_x + TAILLE_CASE;
            }

            joueur->vx = 0;
        }

        if (joueur->x < 0) {
            joueur->x = 0;
            joueur->vx = 0;
        }

        if (joueur->x + joueur->largeur
            > CARTE_COLONNES * TAILLE_CASE) {

            joueur->x = CARTE_COLONNES * TAILLE_CASE
                        - joueur->largeur;

            joueur->vx = 0;
        }

        joueur->au_sol = 0;
        joueur->y += joueur->vy * pas;

        if (joueur->vy != 0
            && collision_carte(joueur, carte, &bloc_x, &bloc_y)) {

            if (joueur->vy > 0) {
                joueur->y = bloc_y - joueur->hauteur;
                joueur->au_sol = 1;
            } else {
                joueur->y = bloc_y + TAILLE_CASE;
            }

            joueur->vy = 0;
        }

        if (joueur->y < 0) {
            joueur->y = 0;
            joueur->vy = 0;
        }
    }
}

void joueur_dessiner(const Joueur *joueur, SDL_Surface *ecran)
{
    SDL_Rect rectangle;

    rectangle.x = (Sint16)joueur->x;
    rectangle.y = (Sint16)joueur->y;
    rectangle.w = (Uint16)joueur->largeur;
    rectangle.h = (Uint16)joueur->hauteur;

    SDL_FillRect(
        ecran,
        &rectangle,
        SDL_MapRGB(ecran->format, 255, 255, 255)
    );
}