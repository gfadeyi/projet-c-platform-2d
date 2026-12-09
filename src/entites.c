#include "entites.h"
#include "config.h"
#include <stdio.h>
#include <stdlib.h>

#define VITESSE_PATROUILLE 90.0f
#define DUREE_INVINCIBILITE 1.0f

#define DUREE_ATTAQUE              0.18f
#define DELAI_ENTRE_ATTAQUES       0.35f
#define DUREE_INVINCIBILITE_ENNEMI 0.40f
#define PORTEE_ATTAQUE             60
#define HAUTEUR_ATTAQUE            16
#define DEGATS_ATTAQUE             1

static SDL_Surface *sprite_ennemi_droite = NULL;
static SDL_Surface *sprite_ennemi_gauche = NULL;
static SDL_Surface *sprite_attaque_droite = NULL;
static SDL_Surface *sprite_attaque_gauche = NULL;
static SDL_Surface *sprite_potion = NULL;

static SDL_Surface *charger_sprite_bmp(const char *chemin)
{
    SDL_Surface *img = SDL_LoadBMP(chemin);
    if (img == NULL) {
        fprintf(stderr, "Erreur sprite (%s) : %s\n", chemin, SDL_GetError());
        return NULL;
    }
    SDL_SetColorKey(img, SDL_SRCCOLORKEY | SDL_RLEACCEL,
                    SDL_MapRGB(img->format, 255, 0, 255));
    return img;
}

void entity_charger_sprites(void)
{
    sprite_ennemi_droite = charger_sprite_bmp("assets/ennemi_droite.bmp");
    sprite_ennemi_gauche = charger_sprite_bmp("assets/ennemi_gauche.bmp");
    sprite_attaque_droite = charger_sprite_bmp("assets/attaque_droite.bmp");
    sprite_attaque_gauche = charger_sprite_bmp("assets/attaque_gauche.bmp");
    sprite_potion = charger_sprite_bmp("assets/potion.bmp");
}

void entity_liberer_sprites(void)
{
    if (sprite_ennemi_droite != NULL) {
        SDL_FreeSurface(sprite_ennemi_droite);
        sprite_ennemi_droite = NULL;
    }
    if (sprite_ennemi_gauche != NULL) {
        SDL_FreeSurface(sprite_ennemi_gauche);
        sprite_ennemi_gauche = NULL;
    }
    if (sprite_attaque_droite != NULL) {
        SDL_FreeSurface(sprite_attaque_droite);
        sprite_attaque_droite = NULL;
    }
    if (sprite_attaque_gauche != NULL) {
        SDL_FreeSurface(sprite_attaque_gauche);
        sprite_attaque_gauche = NULL;
    }
    if (sprite_potion != NULL) {
        SDL_FreeSurface(sprite_potion);
        sprite_potion = NULL;
    }
}

Entity *entity_creer(TypeEntite type, float x, float y, int largeur, int hauteur) {
    Entity *e = (Entity *)malloc(sizeof(Entity));
    if (e == NULL) {
        return NULL;
    }
    e->type = type;
    e->x = x;
    e->y = y;
    e->vx = (type == ENT_ENNEMI) ? VITESSE_PATROUILLE : 0.0f;
    e->vy = 0.0f;
    e->largeur = largeur;
    e->hauteur = hauteur;
    e->direction = 1;
    e->pv_max = (type == ENT_ENNEMI) ? 2 : 1;
    e->pv = e->pv_max;
    e->invincibilite = 0.0f;
    e->patrouille_min_x = x - 100.0f;
    e->patrouille_max_x = x + 100.0f;
    e->actif = 1;
    e->next = NULL;
    return e;
}

void entity_ajouter(Entity **tete, Entity *nouvelle) {
    if (tete == NULL || nouvelle == NULL) {
        return;
    }
    nouvelle->next = *tete;
    *tete = nouvelle;
}

void entity_liberer_tout(Entity **tete) {
    Entity *courant;
    Entity *suivant;
    if (tete == NULL) {
        return;
    }
    courant = *tete;
    while (courant != NULL) {
        suivant = courant->next;
        free(courant);
        courant = suivant;
    }
    *tete = NULL;
}

static int collision_avec_joueur(const Entity *e, const Joueur *j) {
    if (e == NULL || j == NULL || !e->actif) {
        return 0;
    }
    return (e->x < j->x + j->largeur &&
            e->x + e->largeur > j->x &&
            e->y < j->y + j->hauteur &&
            e->y + e->hauteur > j->y);
}

static int collision_rect_entite(const SDL_Rect *r, const Entity *e) {
    if (r == NULL || e == NULL || !e->actif) {
        return 0;
    }
    return ((float)r->x < e->x + e->largeur &&
            (float)(r->x + r->w) > e->x &&
            (float)r->y < e->y + e->hauteur &&
            (float)(r->y + r->h) > e->y);
}

void entity_infliger_degats(Entity *cible, int degats) {
    if (cible == NULL || !cible->actif || cible->invincibilite > 0.0f) {
        return;
    }
    cible->pv -= degats;
    cible->invincibilite = DUREE_INVINCIBILITE_ENNEMI;

    if (cible->pv <= 0) {
        cible->pv = 0;
        cible->actif = 0;
    }
}

void entity_infliger_degats_joueur(Joueur *joueur, int degats) {
    if (joueur == NULL || joueur->invincibilite > 0.0f) {
        return;
    }
    joueur_changer_pv(joueur, -degats);
    joueur->invincibilite = DUREE_INVINCIBILITE;
}

void entity_mettre_a_jour(Entity *tete, Joueur *joueur, const Carte *carte, float dt) {
    Entity *e = tete;

    if (joueur != NULL && joueur->invincibilite > 0.0f) {
        joueur->invincibilite -= dt;
        if (joueur->invincibilite < 0.0f) {
            joueur->invincibilite = 0.0f;
        }
    }

    while (e != NULL) {
        if (e->actif) {
            if (e->invincibilite > 0.0f) {
                e->invincibilite -= dt;
                if (e->invincibilite < 0.0f) {
                    e->invincibilite = 0.0f;
                }
            }

            if (e->type == ENT_ENNEMI) {
                float prochain_x = e->x + e->vx * dt;
                int demi_tour = 0;

                if (prochain_x <= e->patrouille_min_x) {
                    prochain_x = e->patrouille_min_x;
                    demi_tour = 1;
                } else if (prochain_x >= e->patrouille_max_x) {
                    prochain_x = e->patrouille_max_x;
                    demi_tour = 1;
                }

                if (carte != NULL) {
                    float avant_x = (e->vx > 0.0f)
                                    ? (prochain_x + (float)e->largeur - 0.01f)
                                    : prochain_x;
                    int col_avant = (avant_x < 0.0f) ? -1 : (int)(avant_x / TAILLE_TUILE);
                    int rangee_haut  = (int)((e->y + 1.0f) / TAILLE_TUILE);
                    int rangee_bas   = (int)((e->y + (float)e->hauteur - 1.0f) / TAILLE_TUILE);
                    int rangee_pieds = (int)((e->y + (float)e->hauteur + 1.0f) / TAILLE_TUILE);

                    if (!carte_case_solide(carte, col_avant, rangee_pieds)
                        || carte_case_solide(carte, col_avant, rangee_haut)
                        || carte_case_solide(carte, col_avant, rangee_bas)) {
                        demi_tour = 1;
                    }
                }

                if (demi_tour) {
                    e->vx = -e->vx;
                    e->direction = (e->vx >= 0.0f) ? 1 : -1;
                } else {
                    e->x = prochain_x;
                }

                if (collision_avec_joueur(e, joueur)) {
                    entity_infliger_degats_joueur(joueur, 1);
                }
            } else if (e->type == ENT_OBJET) {
                if (collision_avec_joueur(e, joueur)) {
                    e->actif = 0;
                    joueur_changer_pv(joueur, 1);
                }
            } else if (e->type == ENT_OBJECTIF) {
                if (collision_avec_joueur(e, joueur)) {
                    e->actif = 0;
                }
            }
        }
        e = e->next;
    }
}

void entity_dessiner_tout(const Entity *tete, SDL_Surface *ecran, const Camera *camera) {
    const Entity *e = tete;
    while (e != NULL) {
        if (e->actif) {
            SDL_Rect rect;
            Uint32 couleur;

            rect.x = (Sint16)(e->x - camera->x);
            rect.y = (Sint16)(e->y - camera->y);
            rect.w = (Uint16)e->largeur;
            rect.h = (Uint16)e->hauteur;

            if (e->type == ENT_ENNEMI) {
                SDL_Surface *sprite = (e->direction >= 0)
                                      ? sprite_ennemi_droite
                                      : sprite_ennemi_gauche;
                if (e->invincibilite > 0.0f && ((int)(e->invincibilite * 20.0f) % 2 == 0)) {
                } else if (sprite != NULL) {
                    SDL_BlitSurface(sprite, NULL, ecran, &rect);
                } else {
                    couleur = (e->invincibilite > 0.0f)
                              ? SDL_MapRGB(ecran->format, 255, 255, 255)
                              : SDL_MapRGB(ecran->format, 230, 60, 60);
                    SDL_FillRect(ecran, &rect, couleur);
                }
            } else if (e->type == ENT_OBJET) {
                if (sprite_potion != NULL) {
                    SDL_BlitSurface(sprite_potion, NULL, ecran, &rect);
                } else {
                    couleur = SDL_MapRGB(ecran->format, 255, 220, 0);
                    SDL_FillRect(ecran, &rect, couleur);
                }
            } else if (e->type == ENT_OBJECTIF) {
                SDL_Rect mat = {rect.x, rect.y, 4, rect.h};
                Uint32 vert_drapeau = SDL_MapRGB(ecran->format, 40, 210, 80);
                SDL_FillRect(ecran, &mat, SDL_MapRGB(ecran->format, 230, 230, 230));

                for (int i = 0; i < 24; i++) {
                    int largeur_ligne = (i < 12) ? (i + 1) * 2 : (24 - i) * 2;
                    SDL_Rect ligne = {
                        (Sint16)(rect.x + 4),
                        (Sint16)(rect.y + 2 + i),
                        (Uint16)largeur_ligne,
                        1
                    };
                    SDL_FillRect(ecran, &ligne, vert_drapeau);
                }
            }
        }
        e = e->next;
    }
}

EtatPartie entity_verifier_etat_partie(const Entity *tete, const Joueur *joueur) {
    const Entity *e = tete;

    if (joueur != NULL && joueur->pv <= 0) {
        return PARTIE_DEFAITE;
    }

    while (e != NULL) {
        if (e->type == ENT_OBJECTIF && !e->actif) {
            return PARTIE_VICTOIRE;
        }
        e = e->next;
    }

    return PARTIE_EN_COURS;
}

static void dessiner_bloc(SDL_Surface *ecran, int x, int y, int w, int h, Uint32 couleur) {
    SDL_Rect r;
    r.x = (Sint16)x;
    r.y = (Sint16)y;
    r.w = (Uint16)w;
    r.h = (Uint16)h;
    SDL_FillRect(ecran, &r, couleur);
}

void entity_dessiner_fin_partie(EtatPartie etat, SDL_Surface *ecran) {
    int cx;
    int cy;
    Uint32 blanc;
    Uint32 fond;

    if (ecran == NULL || etat == PARTIE_EN_COURS) {
        return;
    }

    cx = ecran->w / 2;
    cy = ecran->h / 2;
    blanc = SDL_MapRGB(ecran->format, 255, 255, 255);

    if (etat == PARTIE_VICTOIRE) {
        fond = SDL_MapRGB(ecran->format, 30, 160, 80);
    } else {
        fond = SDL_MapRGB(ecran->format, 180, 35, 35);
    }

    dessiner_bloc(ecran, cx - 154, cy - 64, 308, 128, blanc);
    dessiner_bloc(ecran, cx - 150, cy - 60, 300, 120, fond);

    if (etat == PARTIE_VICTOIRE) {
        dessiner_bloc(ecran, cx - 65, cy - 25, 45, 8, blanc);
        dessiner_bloc(ecran, cx - 65, cy - 25, 8, 50, blanc);
        dessiner_bloc(ecran, cx - 65, cy + 17, 45, 8, blanc);
        dessiner_bloc(ecran, cx - 28, cy,      8, 25, blanc);
        dessiner_bloc(ecran, cx - 42, cy,     22, 8, blanc);

        dessiner_bloc(ecran, cx + 10, cy - 25, 45, 8, blanc);
        dessiner_bloc(ecran, cx + 10, cy - 25, 8, 50, blanc);
        dessiner_bloc(ecran, cx + 10, cy + 17, 45, 8, blanc);
        dessiner_bloc(ecran, cx + 47, cy,      8, 25, blanc);
        dessiner_bloc(ecran, cx + 33, cy,     22, 8, blanc);
    } else {
        dessiner_bloc(ecran, cx - 60, cy - 25,  8, 50, blanc);
        dessiner_bloc(ecran, cx - 52, cy - 5,  10, 10, blanc);
        dessiner_bloc(ecran, cx - 42, cy - 15, 10, 10, blanc);
        dessiner_bloc(ecran, cx - 32, cy - 25, 10, 10, blanc);
        dessiner_bloc(ecran, cx - 42, cy + 5,  10, 10, blanc);
        dessiner_bloc(ecran, cx - 32, cy + 15, 10, 10, blanc);

        dessiner_bloc(ecran, cx + 10, cy - 25, 45, 8, blanc);
        dessiner_bloc(ecran, cx + 10, cy + 17, 45, 8, blanc);
        dessiner_bloc(ecran, cx + 10, cy - 25, 8, 50, blanc);
        dessiner_bloc(ecran, cx + 47, cy - 25, 8, 50, blanc);
    }
}

void attaque_initialiser(AttaqueJoueur *attaque) {
    if (attaque == NULL) {
        return;
    }
    attaque->active = 0;
    attaque->direction = 1;
    attaque->temps_restant = 0.0f;
    attaque->recharge = 0.0f;
    attaque->zone_coup.x = 0;
    attaque->zone_coup.y = 0;
    attaque->zone_coup.w = PORTEE_ATTAQUE;
    attaque->zone_coup.h = HAUTEUR_ATTAQUE;
}

void attaque_lancer(AttaqueJoueur *attaque) {
    if (attaque == NULL) {
        return;
    }
    if (!attaque->active && attaque->recharge <= 0.0f) {
        attaque->active = 1;
        attaque->temps_restant = DUREE_ATTAQUE;
        attaque->recharge = DELAI_ENTRE_ATTAQUES;
    }
}

void attaque_mettre_a_jour(AttaqueJoueur *attaque, const Joueur *joueur, Entity *tete, float dt) {
    Entity *e = tete;

    if (attaque == NULL || joueur == NULL) {
        return;
    }

    if (joueur->vx > 0.1f) {
        attaque->direction = 1;
    } else if (joueur->vx < -0.1f) {
        attaque->direction = -1;
    }

    if (attaque->recharge > 0.0f) {
        attaque->recharge -= dt;
        if (attaque->recharge < 0.0f) {
            attaque->recharge = 0.0f;
        }
    }

    if (attaque->active) {
        attaque->temps_restant -= dt;
        if (attaque->temps_restant <= 0.0f) {
            attaque->temps_restant = 0.0f;
            attaque->active = 0;
            return;
        }

        if (attaque->direction == 1) {
            attaque->zone_coup.x = (Sint16)(joueur->x + joueur->largeur);
        } else {
            attaque->zone_coup.x = (Sint16)(joueur->x - PORTEE_ATTAQUE);
        }
        attaque->zone_coup.y = (Sint16)(joueur->y + (joueur->hauteur - HAUTEUR_ATTAQUE) / 2);
        attaque->zone_coup.w = PORTEE_ATTAQUE;
        attaque->zone_coup.h = HAUTEUR_ATTAQUE;

        while (e != NULL) {
            if (e->actif && e->type == ENT_ENNEMI) {
                if (collision_rect_entite(&attaque->zone_coup, e)) {
                    entity_infliger_degats(e, DEGATS_ATTAQUE);
                }
            }
            e = e->next;
        }
    }
}

void attaque_dessiner(const AttaqueJoueur *attaque, SDL_Surface *ecran, const Camera *camera) {
    SDL_Rect rect;
    SDL_Surface *sprite;
    float progression;
    int decalage_x;

    if (attaque == NULL || !attaque->active) {
        return;
    }

    progression = 1.0f - (attaque->temps_restant / DUREE_ATTAQUE);
    decalage_x = (int)(-8.0f + progression * 14.0f) * attaque->direction;

    rect = attaque->zone_coup;
    rect.x = (Sint16)(attaque->zone_coup.x - camera->x + decalage_x);
    rect.y = (Sint16)(attaque->zone_coup.y - camera->y);

    sprite = (attaque->direction >= 0) ? sprite_attaque_droite : sprite_attaque_gauche;
    if (sprite != NULL) {
        SDL_BlitSurface(sprite, NULL, ecran, &rect);
    } else {
        SDL_FillRect(ecran, &rect, SDL_MapRGB(ecran->format, 80, 240, 255));
    }
}