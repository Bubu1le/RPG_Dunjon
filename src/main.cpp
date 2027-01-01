#include "../include/Personnage.hpp"
#include "../include/Affichage.hpp"
#include "../include/Position.hpp"
#include "../include/Donjon.hpp"
#include "../include/Game.hpp"

#include<iostream>
#include<memory>
#include<string>
#include<cassert>

int main() {/*
    int choix;
    std::cout << "Choissiez votre affichage :" << std::endl;
    std::cout << "1- Jouer dans le terminal" << std::endl;
    std::cout << "2- Jouer avec affichage graphique" << std::endl;
    std::cin >> choix;*/
    Game game("./data/level_01.json");
    Affichage affichage;

    Position p{1, 1}, taille;
    affichage.tailleTerminal(taille);

    affichage.dessinerBoite(p, taille.ligne, taille.colonne);
    affichage.zoneCarte(p, game.donjon(), game.position());
    game.jouerTerminal(taille.ligne, taille.colonne);
    return EXIT_SUCCESS;
}