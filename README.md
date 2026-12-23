# my_world

Un monde en blocs, à la première personne, écrit en C avec la CSFML. On s'y promène, on casse et on pose des blocs, on plante des arbres, et tout est sauvegardé.

La CSFML ne sait dessiner qu'en 2D : **toute la 3D est faite à la main**, sans moteur de jeu ni code OpenGL.

![Le monde généré, avec ses collines et ses arbres](docs/monde.jpg)

## Ce qu'on peut faire

- Explorer un monde sans bord, créé au fur et à mesure qu'on avance
- Marcher, sauter et tomber, avec gravité et collisions
- Casser et poser des blocs : herbe, pierre, bois, planches, feuilles
- Planter une pousse, qui devient aussitôt un arbre
- Reprendre sa carte plus tard, ou en créer plusieurs

## Lancer le jeu

Il faut Linux, un compilateur C, `make` et la CSFML 2.

```bash
sudo apt install build-essential libcsfml-dev   # Ubuntu 24.04
make CC=gcc
./my_world            # carte « default »
./my_world ma_carte   # ouvre ou crée la carte « ma_carte »
```

Le jeu se lance depuis la racine du projet, car il lit le dossier `assets/`. Le `Makefile` utilise par défaut `epiclang`, le compilateur d'Epitech : `CC=gcc` permet de s'en passer.

## Commandes

| Touche | Action |
|---|---|
| `Z` `Q` `S` `D` | Se déplacer |
| Souris | Regarder autour de soi |
| `Espace` | Sauter |
| Clic gauche | Casser le bloc visé |
| Clic droit | Poser le bloc choisi, ou planter une pousse |
| Molette | Changer de bloc |
| `R` | Revenir au point de départ |
| `Échap` | Sauvegarder et quitter |

## Comment ça marche

- **Affichage 3D** : chaque coin de bloc est tourné selon le regard du joueur, puis projeté sur l'écran. Les blocs sont triés du plus loin au plus proche avant d'être dessinés.
- **Faces inutiles ignorées** : une face cachée par un autre bloc, tournée de l'autre côté ou hors de l'écran n'est pas dessinée.
- **Textures** : chaque face est découpée en 9 morceaux, pour limiter la déformation due à la perspective.
- **Relief** : la hauteur du terrain vient d'un bruit calculé à partir des coordonnées. Un même endroit donne donc toujours le même relief.
- **Monde par morceaux** : le terrain est découpé en zones de 16 × 16 blocs. Seules les 9 zones autour du joueur restent en mémoire, les autres sont écrites sur le disque.
- **Bloc visé** : un rayon part du regard du joueur et avance de bloc en bloc jusqu'au premier obstacle.
- **Ajouter un bloc** : un dossier dans `assets/items/` avec ses images et un fichier vide `.is_block` suffit, sans toucher au code.

```text
src/
├── camera/     déplacements, gravité, collisions
├── renderer/   projection 3D vers l'écran
├── world/      zones, blocs, sauvegarde
├── registry/   chargement des blocs et objets
├── ui/         barre d'objets, viseur, main
└── utils/      tri, relief, position des arbres
```

![Des arbres sur les collines](docs/arbres.jpg)

## Auteurs

Projet de première année à Epitech (2026), réalisé par [geod-dev](https://github.com/geod-dev) et [William Rouviere](https://github.com/Willi363363).
