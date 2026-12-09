#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <SDL.h>

#include "config.h"
#include "carte.h"
#include "camera.h"
#include "joueur.h"
#include "entites.h"
#include "hud.h"
#include "menu.h"
#include "editeur.h"

#define DELAI_IMAGE_MS 16
#define DT_MAX 0.05f

static int recommencer(Joueur *joueur, const Carte *carte,
                       Entity **entites, AttaqueJoueur *attaque,
                       int est_level_1)
{
    if (!joueur_initialiser(joueur, carte))
    {
        return 0;
    }
    attaque_initialiser(attaque);
    entity_liberer_tout(entites);

    if (est_level_1)
    {
        float objectif_x = (float)carte_largeur_pixels(carte) - 100.0f;
        entity_ajouter(entites, entity_creer(ENT_ENNEMI, 350.0f, SOL_Y - 48.0f, 32, 48));
        entity_ajouter(entites, entity_creer(ENT_OBJET, 520.0f, SOL_Y - 25.0f, 20, 20));
        entity_ajouter(entites, entity_creer(ENT_OBJECTIF, objectif_x, SOL_Y - 64.0f, 28, 64));
        return 1;
    }

    for (int l = 0; l < carte->hauteur; l++)
    {
        for (int c = 0; c < carte->largeur; c++)
        {
            int val = carte->cases[l * carte->largeur + c];

            if (val == CASE_ENNEMI)
            {
                Entity *e = entity_creer(
                    ENT_ENNEMI,
                    c * TAILLE_TUILE + 4,
                    (l + 1) * TAILLE_TUILE - 48,
                    32,
                    48);
                if (e == NULL)
                {
                    entity_liberer_tout(entites);
                    return 0;
                }
                entity_ajouter(entites, e);
            }
            else if (val == CASE_GEMME)
            {
                Entity *g = entity_creer(
                    ENT_OBJET,
                    c * TAILLE_TUILE + 6,
                    l * TAILLE_TUILE + 6,
                    20,
                    20);
                if (g == NULL)
                {
                    entity_liberer_tout(entites);
                    return 0;
                }
                entity_ajouter(entites, g);
            }
            else if (val == CASE_DRAPEAU)
            {
                Entity *d = entity_creer(
                    ENT_OBJECTIF,
                    c * TAILLE_TUILE + 2,
                    (l + 1) * TAILLE_TUILE - 64,
                    28,
                    64);
                if (d == NULL)
                {
                    entity_liberer_tout(entites);
                    return 0;
                }
                entity_ajouter(entites, d);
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

    if (SDL_Init(SDL_INIT_VIDEO) != 0)
    {
        fprintf(stderr, "%s\n", SDL_GetError());
        return EXIT_FAILURE;
    }

    SDL_Surface *ecran = SDL_SetVideoMode(
        LARGEUR_FENETRE,
        HAUTEUR_FENETRE,
        32,
        SDL_HWSURFACE | SDL_DOUBLEBUF);

    if (ecran == NULL)
    {
        fprintf(stderr, "%s\n", SDL_GetError());
        SDL_Quit();
        return EXIT_FAILURE;
    }

    entity_charger_sprites();
    joueur_charger_sprites();

    while (application)
    {
        ChoixMenu choix = menu_executer(ecran);

        if (choix == MENU_QUITTER)
        {
            break;
        }

        char nom[TAILLE_NOM_CARTE];
        int selection = menu_choisir_carte(ecran, nom, choix == MENU_EDITEUR);

        if (selection == -1)
        {
            break;
        }
        if (selection == 0)
        {
            continue;
        }

        if (choix == MENU_EDITEUR)
        {
            if (editeur_executer(ecran, nom))
            {
                application = 0;
            }
            continue;
        }

        int skin_perso = menu_choisir_perso(ecran);
        if (skin_perso == -2)
        {
            break;
        }
        if (skin_perso == -1)
        {
            continue;
        }

        Carte carte;
        Joueur joueur;
        Camera camera;
        AttaqueJoueur attaque;
        Entity *entites = NULL;
        EtatPartie etat_partie = PARTIE_EN_COURS;

        int num_niveau = 0;
        if (strcmp(nom, "LEVEL 1") == 0)
            num_niveau = 1;
        else if (strcmp(nom, "LEVEL 2") == 0)
            num_niveau = 2;
        else if (strcmp(nom, "LEVEL 3") == 0)
            num_niveau = 3;

        int est_level_1 = (num_niveau == 1);

        if (num_niveau > 0)
        {
            if (!carte_creer_niveau(&carte, num_niveau))
            {
                if (menu_message(ecran, "ERREUR CREATION NIVEAU") == -1)
                {
                    application = 0;
                }
                continue;
            }
        }
        else
        {
            char chemin[TAILLE_CHEMIN];
            carte_chemin(nom, chemin);

            if (!carte_charger(&carte, chemin))
            {
                if (menu_message(ecran, "CARTE ABSENTE OU INVALIDE") == -1)
                {
                    application = 0;
                }
                continue;
            }

            if (!carte_a_drapeau(&carte))
            {
                carte_liberer(&carte);
                if (menu_message(ecran, "AJOUTE UN DRAPEAU DANS L EDITEUR") == -1)
                {
                    application = 0;
                }
                continue;
            }

            if (!carte_ennemis_valides(&carte))
            {
                carte_liberer(&carte);
                if (menu_message(ecran, "ENNEMI : SOL DESSOUS ET VIDE AU-DESSUS") == -1)
                {
                    application = 0;
                }
                continue;
            }
        }

        if (!recommencer(&joueur, &carte, &entites, &attaque, est_level_1))
        {
            carte_liberer(&carte);
            if (menu_message(ecran, "DEPART IMPOSSIBLE OU MEMOIRE INSUFFISANTE") == -1)
            {
                application = 0;
            }
            continue;
        }
        joueur.skin = skin_perso;

        camera_initialiser(&camera, LARGEUR_FENETRE, HAUTEUR_FENETRE);

        char titre[120];
        snprintf(titre, sizeof(titre), "Tranch - o : %s | Echap / P pause | R recommencer", nom);
        SDL_WM_SetCaption(titre, NULL);

        int partie = 1;
        Uint32 precedent = SDL_GetTicks();

        while (partie)
        {
            while (SDL_PollEvent(&ev))
            {
                if (ev.type == SDL_QUIT)
                {
                    partie = 0;
                    application = 0;
                }
                else if (ev.type == SDL_KEYDOWN)
                {
                    if (ev.key.keysym.sym == SDLK_ESCAPE || ev.key.keysym.sym == SDLK_p)
                    {
                        if (etat_partie != PARTIE_EN_COURS)
                        {
                            partie = 0;
                        }
                        else
                        {
                            ChoixPause pause = menu_pause(ecran);
                            if (pause == PAUSE_FERMER)
                            {
                                partie = 0;
                                application = 0;
                            }
                            else if (pause == PAUSE_QUITTER)
                            {
                                partie = 0;
                            }
                            else if (pause == PAUSE_RECOMMENCER)
                            {
                                if (!recommencer(&joueur, &carte, &entites, &attaque, est_level_1))
                                {
                                    partie = 0;
                                    if (menu_message(ecran, "IMPOSSIBLE DE RECOMMENCER") == -1)
                                    {
                                        application = 0;
                                    }
                                }
                                else
                                {
                                    etat_partie = PARTIE_EN_COURS;
                                    joueur.skin = skin_perso;
                                }
                            }
                            precedent = SDL_GetTicks();
                        }
                    }
                    else if (ev.key.keysym.sym == SDLK_r)
                    {
                        if (!recommencer(&joueur, &carte, &entites, &attaque, est_level_1))
                        {
                            partie = 0;
                            if (menu_message(ecran, "IMPOSSIBLE DE RECOMMENCER") == -1)
                            {
                                application = 0;
                            }
                        }
                        else
                        {
                            etat_partie = PARTIE_EN_COURS;
                            joueur.skin = skin_perso;
                        }
                    }
                    else if (etat_partie == PARTIE_EN_COURS)
                    {
                        if (ev.key.keysym.sym == SDLK_j)
                        {
                            attaque_lancer(&attaque);
                        }
                    }
                }
            }

            if (!partie)
            {
                break;
            }

            Uint32 actuel = SDL_GetTicks();
            float dt = (float)(actuel - precedent) / 1000.0f;
            precedent = actuel;
            if (dt > DT_MAX)
            {
                dt = DT_MAX;
            }

            if (etat_partie == PARTIE_EN_COURS)
            {
                joueur_lire_clavier(&joueur, SDL_GetKeyState(NULL));
                joueur_mettre_a_jour(&joueur, &carte, dt);
                attaque_mettre_a_jour(&attaque, &joueur, entites, dt);
                entity_mettre_a_jour(entites, &joueur, &carte, dt);

                if (joueur.y >= carte_hauteur_pixels(&carte))
                {
                    joueur_changer_pv(&joueur, -joueur.pv);
                }

                etat_partie = entity_verifier_etat_partie(entites, &joueur);
            }

            camera_suivre(
                &camera,
                joueur.x + joueur.largeur / 2.0f,
                joueur.y + joueur.hauteur / 2.0f,
                carte_largeur_pixels(&carte),
                carte_hauteur_pixels(&carte));

            SDL_FillRect(ecran, NULL, SDL_MapRGB(ecran->format, 0x00, 0x4C, 0xFF));
            carte_dessiner(&carte, ecran, &camera);
            entity_dessiner_tout(entites, ecran, &camera);
            joueur_dessiner(&joueur, ecran, &camera);
            attaque_dessiner(&attaque, ecran, &camera);
            hud_dessiner_barre_vie(ecran, joueur.pv, joueur.pv_max);
            entity_dessiner_fin_partie(etat_partie, ecran);

            SDL_Flip(ecran);
            SDL_Delay(DELAI_IMAGE_MS);
        }

        entity_liberer_tout(&entites);
        carte_liberer(&carte);
    }

    joueur_liberer_sprites();
    entity_liberer_sprites();
    SDL_Quit();
    return EXIT_SUCCESS;
}