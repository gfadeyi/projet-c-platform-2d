#include "editeur.h"
#include "carte.h"
#include "menu.h"

#include <stdio.h>
#include <string.h>

#define CASE_EDITEUR 32
#define GRILLE_X 80
#define GRILLE_Y 100

static int enregistrer(SDL_Surface *ecran, const Carte *carte,
                       char *nom, int autre_nom,
                       int *modifie, char *message)
{
    char choisi[TAILLE_NOM_CARTE];
    char chemin[TAILLE_CHEMIN];

    if (*nom == '\0' || autre_nom) {
        int resultat = menu_saisir_nom(ecran, choisi);

        if (resultat == -1) {
            return 1;
        }

        if (resultat == 0) {
            return 0;
        }
    } else {
        strcpy(choisi, nom);
    }

    carte_chemin(choisi, chemin);

    if (carte_sauvegarder(carte, chemin)) {
        strcpy(nom, choisi);
        *modifie = 0;

        if (carte_ennemis_valides(carte)) {
            strcpy(message, "CARTE SAUVEGARDEE");
        } else {
            strcpy(
                message,
                "SAUVEGARDEE - VERIFIE LE SOL SOUS LES ENNEMIS"
            );
        }
    } else {
        strcpy(
            message,
            "ECHEC DE SAUVEGARDE - VERIFIE LE DOSSIER MAPS"
        );
    }

    return 0;
}

static void dessiner_editeur(SDL_Surface *ecran,
                             const Carte *carte,
                             const char *nom,
                             char outil,
                             const char *message)
{
    const char *textes[] = {
        "BLOC", "GOMME", "ENNEMI", "SAUVER"
    };

    const char outils[] = {'#', '.', 'E'};
    char titre[80];

    SDL_FillRect(
        ecran, NULL, SDL_MapRGB(ecran->format, 20, 26, 46)
    );

    for (int i = 0; i < 4; i++) {
        SDL_Rect bouton = {
            (Sint16)(20 + i * 190), 10, 170, 44
        };

        menu_bouton(
            ecran,
            bouton,
            textes[i],
            i < 3 && outil == outils[i]
        );
    }

    snprintf(
        titre, sizeof(titre),
        "CARTE : %s", *nom ? nom : "SANS NOM"
    );

    menu_texte(ecran, titre, 80, 65, 2);

    menu_texte(
        ecran,
        "1 BLOC - 2 GOMME - 3 ENNEMI - S SAUVER - F2 AUTRE NOM - C CHARGER - N VIDER - ECHAP MENU",
        80, 86, 1
    );

    SDL_Rect grille = {
        GRILLE_X,
        GRILLE_Y,
        CARTE_COLONNES * CASE_EDITEUR,
        CARTE_LIGNES * CASE_EDITEUR
    };

    SDL_FillRect(
        ecran, &grille,
        SDL_MapRGB(ecran->format, 80, 95, 120)
    );

    for (int l = 0; l < CARTE_LIGNES; l++) {
        for (int c = 0; c < CARTE_COLONNES; c++) {
            SDL_Rect case_rect = {
                (Sint16)(GRILLE_X + c * CASE_EDITEUR),
                (Sint16)(GRILLE_Y + l * CASE_EDITEUR),
                CASE_EDITEUR - 1,
                CASE_EDITEUR - 1
            };

            Uint32 couleur =
                SDL_MapRGB(ecran->format, 20, 35, 65);

            if (carte->cases[l][c] == '#') {
                couleur = SDL_MapRGB(ecran->format, 60, 160, 60);
            }

            if (carte->cases[l][c] == 'E') {
                couleur = SDL_MapRGB(ecran->format, 230, 60, 60);
            }

            SDL_FillRect(ecran, &case_rect, couleur);
        }
    }

    menu_texte(ecran, message, 20, 586, 1);

    SDL_Flip(ecran);
}

int editeur_executer(SDL_Surface *ecran, const char *nom_initial)
{
    Carte carte;
    SDL_Event ev;
    SDLKey confirmation = SDLK_UNKNOWN;

    char nom[TAILLE_NOM_CARTE] = "";
    char chemin[TAILLE_CHEMIN];

    char message[120] =
        "CLIC GAUCHE : OUTIL CHOISI - CLIC DROIT : EFFACER";

    char outil = '#';
    int modifie = 0;

    carte_initialiser(&carte);

    if (nom_initial != NULL && *nom_initial != '\0') {
        if (!carte_chemin(nom_initial, chemin)
            || !carte_charger(&carte, chemin)) {

            return menu_message(
                ecran, "CARTE ABSENTE OU INVALIDE"
            ) == -1;
        }

        strcpy(nom, nom_initial);
    }

    SDL_WM_SetCaption("Tranch - o : editeur", NULL);

    while (1) {
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) {
                if (!modifie || confirmation == SDLK_q) {
                    return 1;
                }

                confirmation = SDLK_q;

                strcpy(
                    message,
                    "NON SAUVEGARDE - S POUR SAUVER OU RECLIQUER LA CROIX POUR QUITTER"
                );

            } else if (ev.type == SDL_KEYDOWN) {
                SDLKey touche = ev.key.keysym.sym;

                if (touche == SDLK_1) {
                    outil = '#';
                }

                if (touche == SDLK_2) {
                    outil = '.';
                }

                if (touche == SDLK_3) {
                    outil = 'E';
                }

                if (touche == SDLK_s || touche == SDLK_F2) {
                    if (enregistrer(
                            ecran, &carte, nom,
                            touche == SDLK_F2,
                            &modifie, message)) {
                        return 1;
                    }

                    confirmation = SDLK_UNKNOWN;

                } else if (touche == SDLK_ESCAPE
                           || touche == SDLK_c
                           || touche == SDLK_n) {

                    if (modifie && confirmation != touche) {
                        confirmation = touche;

                        strcpy(
                            message,
                            "NON SAUVEGARDE - S POUR SAUVER OU REPETER LA TOUCHE POUR ABANDONNER"
                        );

                    } else if (touche == SDLK_ESCAPE) {
                        return 0;

                    } else if (touche == SDLK_c) {
                        confirmation = SDLK_UNKNOWN;

                        if (*nom
                            && carte_chemin(nom, chemin)
                            && carte_charger(&carte, chemin)) {

                            modifie = 0;
                            strcpy(message, "CARTE RECHARGEE");
                        } else {
                            strcpy(
                                message,
                                "AUCUNE SAUVEGARDE A CHARGER"
                            );
                        }

                    } else {
                        carte_initialiser(&carte);
                        modifie = 1;
                        confirmation = SDLK_UNKNOWN;

                        strcpy(
                            message,
                            "CARTE VIDEE - F2 POUR SAUVER SOUS UN AUTRE NOM"
                        );
                    }
                }

            } else if (ev.type == SDL_MOUSEBUTTONDOWN
                       || ev.type == SDL_MOUSEMOTION) {

                int x, y, gauche, droite;

                if (ev.type == SDL_MOUSEBUTTONDOWN) {
                    x = ev.button.x;
                    y = ev.button.y;

                    gauche =
                        ev.button.button == SDL_BUTTON_LEFT;

                    droite =
                        ev.button.button == SDL_BUTTON_RIGHT;

                } else {
                    x = ev.motion.x;
                    y = ev.motion.y;

                    gauche =
                        ev.motion.state & SDL_BUTTON(SDL_BUTTON_LEFT);

                    droite =
                        ev.motion.state & SDL_BUTTON(SDL_BUTTON_RIGHT);
                }

                if (ev.type == SDL_MOUSEBUTTONDOWN
                    && gauche && y >= 10 && y < 54) {

                    for (int i = 0; i < 4; i++) {
                        if (x >= 20 + i * 190
                            && x < 190 + i * 190) {

                            if (i == 0) {
                                outil = '#';
                            }

                            if (i == 1) {
                                outil = '.';
                            }

                            if (i == 2) {
                                outil = 'E';
                            }

                            if (i == 3 && enregistrer(
                                    ecran, &carte, nom, 0,
                                    &modifie, message)) {
                                return 1;
                            }

                            confirmation = SDLK_UNKNOWN;
                        }
                    }
                }

                if ((gauche || droite)
                    && x >= GRILLE_X && y >= GRILLE_Y
                    && x < GRILLE_X + CARTE_COLONNES * CASE_EDITEUR
                    && y < GRILLE_Y + CARTE_LIGNES * CASE_EDITEUR) {

                    int c = (x - GRILLE_X) / CASE_EDITEUR;
                    int l = (y - GRILLE_Y) / CASE_EDITEUR;

                    char valeur = droite ? '.' : outil;

                    if (valeur == 'E'
                        && (l < 1 || l >= CARTE_LIGNES - 1
                            || carte.cases[l][c] == '#'
                            || carte.cases[l + 1][c] != '#'
                            || carte.cases[l - 1][c] != '.')) {

                        strcpy(
                            message,
                            "ENNEMI : CASE VIDE AU-DESSUS DU SOL AVEC UNE CASE VIDE AU-DESSUS DE LUI"
                        );

                    } else if (carte.cases[l][c] != valeur) {
                        carte.cases[l][c] = valeur;

                        modifie = 1;
                        confirmation = SDLK_UNKNOWN;

                        strcpy(
                            message,
                            "CARTE MODIFIEE - PENSE A SAUVEGARDER"
                        );
                    }
                }
            }
        }

        dessiner_editeur(ecran, &carte, nom, outil, message);

        SDL_Delay(16);
    }
}