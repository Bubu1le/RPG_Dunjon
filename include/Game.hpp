#ifndef GAME_HPP
#define GAME_HPP

#include<string>
#include<memory>
#include<iostream>
#include<stdexcept>
#include "./Donjon.hpp"
#include "./Monstres.hpp"
#include "./Position.hpp"
#include "./Affichage.hpp"
#include "./Personnage.hpp"

const std::map<char, Direction> touches = {
    {'z', Direction::Nord},
    {'q', Direction::Ouest},
    {'s', Direction::Sud},
    {'d', Direction::Est}
};

enum class Etat {
    EnCours,
    Gagnee,
    Perdue
};

class Game {
    public:
        Game(const std::string& filename);
        Etat etat() const;
        std::string deplacer(const Direction& d);
        std::string combattre(const Direction& d);
        void jouerTerminal(int hauteur, int largeur);
        const Donjon& donjon() const;
        const Position& position() const;
    private:
        Donjon donjon_;
        Position position_;
        Affichage affichage_;
        std::unique_ptr<Heros> heroes;
};

#endif