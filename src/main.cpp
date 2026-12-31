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
    game.afficherdonjon();
    game.deplacer(Direction::Est);
    game.afficherdonjon();
    return EXIT_SUCCESS;
}