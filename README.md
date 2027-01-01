# Mini dungeon-RPG

## Présentation

Mini dunjon est un mini jeu de rôle (RPG) développée en c++.
Le joueur incarne un aventurier qui doit explorer un donjon rempli de dangers, combattre des montres et progresser.
L'objectif est de survivre aux différents défis du donjonet d'atteindre la sortie.

Ce projet a été réalisé dans le bur de mettre en pratique les concepts de programmation orientée en c++.
Tel que l'encapsulation, l'héritage, le polymorphisme, les templates et l'utilisation de la STL.

## Fonctionnalités

Le jeu propose les fonctionnalités suivantes:

Combats contre différents monstres.
Système d'objets et d'équipements.
Gestion de l'inventaire.
Différents types de personnage.

Comment jouer ?

Le joueur doit progresser dans le donjon en affrontant les différents ennemis et en utilisant les différentes ressources à sa disposition.

Commandes
Touche  Action
z        Se déplacer vers le haut
q        Se déplacer vers la gauche
s        Se déplacer vers le bas
d        Se déplacer vers la droite
1-5      Utiliser les objets de l'inventaire
x        Quitter le jeu

## Technologies utilisées
C++ - Langage principal
Git - Gestion des versions
Github - Hébergement du projet
Visual Studio Code - Envrionnement de dévelloppement

## Installation
Prérequis
Un compilateur C++ (GCC, clang)
Git

Récupération du projet
```bash
git clone https://github.com/Bubu1le/RPG_Dunjon.git
```

Bibliothèque externe pour lire le fichier du niveau
```bash
sudo apt install nlohmann-json3-dev
```
Accédez ensuite au dossier :
```bash
cd RPG_Dunjon
```
Compilation
```bash
make
```

Exécution

Sous Linux :
```bash
./programme
```
## Architecture du projet

```text
MiniDungeonRPG/
│
├── src/
│   ├── Affichage.cpp
│   ├── Donjon.cpp
│   ├── Game.cpp
│   ├── Jauge.cpp
│   ├── main.cpp
│   ├── Monstres.cpp
│   ├── Objet.cpp
│   ├── Personnage.cpp
│   └── Position.cpp
│
├── include/
│   ├── Affichage.hpp
│   ├── aleatoire.hpp
│   ├── Donjon.hpp
│   ├── Game.hpp
│   ├── Inventaire.hpp
│   ├── Jauge.hpp
│   ├── Monstres.hpp
│   ├── Objet.hpp
│   ├── Personnage.hpp
│   └── Position.hpp
│
├── data/
│   ├── level_01.json
│
├── .gitignore
├── Makefile
└── README.md
```

# Améliorations possibles
- Affichage graphique
- Compatiblité windows
- Nouveaux objets + héros
- Nouveaux niveaux
- Possibilité de choisir une difficulté