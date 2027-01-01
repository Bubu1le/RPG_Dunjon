# Mini dungeon-RPG

## Présentation

Mini dunjon est un mini jeu de rôle (RPG) développée en c++.
Le joueur incarne un aventurier qui doit explorer un donjon rempli de dangers, combattre des montres et progresser.
L'objectif est de survivre aux différents défis du donjonet d'atteindre la sortie.

Ce projet a été réalisé dans le bur de mettre en pratique les concepts de programmation orientée en c++.
Tel que l'encapsulation, l'héritage, le polymorphisme, les templates et l'utilisation de la STL.

## Fonctionnalités

### Le jeu propose les fonctionnalités suivantes:

Combats contre différents monstres.
Système d'objets et d'équipements.
Gestion de l'inventaire.
Différents types de personnage.

### Comment jouer ?

Le joueur doit progresser dans le donjon en affrontant les différents ennemis et en utilisant les différentes ressources à sa disposition.

### Commandes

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

## Prérequis
Pour compiler et exécuter le projet, il est nécessaire de disposer d'un environnement Linux (Ubuntu recommandée) à jour.

Les outils suivants sont nécessaires:
- **Ubuntu**: système d'exploitation à jour.
- **GGC** ou **Clang**: compilateur C++ compatible avec la norme c++17 minimum.
- **Make**: outil permettant d'automatiser la compilation du projet.
- **Git**: outil de gestion de versions permettant de récupérer le projet.
- **nlohmann-json**: bibliothèque C++ utilisée pour lire les fichiers JSON des niveaux.

### Installation des dépendances
Avant de commencer, mettre à jour la liste des paquets et le système:
```bash
sudo apt update
sudo apt upgrade -y
```

Installer les outils nécessaires à la compilation:
```bash
sudo apt install build-essential make git -y
```
Cette commande installe notamment GCC, G++, Make ainsi que les outils de compilation associés.

Installer la bibliothèque permettant de lire les fichiers JSON:
```bash
sudo apt install nlohmann-json3-dev -y
```

### Vérification du compilateur
Le projet nécessite un compilateur compatible avec **C++17 minimum**.

Pour vérifier la version de GCC:
```bash
g++ --version
```

Pour vérifier que le compilateur prend en charge C++17:
```bash
g++ -std=c++17 --version
```

Une fois ces dépendances installées, vous pouvez récupérer et compiler le projet.

## Installation

## Récupération du projet
```bash
git clone https://github.com/Bubu1le/RPG_Dunjon.git
```

## Accédez ensuite au dossier :
```bash
cd RPG_Dunjon
```

## Compilation
```bash
make
```

## Exécution

**Sous Linux**:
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