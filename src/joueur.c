#include "joueur.h"
#include "config.h"

#define VITESSE_COURSE    300.0f
#define VITESSE_SAUT      700.0f
#define GRAVITE          1800.0f
#define VITESSE_CHUTE_MAX 900.0f
#define VITESSE_SAUT_COUPE 250.0f

#define LARGEUR_JOUEUR 32
#define HAUTEUR_JOUEUR 48
#define COLONNE_DEPART 3

#define PV_MAX_JOUEUR 5

#define PAS_MAX (TAILLE_TUILE / 2.0f)

#define DUREE_CLIGNOTEMENT 0.1f

static int joueur_trouver_depart(const Carte *carte, float *x, float *y)
{
    for (int i = 0; i < carte->largeur; i++) {
        int colonne = (COLONNE_DEPART + i) % carte->largeur;
        for (int rangee = 1; rangee < carte->hauteur; rangee++) {
            float gauche = (float)(colonne * TAILLE_TUILE);
            float haut = (float)(rangee * TAILLE_TUILE - HAUTEUR_JOUEUR);
            if (haut >= 0.0f
                && carte_case_solide(carte, colonne, rangee)
                && !carte_rectangle_touche_solide(carte, gauche, haut,
                                                  LARGEUR_JOUEUR, HAUTEUR_JOUEUR)) {
                *x = gauche;
                *y = haut;
                return 1;
            }
        }
    }
    return 0;
}

int joueur_initialiser(Joueur *joueur, const Carte *carte)
{
    float x;
    float y;

    if (!joueur_trouver_depart(carte, &x, &y)) {
        return 0;
    }

    joueur->x = x;
    joueur->y = y;
    joueur->vx = 0.0f;
    joueur->vy = 0.0f;
    joueur->largeur = LARGEUR_JOUEUR;
    joueur->hauteur = HAUTEUR_JOUEUR;
    joueur->au_sol = 1;
    joueur->etat = ETAT_IMMOBILE;
    joueur->direction = 1;
    joueur->pv_max = PV_MAX_JOUEUR;
    joueur->pv = PV_MAX_JOUEUR;
    joueur->invincibilite = 0.0f;
    joueur->depart_x = x;
    joueur->depart_y = y;
    return 1;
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
    joueur->vx = 0.0f;
    if (touches[SDLK_LEFT]) {
        joueur->vx -= VITESSE_COURSE;
    }
    if (touches[SDLK_RIGHT]) {
        joueur->vx += VITESSE_COURSE;
    }
    if (joueur->vx > 0.0f) {
        joueur->direction = 1;
    } else if (joueur->vx < 0.0f) {
        joueur->direction = -1;
    }

    if ((touches[SDLK_SPACE] || touches[SDLK_UP]) && joueur->au_sol) {
        joueur->vy = -VITESSE_SAUT;
        joueur->au_sol = 0;
    }

    if (!touches[SDLK_SPACE] && !touches[SDLK_UP] && joueur->vy < -VITESSE_SAUT_COUPE) {
        joueur->vy = -VITESSE_SAUT_COUPE;
    }
}

static void deplacer_en_x(Joueur *joueur, const Carte *carte, float dx)
{
    joueur->x += dx;
    if (!carte_rectangle_touche_solide(carte, joueur->x, joueur->y, joueur->largeur, joueur->hauteur)) {
        return;
    }
    if (dx > 0.0f) {
        int colonne = (int)((joueur->x + joueur->largeur) / TAILLE_TUILE);
        joueur->x = (float)(colonne * TAILLE_TUILE - joueur->largeur);
    } else if (dx < 0.0f) {
        int colonne = (int)(joueur->x / TAILLE_TUILE);
        if (joueur->x < 0.0f) {
            colonne = -1;
        }
        joueur->x = (float)((colonne + 1) * TAILLE_TUILE);
    }
    joueur->vx = 0.0f;
}

static void deplacer_en_y(Joueur *joueur, const Carte *carte, float dy)
{
    joueur->y += dy;
    if (joueur->y <= 0.0f && dy < 0.0f) {
        joueur->y = 0.0f;
        joueur->vy = 0.0f;
    }
    if (!carte_rectangle_touche_solide(carte, joueur->x, joueur->y, joueur->largeur, joueur->hauteur)) {
        return;
    }
    if (dy > 0.0f) {
        int rangee = (int)((joueur->y + joueur->hauteur) / TAILLE_TUILE);
        joueur->y = (float)(rangee * TAILLE_TUILE - joueur->hauteur);
        joueur->au_sol = 1;
    } else if (dy < 0.0f) {
        int rangee = (int)(joueur->y / TAILLE_TUILE);
        joueur->y = (float)((rangee + 1) * TAILLE_TUILE);
    }
    joueur->vy = 0.0f;
}

static float valeur_absolue(float v)
{
    return (v < 0.0f) ? -v : v;
}

void joueur_mettre_a_jour(Joueur *joueur, const Carte *carte, float dt)
{
    float dx;
    float dy;
    float plus_grand;
    int nb_pas;
    int pas;

    joueur->vy += GRAVITE * dt;
    if (joueur->vy > VITESSE_CHUTE_MAX) {
        joueur->vy = VITESSE_CHUTE_MAX;
    }

    dx = joueur->vx * dt;
    dy = joueur->vy * dt;

    plus_grand = valeur_absolue(dx) > valeur_absolue(dy) ? valeur_absolue(dx) : valeur_absolue(dy);
    nb_pas = (int)(plus_grand / PAS_MAX) + 1;

    joueur->au_sol = 0;
    for (pas = 0; pas < nb_pas; pas++) {
        deplacer_en_x(joueur, carte, dx / nb_pas);
        deplacer_en_y(joueur, carte, dy / nb_pas);
    }

    if (joueur->au_sol) {
        joueur->etat = (joueur->vx != 0.0f) ? ETAT_COURSE : ETAT_IMMOBILE;
    } else {
        joueur->etat = (joueur->vy < 0.0f) ? ETAT_SAUT : ETAT_CHUTE;
    }

    if (joueur->y > carte_hauteur_pixels(carte)) {
        joueur_changer_pv(joueur, -1);
        joueur->x = joueur->depart_x;
        joueur->y = joueur->depart_y;
        joueur->vx = 0.0f;
        joueur->vy = 0.0f;
        joueur->au_sol = 1;
        joueur->etat = ETAT_IMMOBILE;
    }
}

void joueur_dessiner(const Joueur *joueur, SDL_Surface *ecran, const Camera *camera)
{
    SDL_Rect rectangle;
    SDL_Rect oeil;

    if (joueur->invincibilite > 0.0f
        && (int)(joueur->invincibilite / DUREE_CLIGNOTEMENT) % 2 == 1) {
        return;
    }

    rectangle.x = (Sint16)(joueur->x - camera->x);
    rectangle.y = (Sint16)(joueur->y - camera->y);
    rectangle.w = (Uint16)joueur->largeur;
    rectangle.h = (Uint16)joueur->hauteur;

    SDL_FillRect(ecran, &rectangle, SDL_MapRGB(ecran->format, 255, 255, 255));

    oeil.w = 6;
    oeil.h = 6;
    oeil.y = (Sint16)(rectangle.y + 10);
    if (joueur->direction == 1) {
        oeil.x = (Sint16)(rectangle.x + joueur->largeur - 10);
    } else {
        oeil.x = (Sint16)(rectangle.x + 4);
    }
    SDL_FillRect(ecran, &oeil, SDL_MapRGB(ecran->format, 30, 30, 30));
}
