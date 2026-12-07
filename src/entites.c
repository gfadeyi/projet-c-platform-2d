#include "entites.h"

#include <stdlib.h>

#define VITESSE_PATROUILLE 90.0f
#define DUREE_INVINCIBILITE 1.0f

Entity *entity_creer(TypeEntite type, float x, float y,
                     int largeur, int hauteur)
{
    Entity *e = malloc(sizeof(Entity));

    if (e == NULL) {
        return NULL;
    }

    e->type = type;
    e->x = x;
    e->y = y;

    e->vx = type == ENT_ENNEMI ? VITESSE_PATROUILLE : 0;
    e->vy = 0;

    e->largeur = largeur;
    e->hauteur = hauteur;
    e->direction = 1;

    e->pv_max = type == ENT_ENNEMI ? 2 : 1;
    e->pv = e->pv_max;
    e->invincibilite = 0;

    e->patrouille_min_x = x - 100;
    e->patrouille_max_x = x + 100;

    e->actif = 1;
    e->next = NULL;

    return e;
}

void entity_ajouter(Entity **tete, Entity *nouvelle)
{
    if (tete == NULL || nouvelle == NULL) {
        return;
    }

    nouvelle->next = *tete;
    *tete = nouvelle;
}

void entity_liberer_tout(Entity **tete)
{
    if (tete == NULL) {
        return;
    }

    while (*tete != NULL) {
        Entity *suivant = (*tete)->next;

        free(*tete);
        *tete = suivant;
    }
}

static int collision_avec_joueur(const Entity *e, const Joueur *j)
{
    return e->actif
           && e->x < j->x + j->largeur
           && e->x + e->largeur > j->x
           && e->y < j->y + j->hauteur
           && e->y + e->hauteur > j->y;
}

void entity_infliger_degats_joueur(Joueur *joueur, int degats)
{
    if (joueur == NULL || joueur->invincibilite > 0) {
        return;
    }

    joueur_changer_pv(joueur, -degats);
    joueur->invincibilite = DUREE_INVINCIBILITE;
}

static int sol_devant(const Entity *e, const Carte *carte)
{
    float x;

    if (e->direction > 0) {
        x = e->x + e->largeur + 2;
    } else {
        x = e->x - 2;
    }

    float y = e->y + e->hauteur + 1;

    if (x < 0 || y < 0
        || x >= CARTE_COLONNES * TAILLE_CASE
        || y >= CARTE_LIGNES * TAILLE_CASE) {
        return 0;
    }

    int ligne = (int)(y / TAILLE_CASE);
    int colonne = (int)(x / TAILLE_CASE);

    return carte->cases[ligne][colonne] == '#';
}

void entity_mettre_a_jour(Entity *tete, Joueur *joueur,
                          float dt, const Carte *carte)
{
    if (joueur->invincibilite > 0) {
        joueur->invincibilite -= dt;

        if (joueur->invincibilite < 0) {
            joueur->invincibilite = 0;
        }
    }

    for (Entity *e = tete; e != NULL; e = e->next) {
        if (!e->actif) {
            continue;
        }

        if (e->type == ENT_ENNEMI) {
            Joueur corps = {0};

            corps.x = e->x;
            corps.y = e->y;
            corps.vx = e->vx;
            corps.vy = e->vy;
            corps.largeur = e->largeur;
            corps.hauteur = e->hauteur;

            joueur_mettre_a_jour(&corps, dt, carte);

            e->x = corps.x;
            e->y = corps.y;
            e->vy = corps.vy;

            int tourner =
                corps.vx == 0
                || (corps.au_sol && !sol_devant(e, carte));

            if (e->direction > 0
                && (e->x >= e->patrouille_max_x || tourner)) {

                e->direction = -1;
                e->vx = -VITESSE_PATROUILLE;

            } else if (e->direction < 0
                       && (e->x <= e->patrouille_min_x || tourner)) {

                e->direction = 1;
                e->vx = VITESSE_PATROUILLE;
            }

            if (e->y >= CARTE_LIGNES * TAILLE_CASE) {
                e->actif = 0;
            }

            if (collision_avec_joueur(e, joueur)) {
                entity_infliger_degats_joueur(joueur, 1);
            }

        } else if (e->type == ENT_OBJET
                   && collision_avec_joueur(e, joueur)) {

            e->actif = 0;
            joueur_changer_pv(joueur, 1);
        }
    }
}

void entity_dessiner_tout(const Entity *tete, SDL_Surface *ecran)
{
    for (const Entity *e = tete; e != NULL; e = e->next) {
        if (!e->actif) {
            continue;
        }

        SDL_Rect rect = {
            (Sint16)e->x,
            (Sint16)e->y,
            (Uint16)e->largeur,
            (Uint16)e->hauteur
        };

        Uint32 couleur;

        if (e->type == ENT_ENNEMI) {
            couleur = SDL_MapRGB(ecran->format, 230, 60, 60);
        } else {
            couleur = SDL_MapRGB(ecran->format, 255, 215, 0);
        }

        SDL_FillRect(ecran, &rect, couleur);
    }
}