#include <stdio.h>
#include <stdlib.h>
#include <SDL.h>

#include "entites.h"
#include "config.h"
#include "joueur.h"
#include "hud.h"
#include "menu.h"
#include "carte.h"
#include "camera.h"

#define DELAI_IMAGE_MS 16

#define DT_MAX 0.05f

int main(int argc, char *argv[])
{
    SDL_Surface *ecran = NULL;
    SDL_Event evenement;
    int continuer = 1;
    Joueur joueur;
    Carte carte;
    Camera camera;
    Uint32 temps_precedent;
    Uint32 temps_actuel;
    float dt;

    (void)argc;
    (void)argv;

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "Erreur SDL_Init : %s\n", SDL_GetError());
        return EXIT_FAILURE;
    }

    ecran = SDL_SetVideoMode(LARGEUR_FENETRE, HAUTEUR_FENETRE, 32,
                             SDL_HWSURFACE | SDL_DOUBLEBUF);
    if (ecran == NULL) {
        fprintf(stderr, "Erreur SDL_SetVideoMode : %s\n", SDL_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }
    SDL_WM_SetCaption("Platform 2D", NULL);

    if (menu_executer(ecran) == MENU_QUITTER) {
        SDL_Quit();
        return EXIT_SUCCESS;
    }
    SDL_WM_SetCaption("Platform 2D", NULL);

    if (!carte_creer_niveau_test(&carte)) {
        fprintf(stderr, "Erreur : impossible de créer le niveau\n");
        SDL_Quit();
        return EXIT_FAILURE;
    }
    camera_initialiser(&camera, LARGEUR_FENETRE, HAUTEUR_FENETRE);

    joueur_initialiser(&joueur, 100.0f, 100.0f);

    Entity *entites = NULL;
    Entity *ennemi = entity_creer(ENT_ENNEMI, 350.0f, SOL_Y - 48.0f, 32, 48);
    Entity *objet  = entity_creer(ENT_OBJET,  520.0f, SOL_Y - 25.0f, 20, 20);
    entity_ajouter(&entites, ennemi);
    entity_ajouter(&entites, objet);

    AttaqueJoueur attaque;
    attaque_initialiser(&attaque);

    temps_precedent = SDL_GetTicks();

    while (continuer) {
        while (SDL_PollEvent(&evenement)) {
            if (evenement.type == SDL_QUIT) {
                continuer = 0;
            } else if (evenement.type == SDL_KEYDOWN && evenement.key.keysym.sym == SDLK_ESCAPE) {
                continuer = 0;
            } else if (evenement.type == SDL_KEYDOWN && evenement.key.keysym.sym == SDLK_k) {
                joueur_changer_pv(&joueur, -1);
            } else if (evenement.type == SDL_KEYDOWN && evenement.key.keysym.sym == SDLK_h) {
                joueur_changer_pv(&joueur, 1);
            } else if (evenement.type == SDL_KEYDOWN && evenement.key.keysym.sym == SDLK_j) {
                attaque_lancer(&attaque);
            }
        }

        temps_actuel = SDL_GetTicks();
        dt = (float)(temps_actuel - temps_precedent) / 1000.0f;
        temps_precedent = temps_actuel;
        if (dt > DT_MAX) {
            dt = DT_MAX;
        }

        joueur_lire_clavier(&joueur, SDL_GetKeyState(NULL));
        joueur_mettre_a_jour(&joueur, &carte, dt);
        attaque_mettre_a_jour(&attaque, &joueur, entites, dt);
        entity_mettre_a_jour(entites, &joueur, dt);
        camera_suivre(&camera, joueur.x + joueur.largeur / 2.0f, joueur.y + joueur.hauteur / 2.0f,
                      carte_largeur_pixels(&carte), carte_hauteur_pixels(&carte));

        SDL_FillRect(ecran, NULL, SDL_MapRGB(ecran->format, 0x00, 0x4C, 0xFF));
        carte_dessiner(&carte, ecran, &camera);
        entity_dessiner_tout(entites, ecran, &camera);
        joueur_dessiner(&joueur, ecran, &camera);
        attaque_dessiner(&attaque, ecran, &camera);
        hud_dessiner_barre_vie(ecran, joueur.pv, joueur.pv_max);

        SDL_Flip(ecran);

        SDL_Delay(DELAI_IMAGE_MS);
    }
    entity_liberer_tout(&entites);
    carte_liberer(&carte);
    SDL_Quit();
    return EXIT_SUCCESS;
}
