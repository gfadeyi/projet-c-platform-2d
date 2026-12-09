#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>

#include "carte.h"
#include "config.h"

#define TEST_LARGEUR 25
#define TEST_HAUTEUR 18

int carte_creer(Carte *carte, int largeur, int hauteur)
{
    int i;

    carte->largeur = 0;
    carte->hauteur = 0;
    carte->cases = NULL;

    if (largeur <= 0 || hauteur <= 0)
    {
        return 0;
    }

    carte->cases = (int *)malloc(sizeof(int) * (size_t)largeur * (size_t)hauteur);
    if (carte->cases == NULL)
    {
        return 0;
    }
    carte->largeur = largeur;
    carte->hauteur = hauteur;

    for (i = 0; i < largeur * hauteur; i++)
    {
        carte->cases[i] = CASE_VIDE;
    }
    return 1;
}

void carte_liberer(Carte *carte)
{
    free(carte->cases);
    carte->cases = NULL;
    carte->largeur = 0;
    carte->hauteur = 0;
}

void carte_changer_case(Carte *carte, int colonne, int rangee, int valeur)
{
    if (colonne < 0 || colonne >= carte->largeur || rangee < 0 || rangee >= carte->hauteur)
    {
        return;
    }
    carte->cases[rangee * carte->largeur + colonne] = valeur;
}

static void poser_ligne_de_blocs(Carte *carte, int rangee, int colonne_debut, int colonne_fin)
{
    int colonne;
    for (colonne = colonne_debut; colonne <= colonne_fin; colonne++)
    {
        carte_changer_case(carte, colonne, rangee, CASE_SOLIDE);
    }
}

int carte_creer_niveau(Carte *carte, int numero)
{
    if (numero == 1)
    {
        /* LEVEL 1 */
        if (!carte_creer(carte, TEST_LARGEUR, TEST_HAUTEUR))
        {
            return 0;
        }
        poser_ligne_de_blocs(carte, 16, 0, 17);
        poser_ligne_de_blocs(carte, 17, 0, 17);
        poser_ligne_de_blocs(carte, 16, 21, TEST_LARGEUR - 1);
        poser_ligne_de_blocs(carte, 17, 21, TEST_LARGEUR - 1);
        poser_ligne_de_blocs(carte, 12, 3, 6);
        poser_ligne_de_blocs(carte, 9, 9, 12);
        poser_ligne_de_blocs(carte, 11, 14, 16);
        poser_ligne_de_blocs(carte, 15, 23, 24);
        return 1;
    }
    else if (numero == 2)
    {
        /* LEVEL 2 */
        if (!carte_creer(carte, 45, 19))
        {
            return 0;
        }
        poser_ligne_de_blocs(carte, 17, 0, 10);
        poser_ligne_de_blocs(carte, 18, 0, 10);

        poser_ligne_de_blocs(carte, 17, 14, 24);
        poser_ligne_de_blocs(carte, 18, 14, 24);
        poser_ligne_de_blocs(carte, 13, 17, 20);
        carte_changer_case(carte, 19, 16, CASE_ENNEMI);
        carte_changer_case(carte, 18, 12, CASE_GEMME);

        poser_ligne_de_blocs(carte, 15, 28, 30);
        poser_ligne_de_blocs(carte, 13, 32, 34);

        poser_ligne_de_blocs(carte, 16, 36, 44);
        poser_ligne_de_blocs(carte, 17, 36, 44);
        poser_ligne_de_blocs(carte, 18, 36, 44);
        carte_changer_case(carte, 39, 15, CASE_ENNEMI);
        carte_changer_case(carte, 42, 15, CASE_DRAPEAU);
        return 1;
    }
    else if (numero == 3)
    {
        /* LEVEL 3 */
        if (!carte_creer(carte, 65, 19))
        {
            return 0;
        }
        poser_ligne_de_blocs(carte, 17, 0, 7);
        poser_ligne_de_blocs(carte, 18, 0, 7);

        poser_ligne_de_blocs(carte, 16, 10, 12);
        poser_ligne_de_blocs(carte, 14, 15, 17);
        carte_changer_case(carte, 16, 12, CASE_GEMME);

        poser_ligne_de_blocs(carte, 14, 20, 24);
        carte_changer_case(carte, 22, 13, CASE_ENNEMI);

        poser_ligne_de_blocs(carte, 17, 27, 37);
        poser_ligne_de_blocs(carte, 18, 27, 37);
        carte_changer_case(carte, 30, 16, CASE_ENNEMI);
        carte_changer_case(carte, 35, 16, CASE_ENNEMI);

        poser_ligne_de_blocs(carte, 13, 31, 34);
        carte_changer_case(carte, 32, 12, CASE_GEMME);

        poser_ligne_de_blocs(carte, 15, 40, 42);
        poser_ligne_de_blocs(carte, 12, 45, 47);
        poser_ligne_de_blocs(carte, 10, 50, 52);

        poser_ligne_de_blocs(carte, 14, 55, 64);
        poser_ligne_de_blocs(carte, 15, 55, 64);
        poser_ligne_de_blocs(carte, 16, 55, 64);
        poser_ligne_de_blocs(carte, 17, 55, 64);
        poser_ligne_de_blocs(carte, 18, 55, 64);
        carte_changer_case(carte, 58, 13, CASE_ENNEMI);
        carte_changer_case(carte, 62, 13, CASE_DRAPEAU);
        return 1;
    }

    return 0;
}

int carte_creer_niveau_test(Carte *carte)
{
    return carte_creer_niveau(carte, 1);
}

static int lire_case(const Carte *carte, int colonne, int rangee)
{
    if (colonne < 0 || colonne >= carte->largeur || rangee < 0 || rangee >= carte->hauteur)
    {
        return CASE_VIDE;
    }
    return carte->cases[rangee * carte->largeur + colonne];
}

int carte_case_solide(const Carte *carte, int colonne, int rangee)
{
    if (colonne < 0 || colonne >= carte->largeur)
    {
        return 1;
    }
    return lire_case(carte, colonne, rangee) == CASE_SOLIDE;
}

static int numero_de_case(float pixels)
{
    int numero = (int)(pixels / TAILLE_TUILE);
    if (pixels < 0.0f && (float)(numero * TAILLE_TUILE) != pixels)
    {
        numero--;
    }
    return numero;
}

int carte_rectangle_touche_solide(const Carte *carte, float x, float y, int largeur, int hauteur)
{
    int colonne_debut = numero_de_case(x);
    int colonne_fin = numero_de_case(x + largeur - 0.01f);
    int rangee_debut = numero_de_case(y);
    int rangee_fin = numero_de_case(y + hauteur - 0.01f);
    int colonne;
    int rangee;

    for (rangee = rangee_debut; rangee <= rangee_fin; rangee++)
    {
        for (colonne = colonne_debut; colonne <= colonne_fin; colonne++)
        {
            if (carte_case_solide(carte, colonne, rangee))
            {
                return 1;
            }
        }
    }
    return 0;
}

int carte_largeur_pixels(const Carte *carte)
{
    return carte->largeur * TAILLE_TUILE;
}

int carte_hauteur_pixels(const Carte *carte)
{
    return carte->hauteur * TAILLE_TUILE;
}

void carte_dessiner(const Carte *carte, SDL_Surface *ecran, const Camera *camera)
{
    Uint32 terre = SDL_MapRGB(ecran->format, 120, 80, 40);
    Uint32 herbe = SDL_MapRGB(ecran->format, 60, 160, 60);
    int colonne_debut = numero_de_case(camera->x);
    int colonne_fin = numero_de_case(camera->x + camera->largeur) + 1;
    int rangee_debut = numero_de_case(camera->y);
    int rangee_fin = numero_de_case(camera->y + camera->hauteur) + 1;
    int colonne;
    int rangee;
    SDL_Rect bloc;
    SDL_Rect dessus;

    for (rangee = rangee_debut; rangee <= rangee_fin; rangee++)
    {
        for (colonne = colonne_debut; colonne <= colonne_fin; colonne++)
        {
            if (lire_case(carte, colonne, rangee) != CASE_SOLIDE)
            {
                continue;
            }
            bloc.x = (Sint16)(colonne * TAILLE_TUILE - (int)camera->x);
            bloc.y = (Sint16)(rangee * TAILLE_TUILE - (int)camera->y);
            bloc.w = TAILLE_TUILE;
            bloc.h = TAILLE_TUILE;
            SDL_FillRect(ecran, &bloc, terre);

            if (lire_case(carte, colonne, rangee - 1) != CASE_SOLIDE)
            {
                dessus = bloc;
                dessus.h = 6;
                SDL_FillRect(ecran, &dessus, herbe);
            }
        }
    }
}

void carte_initialiser(Carte *carte)
{
    carte_creer(carte, CARTE_COLONNES, CARTE_LIGNES);
}

int carte_nom_valide(const char *nom)
{
    int longueur = (int)strlen(nom);

    if (longueur == 0 || longueur >= TAILLE_NOM_CARTE)
    {
        return 0;
    }

    for (int i = 0; i < longueur; i++)
    {
        char c = nom[i];
        if (!((c >= 'a' && c <= 'z') || (c >= 'A' && c <= 'Z') || (c >= '0' && c <= '9') || c == '_' || c == '-'))
        {
            return 0;
        }
    }

    return 1;
}

int carte_chemin(const char *nom, char chemin[TAILLE_CHEMIN])
{
    if (!carte_nom_valide(nom))
    {
        return 0;
    }

    sprintf(chemin, "maps/%s.txt", nom);
    return 1;
}

int carte_lister(char noms[MAX_CARTES][TAILLE_NOM_CARTE])
{
    DIR *dossier = opendir("maps");
    struct dirent *entree;
    int nombre = 0;

    if (dossier == NULL)
    {
        return 0;
    }

    while ((entree = readdir(dossier)) != NULL && nombre < MAX_CARTES)
    {
        int longueur = (int)strlen(entree->d_name);

        if (longueur <= 4 || longueur - 4 >= TAILLE_NOM_CARTE)
        {
            continue;
        }

        if (strcmp(entree->d_name + longueur - 4, ".txt") != 0)
        {
            continue;
        }

        strncpy(noms[nombre], entree->d_name, longueur - 4);
        noms[nombre][longueur - 4] = '\0';

        if (carte_nom_valide(noms[nombre]))
        {
            nombre++;
        }
    }

    closedir(dossier);

    for (int i = 0; i < nombre; i++)
    {
        for (int j = i + 1; j < nombre; j++)
        {
            if (strcmp(noms[i], noms[j]) > 0)
            {
                char tmp[TAILLE_NOM_CARTE];
                strcpy(tmp, noms[i]);
                strcpy(noms[i], noms[j]);
                strcpy(noms[j], tmp);
            }
        }
    }

    return nombre;
}

int carte_sauvegarder(const Carte *carte, const char *chemin)
{
    FILE *fichier = fopen(chemin, "w");
    if (fichier == NULL)
    {
        return 0;
    }

    for (int l = 0; l < carte->hauteur; l++)
    {
        for (int c = 0; c < carte->largeur; c++)
        {
            int val = carte->cases[l * carte->largeur + c];
            char symbole = '.';

            if (val == CASE_SOLIDE)
            {
                symbole = '#';
            }
            else if (val == CASE_ENNEMI)
            {
                symbole = 'E';
            }
            else if (val == CASE_GEMME)
            {
                symbole = 'G';
            }
            else if (val == CASE_DRAPEAU)
            {
                symbole = 'D';
            }

            fputc(symbole, fichier);
        }
        fputc('\n', fichier);
    }

    fclose(fichier);
    return 1;
}

int carte_charger(Carte *carte, const char *chemin)
{
    FILE *fichier = fopen(chemin, "r");
    char texte[CARTE_COLONNES + 5];

    if (fichier == NULL)
    {
        return 0;
    }

    if (!carte_creer(carte, CARTE_COLONNES, CARTE_LIGNES))
    {
        fclose(fichier);
        return 0;
    }

    for (int l = 0; l < CARTE_LIGNES; l++)
    {
        if (fgets(texte, sizeof(texte), fichier) == NULL)
        {
            carte_liberer(carte);
            fclose(fichier);
            return 0;
        }

        int longueur = (int)strlen(texte);
        while (longueur > 0 && (texte[longueur - 1] == '\n' || texte[longueur - 1] == '\r'))
        {
            longueur--;
        }

        if (longueur != CARTE_COLONNES)
        {
            carte_liberer(carte);
            fclose(fichier);
            return 0;
        }

        for (int c = 0; c < CARTE_COLONNES; c++)
        {
            if (texte[c] == '#')
            {
                carte_changer_case(carte, c, l, CASE_SOLIDE);
            }
            else if (texte[c] == 'E')
            {
                carte_changer_case(carte, c, l, CASE_ENNEMI);
            }
            else if (texte[c] == 'G')
            {
                carte_changer_case(carte, c, l, CASE_GEMME);
            }
            else if (texte[c] == 'D')
            {
                carte_changer_case(carte, c, l, CASE_DRAPEAU);
            }
            else if (texte[c] == '.')
            {
                carte_changer_case(carte, c, l, CASE_VIDE);
            }
            else
            {
                carte_liberer(carte);
                fclose(fichier);
                return 0;
            }
        }
    }

    fclose(fichier);
    return 1;
}

int carte_ennemis_valides(const Carte *carte)
{
    for (int l = 0; l < carte->hauteur; l++)
    {
        for (int c = 0; c < carte->largeur; c++)
        {
            if (carte->cases[l * carte->largeur + c] == CASE_ENNEMI)
            {
                if (l < 1 || l >= carte->hauteur - 1)
                {
                    return 0;
                }

                if (carte->cases[(l + 1) * carte->largeur + c] != CASE_SOLIDE || carte->cases[(l - 1) * carte->largeur + c] != CASE_VIDE)
                {
                    return 0;
                }
            }
        }
    }

    return 1;
}

int carte_a_drapeau(const Carte *carte)
{
    for (int i = 0; i < carte->largeur * carte->hauteur; i++)
    {
        if (carte->cases[i] == CASE_DRAPEAU)
        {
            return 1;
        }
    }
    return 0;
}