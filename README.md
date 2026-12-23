# GTA PARIS 64 — prototype libdragon

Ce dépôt est le **prototype de départ** de GTA PARIS 64 pour Nintendo 64.
Il dessine une petite scène urbaine vue du dessus et permet de déplacer une
voiture avec la croix directionnelle. Le bouton A accélère.

## Ce que contient cette version

- Projet C avec `libdragon.h`
- Initialisation vidéo, RDP et manette
- Boucle de jeu
- Décor parisien stylisé (rues, immeubles, fenêtres)
- Voiture du joueur et quelques véhicules de circulation

## Compiler

Ce projet nécessite une installation fonctionnelle du SDK **libdragon** et
de sa toolchain MIPS, comme dans le tutoriel vidéo fourni.

Dans un terminal configuré pour libdragon :

```sh
make
```

Le résultat attendu est :

```text
build/gta_paris_64.z64
```

Puis ouvre le fichier `.z64` dans un émulateur N64 compatible ou teste-le sur
matériel réel avec ton dispositif de flashcart.

## Commandes

| Manette N64 | Action |
|---|---|
| Croix haut / bas / gauche / droite | Déplacer la voiture |
| A | Accélérer |

## État et limites

Ceci est une **base jouable 2D**, pas encore un GTA 3D complet. La ville,
les collisions, les missions, la police, les véhicules et la caméra 3D
seront développés par étapes. Le rendu utilise des rectangles RDP pour
valider d'abord le cycle d'affichage et les contrôles.

L'environnement de création utilisé pour préparer ces fichiers ne contient
pas la toolchain libdragon/MIPS : aucun binaire `.z64` compilé n'est donc
fourni dans cette archive. Il faudra compiler avec le SDK installé.
