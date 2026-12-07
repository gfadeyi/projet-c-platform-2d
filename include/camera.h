#ifndef CAMERA_H
#define CAMERA_H

typedef struct {
    float x, y;
    int largeur, hauteur;
} Camera;

void camera_initialiser(Camera *camera, int largeur, int hauteur);

void camera_suivre(Camera *camera, float cible_x, float cible_y,
                   int largeur_niveau, int hauteur_niveau);

#endif
