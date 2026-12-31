#include "../include/Personnage.hpp"
#include "../include/Position.hpp"
#include "../include/Donjon.hpp"
#include "../include/Game.hpp"

#include<iostream>
#include<memory>
#include<string>
#include<cassert>

int main() {
    Game game("./data/level_01.json");

    Position p{1, 1}, taille;
    tailleTerminal(taille);

    dessinerBoite(p, taille.ligne, taille.colonne);
    zoneCarte(p, game);
    game.jouer(taille.ligne);
    return EXIT_SUCCESS;
}