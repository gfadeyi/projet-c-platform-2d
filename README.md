# Projet C - Platform 2D

Jeu de plateforme 2D écrit en C avec la bibliothèque SDL 1.2, inspiré de titres comme Mario ou Hollow Knight.
Projet final du cours de Langage C (ESGI, 2e année, 2026-2027).

## Le jeu

Fonctionnalités prévues dans le sujet, et leur état au rendu :

| Fonctionnalité | État |
| --- | --- |
| Déplacement du joueur : course, saut, gravité, collisions avec le niveau | Fait |
| Niveau en cases (tuiles) et caméra qui suit le joueur | Fait |
| Barre de vie (HUD) | Fait |
| Ennemis : patrouille, dégâts au contact | Fait |
| Combat : attaque du joueur, dégâts et invincibilité | Fait |
| Objectif de fin (drapeau) et écrans de victoire / défaite | Fait |
| Menu principal, choix du niveau et menu pause | Fait |
| Éditeur de cartes, sauvegarde et chargement des niveaux (`maps/`) | Fait |
| Sélection et personnalisation du personnage | À compléter |
| Système de plugins | À compléter |

## Contrôles

| Touche | Action |
| --- | --- |
| Flèches gauche / droite | Courir |
| Espace ou flèche haut | Sauter (appui court : petit saut, appui long : grand saut) |
| J | Attaquer |
| Échap ou P | Pause |
| R | Recommencer le niveau |
| Flèches haut / bas puis Entrée | Choisir dans le menu |

## Répartition des tâches

Pour garantir un travail équitable, la charge de chaque tâche est estimée en points de difficulté (1 = simple, 6 = gros morceau).

| Membre | Tâches | Charge estimée |
| --- | --- | --- |
| Gaël | **Moteur et joueur**<br>Boucle de jeu et gestion du temps (2)<br>Physique : gravité, saut, collisions avec la carte (5)<br>Caméra qui suit le joueur (2)<br>Affichage de la carte (2)<br>Joueur : contrôles et états courir / sauter / tomber (3)<br>Affichage des PV à l'écran (1) | 15 pts |
| Farmata | **Entités et combat**<br>Module commun de sprites et animations (3)<br>Combat : zones de coups, points de vie, dégâts, invincibilité (4)<br>IA des ennemis : patrouille, détection, poursuite (4)<br>Objets à ramasser, victoire et défaite (2)<br>Sélection et personnalisation du personnage (3) | 16 pts |
| Calvin | **Outils et interface**<br>Format des niveaux, chargement et sauvegarde (3)<br>Éditeur de cartes (6)<br>Système de plugins avec 1 ou 2 plugins d'exemple (4)<br>Menus principal et pause (2) | 15 pts |

Notes :

- La répartition s'applique au travail restant après le prototype du 18/11/2026 ; le code déjà écrit reste attribué à son auteur.
- Les structures partagées (`Entity`, `Joueur`, `Carte`) et les fonctions appelées entre modules sont définies en commun.
- La répartition est revue chaque semaine et ajustée si une tâche s'avère plus longue que prévu.

## Échéances

| Étape | Date |
| --- | --- |
| Prototype | mercredi 18/11/2026, 23h59 |
| Rendu final | mercredi 09/12/2026, 23h59 |
| Soutenance (15 min, 5 min chacun) | 10/12/2026 |

## Installation

Dépendances : le compilateur `gcc`, l'outil `make` et la bibliothèque SDL 1.2.

### Linux (Debian / Ubuntu)

```bash
sudo apt install build-essential libsdl1.2-dev
git clone https://github.com/gfadeyi/projet-c-platform-2d.git
cd projet-c-platform-2d
```

### Windows (MSYS2 + VS Code)

VS Code est seulement l'éditeur : le compilateur et SDL s'installent à part, avec MSYS2.

1. Installer MSYS2 depuis https://www.msys2.org en gardant le dossier proposé, `C:\msys64`.
   Les réglages VS Code du dépôt (`.vscode/`) utilisent ce chemin.
2. Ouvrir le terminal « MSYS2 UCRT64 » (menu Démarrer) et mettre MSYS2 à jour :

   ```bash
   pacman -Syu
   ```

   Si la fenêtre se ferme, la rouvrir et relancer la même commande.
3. Installer gcc, SDL 1.2, le débogueur gdb et make :

   ```bash
   pacman -S --needed mingw-w64-ucrt-x86_64-gcc mingw-w64-ucrt-x86_64-SDL mingw-w64-ucrt-x86_64-gdb make
   ```

4. Dans VS Code, installer l'extension « C/C++ » de Microsoft (`ms-vscode.cpptools`).
5. Cloner le dépôt, puis dans VS Code : Fichier > Ouvrir le dossier > `projet-c-platform-2d`
   (ce dossier précisément, sinon VS Code ne trouve pas les réglages `.vscode/`).

En cas de problème :

| Message | Cause |
| --- | --- |
| `make.exe` introuvable | MSYS2 n'est pas installé, ou pas dans `C:\msys64` |
| `SDL.h: No such file or directory` | Le paquet SDL n'est pas installé (étape 3) |
| Aucune tâche de build | Le mauvais dossier est ouvert dans VS Code (étape 5) |
| `SDL.dll` introuvable au lancement | Le jeu est lancé hors de VS Code : copier `C:\msys64\ucrt64\bin\SDL.dll` à côté de `platformer.exe` |

## Compilation

### Linux

```bash
make        # compile le jeu
make run    # compile puis lance le jeu
make clean  # supprime les fichiers générés
```

### Windows (VS Code)

| Action | Raccourci |
| --- | --- |
| Compiler | `Ctrl+Shift+B` |
| Lancer | `Ctrl+F5` |
| Lancer avec le débogueur | `F5` |

Le jeu s'ouvre dans une fenêtre de 800×600. Échap ou la croix le ferment.

## Architecture du code

Chaque module a un en-tête dans `include/` et son code dans `src/`.

| Module | Rôle | Auteur |
| --- | --- | --- |
| `main.c` | Fenêtre SDL, boucle de jeu (événements, mise à jour, dessin), pas de temps `dt` | Gaël (squelette), branchements de chacun |
| `config.h` | Constantes communes : taille de la fenêtre, taille des cases | Gaël |
| `joueur.c` | Joueur : contrôles, états, physique, collisions avec le niveau, dessin | Gaël |
| `carte.c` | Partie Gaël : niveau en cases, collisions avec les blocs, dessin, niveau de test. Partie Calvin : sauvegarde, chargement et vérification des fichiers de niveau | Gaël et Calvin |
| `camera.c` | Caméra qui suit le joueur sans sortir du niveau | Gaël |
| `hud.c` | Barre de vie | Gaël |
| `entites.c` | Ennemis et objets (liste chaînée), patrouille, combat, attaque du joueur | Farmata |
| `menu.c` | Menu principal, choix du niveau, menu pause, messages | Calvin |
| `editeur.c` | Éditeur de cartes | Calvin |

Une image du jeu, dans l'ordre : lire le clavier, mettre à jour le joueur (physique et collisions), l'attaque et les entités, placer la caméra, puis tout dessiner et afficher.

## Travailler à trois

- `main` doit toujours compiler : on ne pousse pas directement dessus
- Une branche par tâche : `feature/saut-joueur`, `fix/collision-sol`
- Une pull request relue par au moins un autre membre avant la fusion
- Des commits courts, au format Conventional Commits : `type: description` (voir le tableau ci-dessous)
- Chacun doit pouvoir expliquer le code dont il est l'auteur le jour de la soutenance

| Type | Usage | Exemple |
| --- | --- | --- |
| `feat` | Nouvelle fonctionnalité | `feat: ajouter le saut du joueur` |
| `fix` | Correction de bug | `fix: corriger le joueur qui traverse le sol` |
| `docs` | Documentation uniquement | `docs: décrire les contrôles dans le README` |
| `build` | Makefile, compilation | `build: ajouter la cible run` |
| `refactor` | Réorganisation du code sans changer son comportement | `refactor: déplacer les constantes dans config.h` |
| `chore` | Entretien divers (`.gitignore`, configuration) | `chore: ignorer les fichiers générés` |

```bash
git checkout main
git pull
git checkout -b feature/ma-fonctionnalite
# ... coder, tester ...
git add .
git commit -m "feat: ajouter le saut du joueur"
git push -u origin feature/ma-fonctionnalite
```

## Rapport : contribution de chacun

L'historique Git du dépôt permet de vérifier le travail de chaque membre (`git log --author=<nom>`).

### Gaël — moteur et joueur

Réalisé :

- Squelette du jeu : fenêtre SDL, boucle de jeu, Makefile, configuration VS Code et README.
- Pas de temps `dt` : les déplacements dépendent du temps écoulé et non du nombre d'images ; `dt` est plafonné à 0,05 s pour éviter un saut énorme après un ralentissement.
- Joueur : course, saut (petit ou grand selon la durée d'appui), gravité, états (immobile, course, saut, chute) et direction.
- Niveau en cases de 32 × 32 pixels, stocké dans un tableau alloué avec `malloc` et libéré à la fin.
- Collisions : le déplacement est appliqué axe par axe (horizontal puis vertical) ; si le joueur entre dans un bloc, il est recollé contre son bord. On sait ainsi s'il touche un mur, le sol ou le plafond. Le déplacement est découpé en petits pas de 16 pixels au maximum pour ne jamais traverser un bloc.
- Chute dans un trou : perte d'un point de vie et retour au point de départ.
- Le joueur démarre et réapparaît sur un bloc. Le bord supérieur du niveau bloque sa montée.
- Caméra centrée sur le joueur et bloquée aux bords du niveau.
- Barre de vie dont la couleur change selon les points de vie restants.
- Intégration : fusion des branches de chacun dans `main` et résolution des conflits.

### Farmata — entités et combat

Réalisé :

- Liste chaînée d'entités : gestion dynamique des ennemis, des objets et de l'objectif alloués avec `malloc` et libérés en fin de partie.
- Ennemis : déplacement en patrouille avec détection du vide et des murs sur la carte pour faire demi-tour sans tomber des plateformes.
- Système de combat (touche `J`) : zone d'attaque directionnelle avec durée active, délai de recharge, points de vie des ennemis et invincibilité temporaire après un coup (joueur et ennemis).
- Objets et fin de partie : ramassage de potions de soin pour récupérer des points de vie, validation du niveau au contact du drapeau et affichage des écrans de victoire et de défaite.
- Sprites et rendu : création des visuels pixel art (BMP 24 bits avec transparence) pour les 3 personnages jouables, les ennemis, le croissant tranchant et la potion, ainsi que le tracé du drapeau triangulaire.
- Sélection du personnage : ajout d'un écran dans le menu permettant de prévisualiser et choisir l'apparence du héros avant de lancer la partie (conservée lors des redémarrages).
- Intégration : chargement et libération des surfaces SDL, raccordement des entités et du combat dans la boucle principale, et fusion des branches dans `main`.

### Calvin — outils et interface

Réalisé :

_À compléter par Calvin._
