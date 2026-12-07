#include "carte.h"

#include <stdio.h>
#include <string.h>
#include <dirent.h>

void carte_initialiser(Carte *carte)
{
    for (int l = 0; l < CARTE_LIGNES; l++) {
        for (int c = 0; c < CARTE_COLONNES; c++) {
            carte->cases[l][c] = '.';
        }
    }
}

int carte_nom_valide(const char *nom)
{
    size_t longueur = strlen(nom);

    if (longueur == 0 || longueur >= TAILLE_NOM_CARTE) {
        return 0;
    }

    for (size_t i = 0; i < longueur; i++) {
        char c = nom[i];

        if (!((c >= 'a' && c <= 'z')
              || (c >= 'A' && c <= 'Z')
              || (c >= '0' && c <= '9')
              || c == '_' || c == '-')) {
            return 0;
        }
    }

    return 1;
}

int carte_chemin(const char *nom, char chemin[TAILLE_CHEMIN])
{
    if (!carte_nom_valide(nom)) {
        return 0;
    }

    snprintf(chemin, TAILLE_CHEMIN, "maps/%s.txt", nom);

    return 1;
}

int carte_lister(char noms[MAX_CARTES][TAILLE_NOM_CARTE])
{
    DIR *dossier = opendir("maps");
    struct dirent *entree;
    int nombre = 0;

    if (dossier == NULL) {
        return 0;
    }

    while ((entree = readdir(dossier)) != NULL
           && nombre < MAX_CARTES) {

        size_t longueur = strlen(entree->d_name);

        if (longueur <= 4
            || longueur - 4 >= TAILLE_NOM_CARTE) {
            continue;
        }

        if (strcmp(entree->d_name + longueur - 4, ".txt") != 0) {
            continue;
        }

        memcpy(noms[nombre], entree->d_name, longueur - 4);
        noms[nombre][longueur - 4] = '\0';

        if (carte_nom_valide(noms[nombre])) {
            nombre++;
        }
    }

    closedir(dossier);

    for (int i = 0; i < nombre; i++) {
        for (int j = i + 1; j < nombre; j++) {
            if (strcmp(noms[i], noms[j]) > 0) {
                char temporaire[TAILLE_NOM_CARTE];

                strcpy(temporaire, noms[i]);
                strcpy(noms[i], noms[j]);
                strcpy(noms[j], temporaire);
            }
        }
    }

    return nombre;
}

int carte_sauvegarder(const Carte *carte, const char *chemin)
{
    FILE *fichier = fopen(chemin, "w");

    if (fichier == NULL) {
        return 0;
    }

    for (int l = 0; l < CARTE_LIGNES; l++) {
        for (int c = 0; c < CARTE_COLONNES; c++) {
            if (fputc(carte->cases[l][c], fichier) == EOF) {
                fclose(fichier);
                return 0;
            }
        }

        if (fputc('\n', fichier) == EOF) {
            fclose(fichier);
            return 0;
        }
    }

    return fclose(fichier) == 0;
}

int carte_charger(Carte *carte, const char *chemin)
{
    FILE *fichier = fopen(chemin, "r");
    Carte copie;
    char texte[CARTE_COLONNES + 3];

    if (fichier == NULL) {
        return 0;
    }

    for (int l = 0; l < CARTE_LIGNES; l++) {
        if (fgets(texte, sizeof(texte), fichier) == NULL) {
            fclose(fichier);
            return 0;
        }

        size_t longueur = strlen(texte);

        if (longueur > 0 && texte[longueur - 1] == '\n') {
            longueur--;
        }

        if (longueur > 0 && texte[longueur - 1] == '\r') {
            longueur--;
        }

        if (longueur != CARTE_COLONNES) {
            fclose(fichier);
            return 0;
        }

        for (int c = 0; c < CARTE_COLONNES; c++) {
            if (texte[c] != '.'
                && texte[c] != '#'
                && texte[c] != 'E') {
                fclose(fichier);
                return 0;
            }

            copie.cases[l][c] = texte[c];
        }
    }

    if (fgetc(fichier) != EOF || ferror(fichier)) {
        fclose(fichier);
        return 0;
    }

    if (fclose(fichier) != 0) {
        return 0;
    }

    *carte = copie;

    return 1;
}

int carte_ennemis_valides(const Carte *carte)
{
    for (int l = 0; l < CARTE_LIGNES; l++) {
        for (int c = 0; c < CARTE_COLONNES; c++) {
            if (carte->cases[l][c] == 'E') {
                if (l < 1 || l >= CARTE_LIGNES - 1) {
                    return 0;
                }

                if (carte->cases[l + 1][c] != '#'
                    || carte->cases[l - 1][c] != '.') {
                    return 0;
                }
            }
        }
    }

    return 1;
}

void carte_dessiner(SDL_Surface *ecran, const Carte *carte)
{
    SDL_Rect bloc = {0, 0, TAILLE_CASE, TAILLE_CASE};
    Uint32 vert = SDL_MapRGB(ecran->format, 60, 160, 60);

    for (int l = 0; l < CARTE_LIGNES; l++) {
        for (int c = 0; c < CARTE_COLONNES; c++) {
            if (carte->cases[l][c] == '#') {
                bloc.x = c * TAILLE_CASE;
                bloc.y = l * TAILLE_CASE;

                SDL_FillRect(ecran, &bloc, vert);
            }
        }
    }
}