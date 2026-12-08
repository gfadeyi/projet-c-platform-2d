#include "editeur.h"
#include "carte.h"
#include "menu.h"

#include <stdio.h>
#include <string.h>

#define CASE_EDITEUR      24
#define COLONNES_VISIBLES 30
#define GRILLE_X          40
#define GRILLE_Y          95

static int enregistrer(SDL_Surface *ecran, const Carte *carte,
                       char *nom, int autre_nom, char *message)
{
    char choisi[TAILLE_NOM_CARTE];
    char chemin[TAILLE_CHEMIN];

    if (!carte_a_drapeau(carte)) {
        strcpy(message, "PLACE UN DRAPEAU AVANT DE SAUVER");
        return 0;
    }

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
                             const char *nom, int outil, int decalage_x,
                             const char *message)
{
    const char *textes[] = {"BLOC", "GOMME", "ENNEMI", "GEMME", "DRAPEAU", "VIDER", "SAUVER"};
    const int outils[] = {CASE_SOLIDE, CASE_VIDE, CASE_ENNEMI, CASE_GEMME, CASE_DRAPEAU};
    char titre[80];

    SDL_FillRect(ecran, NULL, SDL_MapRGB(ecran->format, 20, 26, 46));

    for (int i = 0; i < 7; i++) {
        SDL_Rect bouton = {(Sint16)(11 + i * 112), 10, 106, 42};
        menu_bouton(ecran, bouton, textes[i], i < 5 && outil == outils[i]);
    }

    snprintf(titre, sizeof(titre), "CARTE : %s", *nom ? nom : "SANS NOM");
    menu_texte(ecran, titre, 40, 64, 2);
    menu_texte(ecran, "FLECHES : DEFILER - R : RENOMMER - ECHAP : MENU", 380, 70, 1);

    SDL_Rect grille = {
        GRILLE_X,
        GRILLE_Y,
        COLONNES_VISIBLES * CASE_EDITEUR,
        CARTE_LIGNES * CASE_EDITEUR
    };
    SDL_FillRect(ecran, &grille, SDL_MapRGB(ecran->format, 80, 95, 120));

    for (int l = 0; l < CARTE_LIGNES; l++) {
        for (int cv = 0; cv < COLONNES_VISIBLES; cv++) {
            int c = cv + decalage_x;
            SDL_Rect case_rect = {
                (Sint16)(GRILLE_X + cv * CASE_EDITEUR),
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
            } else if (val == CASE_GEMME) {
                couleur = SDL_MapRGB(ecran->format, 240, 210, 40);
            } else if (val == CASE_DRAPEAU) {
                couleur = SDL_MapRGB(ecran->format, 40, 220, 220);
            }

            SDL_FillRect(ecran, &case_rect, couleur);
        }
    }

    if (message[0] != '\0') {
        menu_texte(ecran, message, 40, 568, 2);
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
    int decalage_x = 0;

    if (nom_initial != NULL && *nom_initial != '\0') {
        if (!carte_chemin(nom_initial, chemin) || !carte_charger(&carte, chemin)) {
            return menu_message(ecran, "CARTE ABSENTE OU INVALIDE") == -1;
        }
        strcpy(nom, nom_initial);
    } else {
        carte_initialiser(&carte);
    }

    SDL_WM_SetCaption("Tranch - o : editeur", NULL);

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
                } else if (touche == SDLK_LEFT && decalage_x > 0) {
                    decalage_x--;
                } else if (touche == SDLK_RIGHT && decalage_x < CARTE_COLONNES - COLONNES_VISIBLES) {
                    decalage_x++;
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

                /* Clic sur les 7 boutons du haut */
                if (ev.type == SDL_MOUSEBUTTONDOWN && gauche && y >= 10 && y < 52) {
                    for (int i = 0; i < 7; i++) {
                        if (x >= 11 + i * 112 && x < 117 + i * 112) {
                            if (i == 0) {
                                outil = CASE_SOLIDE;
                            } else if (i == 1) {
                                outil = CASE_VIDE;
                            } else if (i == 2) {
                                outil = CASE_ENNEMI;
                            } else if (i == 3) {
                                outil = CASE_GEMME;
                            } else if (i == 4) {
                                outil = CASE_DRAPEAU;
                            } else if (i == 5) {
                                carte_liberer(&carte);
                                carte_initialiser(&carte);
                                strcpy(message, "CARTE VIDEE");
                            } else if (i == 6 && enregistrer(ecran, &carte, nom, 0, message)) {
                                carte_liberer(&carte);
                                return 1;
                            }
                        }
                    }
                }

                /* Clic gauche (outil) ou droit (gomme) sur la grille */
                if ((gauche || droite)
                    && x >= GRILLE_X && y >= GRILLE_Y
                    && x < GRILLE_X + COLONNES_VISIBLES * CASE_EDITEUR
                    && y < GRILLE_Y + CARTE_LIGNES * CASE_EDITEUR) {

                    int c = (x - GRILLE_X) / CASE_EDITEUR + decalage_x;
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
                        /* 1 seul drapeau max : on efface l'ancien s'il existe */
                        if (valeur == CASE_DRAPEAU) {
                            for (int i = 0; i < carte.largeur * carte.hauteur; i++) {
                                if (carte.cases[i] == CASE_DRAPEAU) {
                                    carte.cases[i] = CASE_VIDE;
                                }
                            }
                        }
                        carte.cases[pos] = valeur;
                        message[0] = '\0';
                    }
                }
            }
        }

        dessiner_editeur(ecran, &carte, nom, outil, decalage_x, message);
        SDL_Delay(16);
    }
}