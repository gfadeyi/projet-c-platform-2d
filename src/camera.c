#include "camera.h"

void camera_initialiser(Camera *camera, int largeur, int hauteur)
{
    camera->x = 0.0f;
    camera->y = 0.0f;
    camera->largeur = largeur;
    camera->hauteur = hauteur;
}

static float garder_entre_zero_et(float valeur, float maximum)
{
    if (maximum < 0.0f) {
        return 0.0f;
    }
    if (valeur < 0.0f) {
        return 0.0f;
    }
    if (valeur > maximum) {
        return maximum;
    }
    return valeur;
}

void camera_suivre(Camera *camera, float cible_x, float cible_y,
                   int largeur_niveau, int hauteur_niveau)
{
    camera->x = cible_x - camera->largeur / 2.0f;
    camera->y = cible_y - camera->hauteur / 2.0f;

    camera->x = garder_entre_zero_et(camera->x, (float)(largeur_niveau - camera->largeur));
    camera->y = garder_entre_zero_et(camera->y, (float)(hauteur_niveau - camera->hauteur));
}
