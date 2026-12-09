#ifndef MENU_H
#define MENU_H

#include <SDL.h>
#include "carte.h"

typedef enum
{
    MENU_JOUER = 0,
    MENU_QUITTER = 1,
    MENU_EDITEUR = 2
} ChoixMenu;

typedef enum
{
    PAUSE_REPRENDRE = 0,
    PAUSE_RECOMMENCER = 1,
    PAUSE_QUITTER = 2,
    PAUSE_FERMER = 3
} ChoixPause;

ChoixMenu menu_executer(SDL_Surface *ecran);
ChoixPause menu_pause(SDL_Surface *ecran);
void menu_texte(SDL_Surface *ecran, const char *texte, int x, int y, int taille);
void menu_bouton(SDL_Surface *ecran, SDL_Rect bouton, const char *texte, int actif);
int menu_message(SDL_Surface *ecran, const char *message);
int menu_choisir_carte(SDL_Surface *ecran, char nom[TAILLE_NOM_CARTE], int creation);
int menu_saisir_nom(SDL_Surface *ecran, char nom[TAILLE_NOM_CARTE]);
int menu_choisir_perso(SDL_Surface *ecran);

#endif