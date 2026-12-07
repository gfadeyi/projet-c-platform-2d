#include <stdio.h>
#include <stdlib.h>
#include <SDL.h>

#include "config.h"
#include "carte.h"
#include "joueur.h"
#include "entites.h"
#include "hud.h"
#include "menu.h"
#include "editeur.h"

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
    int application = 1;
    SDL_Event ev;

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

        if (selection == -1) {
            break;
        }

        if (selection == 0) {
            continue;
        }

        if (choix == MENU_EDITEUR) {
            if (editeur_executer(ecran, nom)) {
                application = 0;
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

        if (!carte_ennemis_valides(&carte)) {
            if (menu_message(
                    ecran,
                    "ENNEMI : SOL DESSOUS ET VIDE AU-DESSUS") == -1) {
                application = 0;
            }

            continue;
        }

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

    SDL_Quit();

    return EXIT_SUCCESS;
}