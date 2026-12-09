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
| Sélection et personnalisation du personnage | Fait |
| Système de plugins | Non Fait |
| IA des ennemis | Non Fait |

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

**Réalisé (atteinte des objectifs de la roadmap) :**

- **Liste chaînée d'entités (`entites.h` / `entites.c`) :** gestion dynamique des ennemis, objets et objectifs via une structure générique `Entity` typée par une énumération (`TypeEntite` : `ENT_ENNEMI`, `ENT_OBJET`, `ENT_OBJECTIF`), allouée avec `malloc` et libérée proprement en fin de partie (`entity_liberer_tout`).
- **IA et déplacement des ennemis :** patrouille horizontale avec détection anticipée du vide (absence de bloc solide sous les pieds) et des murs sur la grille de la carte (`carte_case_solide`) pour faire demi-tour sans tomber des plateformes.
- **Système de combat (`AttaqueJoueur`, touche `J`) :** déclenchement d'une zone de coup directionnelle (`SDL_Rect`) avec durée active, délai de recharge, gestion des points de vie des ennemis et invincibilité temporaire après impact (joueur et ennemis) avec clignotement visuel.
- **Objets et conditions de fin de partie (`EtatPartie`) :** ramassage de potions de soin pour restaurer les PV, validation du niveau au contact du drapeau (`PARTIE_VICTOIRE`), défaite à 0 PV (`PARTIE_DEFAITE`) et affichage des écrans de fin.
- **Sprites pixel art et rendu SDL 1.2 :** création des visuels au format BMP 24 bits (`assets/`) avec gestion de la transparence par couleur clé magenta (`SDL_SetColorKey`) pour les 3 personnages jouables, les ennemis, le croissant d'attaque et la potion, ainsi que le dessin du drapeau triangulaire.
- **Sélection du personnage (`menu.c` / `joueur.c`) :** ajout d'un écran dans le menu permettant de prévisualiser les 3 sprites et de choisir l'apparence du héros avant de lancer une partie (choix conservé lors des redémarrages avec `R` ou depuis la pause).

**Organisation du code, concepts C et optimisations :**

- **Architecture modulaire :** séparation stricte entre les données et la logique des entités (`entites.c`), l'état et l'affichage du joueur (`joueur.c`), l'interface (`menu.c`) et la boucle principale (`main.c`), ce qui a permis de développer en parallèle sans bloquer l'équipe.
- **Optimisation mémoire et robustesse :** les surfaces `SDL_Surface` des sprites sont chargées une seule fois au démarrage du programme (`entity_charger_sprites`, `joueur_charger_sprites`) et libérées à la fermeture, plutôt qu'à chaque image ou relance de niveau. Chaque allocation (`malloc`) et chargement d'image (`SDL_LoadBMP`) est contrôlé (`!= NULL`) avec un affichage géométrique de secours (`SDL_FillRect`) pour éviter tout crash si un fichier est absent.
- **Algorithmique :** utilisation de collisions entre boîtes englobantes (AABB) pour les dégâts, les attaques et le ramassage d'objets, et conversion des coordonnées pixels en indices de grille (`x / TAILLE_TUILE`) pour anticiper les rebords de plateformes en temps constant $O(1)$.

**Difficultés rencontrées et solutions :**

- **Gestion des collisions de patrouille :** les ennemis sortaient initialement des plateformes et flottaient dans le vide ; le passage de la `Carte` à `entity_mettre_a_jour` a permis de tester la case située devant leurs pieds avant chaque déplacement.
- **Intégration Git en équipe :** résolution des conflits de fusion dans `main.c` lors du raccordement entre le menu, l'éditeur de cartes et le système d'entités, et harmonisation du format des fichiers `.bmp` (export en 24 bits sans couche alpha pour la compatibilité SDL 1.2).

**Lien avec la formation ESGI et bilan personnel :**

- Ce projet a permis d'appliquer concrètement les notions étudiées en cours de Langage C : pointeurs, allocation dynamique (`malloc`/`free`), structures, énumérations, compilation séparée (`Makefile`) et utilisation d'une bibliothèque externe (SDL 1.2), ainsi que le travail collaboratif sous Git (branches `feature/*` et Pull Requests).
- La gestion du temps sur la fin du projet a demandé de prioriser les fonctionnalités essentielles, mais voir les mécaniques de jeu, les collisions et nos propres visuels fonctionner ensemble a rendu ce projet très concret et formateur.

**Note (éléments non implémentés par manque de temps) :**

- **Animations multi-images :** les personnages, ennemis et attaques utilisent des sprites directionnels fixes (gauche/droite) plutôt que des cycles d'animation complets selon l'état (`course`, `saut`, `chute`, `attaque`).
- **IA et physique verticale des ennemis :** les ennemis patrouillent uniquement à l'horizontale sur leur plateforme de départ sans gravité ni poursuite active du joueur.
- **Effets complémentaires :** absence d'effet de recul (*knockback*) lors des coups et d'effets sonores.

### Calvin — outils et interface

Réalisé :

### Calvin — outils et interface

Réalisé :

- **Format et gestion des niveaux (`carte.c`)** : création du format texte `.txt` dans le dossier `maps/` (`#` pour les blocs, `E` pour les ennemis, `G` pour les gemmes, `D` pour le drapeau, `.` pour le vide). Fonctions de sauvegarde, chargement, listage trié par ordre alphabétique (`dirent.h`), validation des noms de fichiers et vérification des règles avant lancement (présence d'un drapeau, ennemis bien posés sur un bloc solide avec du vide au-dessus).
- **Niveaux prédéfinis** : ajout des niveaux `LEVEL 2` (45 × 19) et `LEVEL 3` (65 × 19) dans une fonction unique `carte_creer_niveau` afin d'éviter les doublons et de profiter du défilement de la caméra.
- **Éditeur de cartes (`editeur.c`)** : éditeur en 40 × 19 cases avec placement à la souris (blocs, ennemis, gemmes, drapeau unique obligatoire), défilement horizontal aux flèches, remise à zéro de la grille et renommage (`R`).
- **Menus et interface (`menu.c`)** : menu principal, sélection de niveau (niveaux prédéfinis protégés + cartes perso avec double confirmation avant suppression), saisie du nom de carte, écran de messages et menu pause (`Échap` / `P`). Pour éviter d'ajouter `SDL_ttf`, l'affichage du texte repose sur une petite police 5 × 7 pixels codée à la main avec des masques binaires.
- **Notions du cours utilisées** : découpage en modules (`.h`/`.c`), structures et énumérations (`ChoixMenu`, `ChoixPause`), manipulation de fichiers (`fopen`, `fgets`, `fputc`), lecture de dossier (`opendir`/`readdir`), opérations binaires pour la police et gestion mémoire avec la carte dynamique (`malloc`/`free`).
- **Difficulté rencontrée** : au départ, mon éditeur et mes sauvegardes utilisaient un tableau 2D fixe, alors que le moteur de Gaël utilisait un tableau 1D alloué dynamiquement (`int *cases`) de taille variable. J'ai dû adapter tout l'éditeur et le chargement pour utiliser la même structure `Carte`, puis ajouter le défilement horizontal quand on est passé à des cartes de 40 colonnes.
- **Organisation Git** : développement sur ma propre branche (`feature/outils-interface`) avec des commits réguliers, puis fusion dans `main` après vérification avec le groupe.
- **Bilan personnel** : ce projet m'a permis de mettre en pratique le C sur un vrai programme complet au lieu d'exercices et de mieux comprendre le travail en équipe avec Git. Le résultat le plus satisfaisant reste d'avoir réussi à coder un jeu en C ! Et de surtout voir nos propres niveaux tourner directement dans le jeu.



## Difficultés et ajustements par rapport à la roadmap

Quelques choix prévus dans la roadmap initiale ont été adaptés en cours de route :

- **Passage de SDL 2 à SDL 1.2 (sans `SDL_ttf`)** : SDL 1.2 s'est révélée plus simple et plus rapide à installer et configurer pour tout le groupe (MSYS2). Cela nous a évité de perdre du temps et de nous concentrer sur le jeu.
- **Système de plugins (`.so` / `dlopen`) et grille de collisions non réalisés** : par manque de temps avant la date limite, nous avons préféré sécuriser un jeu stable, complet et sans crash plutôt que de rajouter des fonctionnalités à moitié finies. Comme indiqué dans notre roadmap, les plugins étaient la partie la plus risquée et ont donc été laissés en bonus.
- **IA simplifiée et pas de dash** : les ennemis gèrent la patrouille, la gravité et les dégâts au contact, ce qui suffisait pour rendre les niveaux jouables et cohérents avec l'éditeur.
- **Rééquilibrage des tâches** : Calvin a repris les menus initialement prévus pour Farmata, et Farmata a repris le système de combat initialement prévu pour Gaël, afin de garder une charge équilibrée entre nous trois.