#ifndef GAME_HPP
#define GAME_HPP

#include<string>
#include<memory>
#include<stdexcept>
#include "./Donjon.hpp"
#include "./Position.hpp"
#include "./Personnage.hpp"

enum class Etat {
    EnCours,
    Gagnee,
    Perdue
};

class Game {
    public:
        Game(const std::string& filename);
        Etat etat() const;
        void deplacer(Direction d);
        void avancer(Position& p, Direction& d);
        void afficherdonjon() const;
    private:
        Donjon donjon_;
        Position position_;
        std::unique_ptr<Heros> heroes;
};

#endif