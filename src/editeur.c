#include "editeur.h"
#include "carte.h"
#include "menu.h"

#include <stdio.h>
#include <string.h>

#define CASE_EDITEUR 32
#define GRILLE_X 80
#define GRILLE_Y 100

static int enregistrer(SDL_Surface *ecran, const Carte *carte,
                       char *nom, int autre_nom, char *message)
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
        if (carte_ennemis_valides(carte)) {
            strcpy(message, "CARTE SAUVEGARDEE");
        } else {
            strcpy(message, "SAUVEGARDEE - VERIFIE LE SOL SOUS LES ENNEMIS");
        }
    } else {
        strcpy(message, "ECHEC DE SAUVEGARDE");
    }

    return 0;
}

static void dessiner_editeur(SDL_Surface *ecran, const Carte *carte,
                             const char *nom, int outil, const char *message)
{
    const char *textes[] = {"BLOC", "GOMME", "ENNEMI", "VIDER", "SAUVER"};
    const int outils[] = {CASE_SOLIDE, CASE_VIDE, CASE_ENNEMI};
    char titre[80];

    SDL_FillRect(ecran, NULL, SDL_MapRGB(ecran->format, 20, 26, 46));

    for (int i = 0; i < 5; i++) {
        SDL_Rect bouton = {(Sint16)(20 + i * 155), 10, 140, 44};
        menu_bouton(ecran, bouton, textes[i], i < 3 && outil == outils[i]);
    }

    snprintf(titre, sizeof(titre), "CARTE : %s", *nom ? nom : "SANS NOM");
    menu_texte(ecran, titre, 80, 68, 2);
    menu_texte(ecran, "R : RENOMMER - ECHAP : MENU", 450, 74, 1);

    SDL_Rect grille = {
        GRILLE_X,
        GRILLE_Y,
        CARTE_COLONNES * CASE_EDITEUR,
        CARTE_LIGNES * CASE_EDITEUR
    };
    SDL_FillRect(ecran, &grille, SDL_MapRGB(ecran->format, 80, 95, 120));

    for (int l = 0; l < CARTE_LIGNES; l++) {
        for (int c = 0; c < CARTE_COLONNES; c++) {
            SDL_Rect case_rect = {
                (Sint16)(GRILLE_X + c * CASE_EDITEUR),
                (Sint16)(GRILLE_Y + l * CASE_EDITEUR),
                CASE_EDITEUR - 1,
                CASE_EDITEUR - 1
            };

            int val = carte->cases[l * carte->largeur + c];
            Uint32 couleur = SDL_MapRGB(ecran->format, 20, 35, 65);

            if (val == CASE_SOLIDE) {
                couleur = SDL_MapRGB(ecran->format, 60, 160, 60);
            } else if (val == CASE_ENNEMI) {
                couleur = SDL_MapRGB(ecran->format, 230, 60, 60);
            }

            SDL_FillRect(ecran, &case_rect, couleur);
        }
    }

    if (message[0] != '\0') {
        menu_texte(ecran, message, 80, 585, 1);
    }

    SDL_Flip(ecran);
}

int editeur_executer(SDL_Surface *ecran, const char *nom_initial)
{
    Carte carte;
    SDL_Event ev;
    char nom[TAILLE_NOM_CARTE] = "";
    char chemin[TAILLE_CHEMIN];
    char message[120] = "";
    int outil = CASE_SOLIDE;

    if (nom_initial != NULL && *nom_initial != '\0') {
        if (!carte_chemin(nom_initial, chemin) || !carte_charger(&carte, chemin)) {
            return menu_message(ecran, "CARTE ABSENTE OU INVALIDE") == -1;
        }
        strcpy(nom, nom_initial);
    } else {
        carte_initialiser(&carte);
    }

    SDL_WM_SetCaption("Platform 2D : editeur", NULL);

    while (1) {
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) {
                carte_liberer(&carte);
                return 1;

            } else if (ev.type == SDL_KEYDOWN) {
                SDLKey touche = ev.key.keysym.sym;

                if (touche == SDLK_ESCAPE) {
                    carte_liberer(&carte);
                    return 0;
                } else if (touche == SDLK_r) {
                    if (enregistrer(ecran, &carte, nom, 1, message)) {
                        carte_liberer(&carte);
                        return 1;
                    }
                }

            } else if (ev.type == SDL_MOUSEBUTTONDOWN || ev.type == SDL_MOUSEMOTION) {
                int x, y, gauche, droite;

                if (ev.type == SDL_MOUSEBUTTONDOWN) {
                    x = ev.button.x;
                    y = ev.button.y;
                    gauche = ev.button.button == SDL_BUTTON_LEFT;
                    droite = ev.button.button == SDL_BUTTON_RIGHT;
                } else {
                    x = ev.motion.x;
                    y = ev.motion.y;
                    gauche = ev.motion.state & SDL_BUTTON(SDL_BUTTON_LEFT);
                    droite = ev.motion.state & SDL_BUTTON(SDL_BUTTON_RIGHT);
                }

                /* Clic sur les 5 boutons du haut */
                if (ev.type == SDL_MOUSEBUTTONDOWN && gauche && y >= 10 && y < 54) {
                    for (int i = 0; i < 5; i++) {
                        if (x >= 20 + i * 155 && x < 160 + i * 155) {
                            if (i == 0) {
                                outil = CASE_SOLIDE;
                            } else if (i == 1) {
                                outil = CASE_VIDE;
                            } else if (i == 2) {
                                outil = CASE_ENNEMI;
                            } else if (i == 3) {
                                carte_liberer(&carte);
                                carte_initialiser(&carte);
                                strcpy(message, "CARTE VIDEE");
                            } else if (i == 4 && enregistrer(ecran, &carte, nom, 0, message)) {
                                carte_liberer(&carte);
                                return 1;
                            }
                        }
                    }
                }

                /* Clic gauche (outil) ou droit (gomme) sur la grille */
                if ((gauche || droite)
                    && x >= GRILLE_X && y >= GRILLE_Y
                    && x < GRILLE_X + CARTE_COLONNES * CASE_EDITEUR
                    && y < GRILLE_Y + CARTE_LIGNES * CASE_EDITEUR) {

                    int c = (x - GRILLE_X) / CASE_EDITEUR;
                    int l = (y - GRILLE_Y) / CASE_EDITEUR;
                    int valeur = droite ? CASE_VIDE : outil;
                    int pos = l * carte.largeur + c;

                    if (valeur == CASE_ENNEMI
                        && (l < 1 || l >= CARTE_LIGNES - 1
                            || carte.cases[pos] == CASE_SOLIDE
                            || carte.cases[(l + 1) * carte.largeur + c] != CASE_SOLIDE
                            || carte.cases[(l - 1) * carte.largeur + c] != CASE_VIDE)) {
                        strcpy(message, "ENNEMI : METS DU SOL DESSOUS ET DU VIDE AU-DESSUS");
                    } else if (carte.cases[pos] != valeur) {
                        carte.cases[pos] = valeur;
                        message[0] = '\0';
                    }
                }
            }
        }

        dessiner_editeur(ecran, &carte, nom, outil, message);
        SDL_Delay(16);
    }
}