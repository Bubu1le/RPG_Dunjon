#ifndef GAME_HPP
#define GAME_HPP

#include<string>
#include<memory>
#include<iostream>
#include<unistd.h>
#include<termios.h>
#include<stdexcept>
#include<sys/ioctl.h>
#include "./Donjon.hpp"
#include "./Monstres.hpp"
#include "./Position.hpp"
#include "./Personnage.hpp"

// #---------------------------------------------------------------------------------#
// #        Couleurs                                                                 #
// #---------------------------------------------------------------------------------#
#define RESET   "\033[0m"
#define RED     "\033[31m"
#define GREEN   "\033[32m"
#define YELLOW  "\033[33m"
#define BLUE    "\033[34m"
#define CYAN    "\033[36m"
#define WHITE   "\033[37m"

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
        void avancer(Position& p, const Direction& d);
        std::string combattre(const Direction& d);
        void jouer(int hauteur);
        void afficherCarte(Position& p) const;
    private:
        Donjon donjon_;
        Position position_;
        std::unique_ptr<Heros> heroes;
};


// #---------------------------------------------------------------------------------#
// #        Fonctions affichage console                                              #
// #---------------------------------------------------------------------------------#
void placerCurseur(const Position& p);

void effacerConsole();

void desactiverTerminal(termios& original);

void reactiverTerminal(termios& original);

void tailleTerminal(Position& p);

void dessinerHorizontal(const Position& p, int taille);

void dessinerVertical(Position& p, int taille);

void dessinerBoite(Position& p, int hauteur, int largeur);

void zoneCommande(Position& p, int hauteur, int largeur);

void zoneInstruction(Position& p, int largeur);

void zoneMessage(int hauteur, int largeur);

void afficherMessage(std::string& message, int hauteur);

void zoneCarte(Position& p, const Game& g);

#endif