#ifndef ENTITY_H
#define ENTITY_H

#include <SDL.h>
#include "joueur.h"
#include "camera.h"
#include "carte.h"

typedef enum {
    ENT_ENNEMI = 0,
    ENT_OBJET  = 1,
    ENT_OBJECTIF = 2
} TypeEntite;

typedef enum {
    PARTIE_EN_COURS = 0,
    PARTIE_VICTOIRE = 1,
    PARTIE_DEFAITE  = 2
} EtatPartie;

typedef struct Entity {
    TypeEntite type;

    float x, y;
    float vx, vy;
    int largeur, hauteur;

    int direction;

    int pv;
    int pv_max;
    float invincibilite;

    float patrouille_min_x;
    float patrouille_max_x;

    int actif;
    struct Entity *next;
} Entity;

typedef struct {
    int active;       
    int direction; 
    float temps_restant;
    float recharge;  
    SDL_Rect zone_coup;
} AttaqueJoueur;

Entity *entity_creer(TypeEntite type, float x, float y, int largeur, int hauteur);
void entity_ajouter(Entity **tete, Entity *nouvelle);
void entity_liberer_tout(Entity **tete);

void entity_infliger_degats(Entity *cible, int degats);
void entity_infliger_degats_joueur(Joueur *joueur, int degats);
void entity_mettre_a_jour(Entity *tete, Joueur *joueur, const Carte *carte, float dt);
void entity_charger_sprites(void);
void entity_liberer_sprites(void);
void entity_dessiner_tout(const Entity *tete, SDL_Surface *ecran, const Camera *camera);

EtatPartie entity_verifier_etat_partie(const Entity *tete, const Joueur *joueur);
void entity_dessiner_fin_partie(EtatPartie etat, SDL_Surface *ecran);

void attaque_initialiser(AttaqueJoueur *attaque);
void attaque_lancer(AttaqueJoueur *attaque);
void attaque_mettre_a_jour(AttaqueJoueur *attaque, const Joueur *joueur, Entity *tete, float dt);
void attaque_dessiner(const AttaqueJoueur *attaque, SDL_Surface *ecran, const Camera *camera);

#endif