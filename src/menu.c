#include "menu.h"
#include "joueur.h"

#include <stdio.h>
#include <string.h>

static const char ALPHABET[] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789-_: .";

static const unsigned char LETTRES[][7] = {
    {14,17,17,31,17,17,17}, {30,17,17,30,17,17,30}, {14,17,16,16,16,17,14},
    {30,17,17,17,17,17,30}, {31,16,16,30,16,16,31}, {31,16,16,30,16,16,16},
    {14,17,16,23,17,17,15}, {17,17,17,31,17,17,17}, {31,4,4,4,4,4,31},
    {7,2,2,2,18,18,12},     {17,18,20,24,20,18,17}, {16,16,16,16,16,16,31},
    {17,27,21,21,17,17,17}, {17,25,21,19,17,17,17}, {14,17,17,17,17,17,14},
    {30,17,17,30,16,16,16}, {14,17,17,17,21,18,13}, {30,17,17,30,20,18,17},
    {15,16,16,14,1,1,30},   {31,4,4,4,4,4,4},       {17,17,17,17,17,17,14},
    {17,17,17,17,17,10,4},  {17,17,17,21,21,21,10}, {17,17,10,4,10,17,17},
    {17,17,10,4,4,4,4},     {31,1,2,4,8,16,31},
    {14,17,19,21,25,17,14}, {4,12,4,4,4,4,14},      {14,17,1,2,4,8,31},
    {30,1,1,14,1,1,30},     {2,6,10,18,31,2,2},     {31,16,16,30,1,1,30},
    {14,16,16,30,17,17,14}, {31,1,2,4,8,8,8},       {14,17,17,14,17,17,14},
    {14,17,17,15,1,1,14},
    {0,0,0,31,0,0,0},       {0,0,0,0,0,0,31},       {0,4,4,0,4,4,0},
    {0,0,0,0,0,0,0},        {0,0,0,0,0,4,4}
};

static char en_majuscule(char c)
{
    if (c >= 'a' && c <= 'z') {
        return c - 'a' + 'A';
    }
    return c;
}

static int caractere_autorise(char c)
{
    return (c >= 'a' && c <= 'z')
        || (c >= 'A' && c <= 'Z')
        || (c >= '0' && c <= '9')
        || c == '-' || c == '_';
}

void menu_texte(SDL_Surface *ecran, const char *texte, int x, int y, int taille)
{
    SDL_Rect pixel = {0, 0, taille, taille};
    Uint32 blanc = SDL_MapRGB(ecran->format, 255, 255, 255);

    for (int i = 0; texte[i] != '\0'; i++) {
        char lettre = en_majuscule(texte[i]);
        int index = 0;

        while (ALPHABET[index] != '\0' && ALPHABET[index] != lettre) {
            index++;
        }

        if (ALPHABET[index] == '\0') {
            continue;
        }

        for (int l = 0; l < 7; l++) {
            for (int c = 0; c < 5; c++) {
                if (LETTRES[index][l] & (1 << (4 - c))) {
                    pixel.x = x + (i * 6 + c) * taille;
                    pixel.y = y + l * taille;
                    SDL_FillRect(ecran, &pixel, blanc);
                }
            }
        }
    }
}

static void texte_centre(SDL_Surface *ecran, const char *texte, int y, int taille)
{
    int largeur = (int)strlen(texte) * 6 * taille - taille;
    menu_texte(ecran, texte, (ecran->w - largeur) / 2, y, taille);
}

static void fond(SDL_Surface *ecran)
{
    SDL_FillRect(ecran, NULL, SDL_MapRGB(ecran->format, 20, 26, 46));
}

void menu_bouton(SDL_Surface *ecran, SDL_Rect bouton, const char *texte, int actif)
{
    Uint32 bord = actif
        ? SDL_MapRGB(ecran->format, 255, 215, 80)
        : SDL_MapRGB(ecran->format, 80, 95, 130);

    SDL_FillRect(ecran, &bouton, bord);

    bouton.x += 3;
    bouton.y += 3;
    bouton.w -= 6;
    bouton.h -= 6;

    SDL_FillRect(ecran, &bouton, SDL_MapRGB(ecran->format, 35, 45, 75));

    int largeur = (int)strlen(texte) * 12 - 2;
    menu_texte(
        ecran,
        texte,
        bouton.x + (bouton.w - largeur) / 2,
        bouton.y + (bouton.h - 14) / 2,
        2
    );
}

int menu_message(SDL_Surface *ecran, const char *message)
{
    SDL_Event ev;

    while (1) {
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) {
                return -1;
            }
            if (ev.type == SDL_KEYDOWN
                && (ev.key.keysym.sym == SDLK_RETURN || ev.key.keysym.sym == SDLK_ESCAPE)) {
                return 0;
            }
        }

        fond(ecran);
        texte_centre(ecran, message, 250, 2);
        texte_centre(ecran, "ENTREE OU ECHAP POUR REVENIR", 320, 2);
        SDL_Flip(ecran);
        SDL_Delay(16);
    }
}

ChoixMenu menu_executer(SDL_Surface *ecran)
{
    int selection = 0;
    SDL_Event ev;

    const char *textes[] = {"JOUER", "EDITEUR DE CARTE", "QUITTER"};
    const ChoixMenu choix[] = {MENU_JOUER, MENU_EDITEUR, MENU_QUITTER};

    SDL_WM_SetCaption("Tranch - o", NULL);

    while (1) {
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) {
                return MENU_QUITTER;
            }
            if (ev.type == SDL_KEYDOWN) {
                if (ev.key.keysym.sym == SDLK_UP) {
                    selection = (selection + 2) % 3;
                } else if (ev.key.keysym.sym == SDLK_DOWN) {
                    selection = (selection + 1) % 3;
                } else if (ev.key.keysym.sym == SDLK_RETURN) {
                    return choix[selection];
                } else if (ev.key.keysym.sym == SDLK_ESCAPE) {
                    return MENU_QUITTER;
                }
            }
        }

        fond(ecran);
        texte_centre(ecran, "TRANCH - O", 100, 6);

        for (int i = 0; i < 3; i++) {
            SDL_Rect bouton = {(Sint16)((ecran->w - 400) / 2), (Sint16)(220 + i * 90), 400, 60};
            menu_bouton(ecran, bouton, textes[i], selection == i);
        }

        texte_centre(ecran, "FLECHES : CHOISIR - ENTREE : VALIDER", 530, 2);
        SDL_Flip(ecran);
        SDL_Delay(16);
    }
}

ChoixPause menu_pause(SDL_Surface *ecran)
{
    int selection = 0;
    SDL_Event ev;

    const char *textes[] = {"REPRENDRE", "RECOMMENCER", "QUITTER"};
    const ChoixPause choix[] = {PAUSE_REPRENDRE, PAUSE_RECOMMENCER, PAUSE_QUITTER};

    while (1) {
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) {
                return PAUSE_FERMER;
            }
            if (ev.type == SDL_KEYDOWN) {
                if (ev.key.keysym.sym == SDLK_UP) {
                    selection = (selection + 2) % 3;
                } else if (ev.key.keysym.sym == SDLK_DOWN) {
                    selection = (selection + 1) % 3;
                } else if (ev.key.keysym.sym == SDLK_RETURN) {
                    return choix[selection];
                } else if (ev.key.keysym.sym == SDLK_ESCAPE || ev.key.keysym.sym == SDLK_p) {
                    return PAUSE_REPRENDRE;
                }
            }
        }

        fond(ecran);
        texte_centre(ecran, "PAUSE", 100, 6);

        for (int i = 0; i < 3; i++) {
            SDL_Rect bouton = {(Sint16)((ecran->w - 400) / 2), (Sint16)(220 + i * 90), 400, 60};
            menu_bouton(ecran, bouton, textes[i], selection == i);
        }

        texte_centre(ecran, "FLECHES : CHOISIR - ENTREE : VALIDER", 530, 2);
        SDL_Flip(ecran);
        SDL_Delay(16);
    }
}

int menu_choisir_carte(SDL_Surface *ecran, char nom[TAILLE_NOM_CARTE], int creation)
{
    char noms[MAX_CARTES][TAILLE_NOM_CARTE];
    int nombre = carte_lister(noms);
    int nb_fixes = creation ? 1 : 3; /* 1 pour "NOUVELLE CARTE", 3 pour "LEVEL 1/2/3" */
    int total = nombre + nb_fixes;
    int selection = 0;
    int confirmation_suppr = 0;
    SDL_Event ev;

    while (1) {
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) {
                return -1;
            }
            if (ev.type == SDL_KEYDOWN) {
                SDLKey touche = ev.key.keysym.sym;

                if (touche == SDLK_ESCAPE) {
                    return 0;
                } else if (touche == SDLK_UP) {
                    selection = (selection + total - 1) % total;
                    confirmation_suppr = 0;
                } else if (touche == SDLK_DOWN) {
                    selection = (selection + 1) % total;
                    confirmation_suppr = 0;
                } else if ((touche == SDLK_DELETE || touche == SDLK_BACKSPACE) && selection >= nb_fixes) {
                    if (!confirmation_suppr) {
                        confirmation_suppr = 1;
                    } else {
                        char chemin[TAILLE_CHEMIN];
                        if (carte_chemin(noms[selection - nb_fixes], chemin)) {
                            remove(chemin);
                            nombre = carte_lister(noms);
                            total = nombre + nb_fixes;
                            if (selection >= total) {
                                selection = total - 1;
                            }
                        }
                        confirmation_suppr = 0;
                    }
                } else if (touche == SDLK_RETURN) {
                    if (selection < nb_fixes) {
                        if (creation) {
                            nom[0] = '\0';
                        } else {
                            sprintf(nom, "LEVEL %d", selection + 1);
                        }
                    } else {
                        strcpy(nom, noms[selection - nb_fixes]);
                    }
                    return 1;
                }
            }
        }

        fond(ecran);
        texte_centre(ecran, creation ? "CREER OU EDITER" : "CHOISIR UN NIVEAU", 40, 4);
        texte_centre(
            ecran,
            confirmation_suppr
                ? "CONFIRMER : RAPPUIE SUR SUPPR POUR EFFACER"
                : "FLECHES : DEFILER - ENTREE : VALIDER - SUPPR : EFFACER",
            95,
            1
        );

        int debut = selection >= 8 ? selection - 7 : 0;

        for (int i = debut; i < total && i < debut + 8; i++) {
            char libelle[64];
            if (i < nb_fixes) {
                if (creation) {
                    strcpy(libelle, "NOUVELLE CARTE");
                } else {
                    snprintf(libelle, sizeof(libelle), "PREDEFINI : LEVEL %d", i + 1);
                }
            } else {
                snprintf(libelle, sizeof(libelle), "PERSO : %s", noms[i - nb_fixes]);
            }

            SDL_Rect bouton = {40, (Sint16)(135 + (i - debut) * 48), 720, 40};
            menu_bouton(ecran, bouton, libelle, i == selection);
        }

        SDL_Flip(ecran);
        SDL_Delay(16);
    }
}

int menu_saisir_nom(SDL_Surface *ecran, char nom[TAILLE_NOM_CARTE])
{
    SDL_Event ev;
    int ancien_unicode = SDL_EnableUNICODE(1);
    int resultat = 0;
    int termine = 0;
    int remplacement = 0;
    const char *message = "LETTRES CHIFFRES TIRET OU UNDERSCORE";

    nom[0] = '\0';

    while (!termine) {
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) {
                resultat = -1;
                termine = 1;
                break;
            }
            if (ev.type != SDL_KEYDOWN) {
                continue;
            }

            SDLKey touche = ev.key.keysym.sym;
            int longueur = (int)strlen(nom);

            if (touche == SDLK_ESCAPE) {
                termine = 1;
                break;
            } else if (touche == SDLK_RETURN) {
                if (!carte_nom_valide(nom)) {
                    message = "ENTRE UN NOM AVANT DE VALIDER";
                } else {
                    char chemin[TAILLE_CHEMIN];
                    carte_chemin(nom, chemin);

                    FILE *f = fopen(chemin, "r");
                    int existe = (f != NULL);
                    if (f != NULL) {
                        fclose(f);
                    }

                    if (existe && !remplacement) {
                        remplacement = 1;
                        message = "EXISTE DEJA : ENTREE POUR REMPLACER";
                    } else {
                        resultat = 1;
                        termine = 1;
                        break;
                    }
                }
            } else if (touche == SDLK_BACKSPACE) {
                if (longueur > 0) {
                    nom[longueur - 1] = '\0';
                }
                remplacement = 0;
                message = "LETTRES CHIFFRES TIRET OU UNDERSCORE";
            } else if (ev.key.keysym.unicode < 128 && longueur < TAILLE_NOM_CARTE - 1) {
                char c = (char)ev.key.keysym.unicode;
                if (caractere_autorise(c)) {
                    nom[longueur] = c;
                    nom[longueur + 1] = '\0';
                    remplacement = 0;
                    message = "LETTRES CHIFFRES TIRET OU UNDERSCORE";
                }
            }
        }

        if (termine) {
            break;
        }

        fond(ecran);
        texte_centre(ecran, "NOM DE LA CARTE", 130, 4);
        texte_centre(ecran, nom, 260, 3);
        texte_centre(ecran, message, 360, 2);
        texte_centre(ecran, "ENTREE : VALIDER - ECHAP : ANNULER", 420, 2);
        SDL_Flip(ecran);
        SDL_Delay(16);
    }

    SDL_EnableUNICODE(ancien_unicode);
    return resultat;
}

int menu_choisir_perso(SDL_Surface *ecran)
{
    int selection = 0;
    SDL_Event ev;
    const char *noms[] = {"PERSO 1", "PERSO 2", "PERSO 3"};

    while (1) {
        while (SDL_PollEvent(&ev)) {
            if (ev.type == SDL_QUIT) {
                return -2;
            }
            if (ev.type == SDL_KEYDOWN) {
                SDLKey touche = ev.key.keysym.sym;
                if (touche == SDLK_ESCAPE) {
                    return -1;
                } else if (touche == SDLK_LEFT || touche == SDLK_UP) {
                    selection = (selection + 2) % 3;
                } else if (touche == SDLK_RIGHT || touche == SDLK_DOWN) {
                    selection = (selection + 1) % 3;
                } else if (touche == SDLK_RETURN) {
                    return selection;
                }
            }
        }

        fond(ecran);
        texte_centre(ecran, "CHOISIR UN PERSONNAGE", 80, 3);

        for (int i = 0; i < 3; i++) {
            int x_carte = 110 + i * 200;
            SDL_Surface *apercu = joueur_obtenir_apercu(i);

            if (apercu != NULL) {
                SDL_Rect pos_sprite = {
                    (Sint16)(x_carte + (180 - apercu->w) / 2),
                    220,
                    0,
                    0
                };
                SDL_BlitSurface(apercu, NULL, ecran, &pos_sprite);
            }

            SDL_Rect bouton = {(Sint16)x_carte, 300, 180, 55};
            menu_bouton(ecran, bouton, noms[i], selection == i);
        }

        texte_centre(ecran, "FLECHES : CHOISIR - ENTREE : JOUER - ECHAP : RETOUR", 500, 2);
        SDL_Flip(ecran);
        SDL_Delay(16);
    }
}