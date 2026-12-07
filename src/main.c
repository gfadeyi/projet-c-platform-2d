#include <stdio.h>
#include <stdlib.h>
#include <SDL.h>

#include "config.h"
#include "carte.h"
#include "joueur.h"
#include "entites.h"
#include "hud.h"
#include "menu.h"
<<<<<<< HEAD
#include "editeur.h"
=======
#include "carte.h"
#include "camera.h"
>>>>>>> origin/main

static int recommencer(Joueur *joueur, const Carte *carte,
                       Entity **entites)
{
    if (!joueur_placer_depart(joueur, carte)) {
        return 0;
    }

    entity_liberer_tout(entites);

    for (int l = 0; l < CARTE_LIGNES; l++) {
        for (int c = 0; c < CARTE_COLONNES; c++) {
            if (carte->cases[l][c] == 'E') {
                Entity *ennemi = entity_creer(
                    ENT_ENNEMI,
                    c * TAILLE_CASE + 4,
                    (l + 1) * TAILLE_CASE - 48,
                    32,
                    48
                );

                if (ennemi == NULL) {
                    entity_liberer_tout(entites);
                    return 0;
                }

                entity_ajouter(entites, ennemi);
            }
        }
    }

    return 1;
}

int main(int argc, char *argv[])
{
<<<<<<< HEAD
    int application = 1;
    SDL_Event ev;
=======
    SDL_Surface *ecran = NULL;
    SDL_Event evenement;
    int continuer = 1;
    Joueur joueur;
    Carte carte;
    Camera camera;
    Uint32 temps_precedent;
    Uint32 temps_actuel;
    float dt;
>>>>>>> origin/main

    (void)argc;
    (void)argv;

    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        fprintf(stderr, "%s\n", SDL_GetError());
        return EXIT_FAILURE;
    }

    SDL_Surface *ecran = SDL_SetVideoMode(
        LARGEUR_FENETRE,
        HAUTEUR_FENETRE,
        32,
        SDL_HWSURFACE | SDL_DOUBLEBUF
    );

    if (ecran == NULL) {
        fprintf(stderr, "%s\n", SDL_GetError());

        SDL_Quit();
        return EXIT_FAILURE;
    }

<<<<<<< HEAD
    while (application) {
        ChoixMenu choix = menu_executer(ecran);

        if (choix == MENU_QUITTER) {
            break;
        }

        char nom[TAILLE_NOM_CARTE];

        int selection = menu_choisir_carte(
            ecran,
            nom,
            choix == MENU_EDITEUR
        );
=======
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
>>>>>>> origin/main

        if (selection == -1) {
            break;
        }

<<<<<<< HEAD
        if (selection == 0) {
            continue;
        }

        if (choix == MENU_EDITEUR) {
            if (editeur_executer(ecran, nom)) {
                application = 0;
=======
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
>>>>>>> origin/main
            }

            continue;
        }

        Carte carte;
        Joueur joueur;
        Entity *entites = NULL;
        char chemin[TAILLE_CHEMIN];

        carte_chemin(nom, chemin);

        if (!carte_charger(&carte, chemin)) {
            if (menu_message(
                    ecran, "CARTE ABSENTE OU INVALIDE") == -1) {
                application = 0;
            }

            continue;
        }

<<<<<<< HEAD
        if (!carte_ennemis_valides(&carte)) {
            if (menu_message(
                    ecran,
                    "ENNEMI : SOL DESSOUS ET VIDE AU-DESSUS") == -1) {
                application = 0;
            }

            continue;
        }
=======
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
>>>>>>> origin/main

        if (!recommencer(&joueur, &carte, &entites)) {
            if (menu_message(
                    ecran,
                    "DEPART IMPOSSIBLE OU MEMOIRE INSUFFISANTE") == -1) {
                application = 0;
            }

            continue;
        }

        char titre[120];

        snprintf(
            titre, sizeof(titre),
            "Tranch - o : %s | R recommencer | Echap menu",
            nom
        );

        SDL_WM_SetCaption(titre, NULL);

        int partie = 1;
        Uint32 precedent = SDL_GetTicks();

        while (partie) {
            int reset = 0;

            while (SDL_PollEvent(&ev)) {
                if (ev.type == SDL_QUIT) {
                    partie = 0;
                    application = 0;

                } else if (ev.type == SDL_KEYDOWN) {
                    if (ev.key.keysym.sym == SDLK_ESCAPE) {
                        partie = 0;
                    }

                    if (ev.key.keysym.sym == SDLK_r) {
                        reset = 1;
                    }

                    if (ev.key.keysym.sym == SDLK_k) {
                        joueur_changer_pv(&joueur, -1);
                    }

                    if (ev.key.keysym.sym == SDLK_h) {
                        joueur_changer_pv(&joueur, 1);
                    }
                }
            }

            if (!partie) {
                break;
            }

            Uint32 actuel = SDL_GetTicks();
            float dt = (float)(actuel - precedent) / 1000.0f;

            precedent = actuel;

            if (dt > 0.05f) {
                dt = 0.05f;
            }

            if (!reset) {
                joueur_lire_clavier(
                    &joueur, SDL_GetKeyState(NULL)
                );

                joueur_mettre_a_jour(&joueur, dt, &carte);

                entity_mettre_a_jour(
                    entites, &joueur, dt, &carte
                );
            }

            if (reset
                || joueur.y >= CARTE_LIGNES * TAILLE_CASE
                || joueur.pv == 0) {

                if (!recommencer(&joueur, &carte, &entites)) {
                    partie = 0;

                    if (menu_message(
                            ecran,
                            "IMPOSSIBLE DE RECOMMENCER") == -1) {
                        application = 0;
                    }

                    continue;
                }
            }

            SDL_FillRect(
                ecran,
                NULL,
                SDL_MapRGB(ecran->format, 0, 76, 255)
            );

            carte_dessiner(ecran, &carte);
            entity_dessiner_tout(entites, ecran);
            joueur_dessiner(&joueur, ecran);

            hud_dessiner_barre_vie(
                ecran, joueur.pv, joueur.pv_max
            );

            SDL_Flip(ecran);
            SDL_Delay(16);
        }

        entity_liberer_tout(&entites);
    }
<<<<<<< HEAD

=======
    entity_liberer_tout(&entites);
    carte_liberer(&carte);
>>>>>>> origin/main
    SDL_Quit();

    return EXIT_SUCCESS;
}