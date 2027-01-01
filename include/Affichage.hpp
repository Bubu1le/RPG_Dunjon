#ifndef AFFICHAGE_HPP
#define AFFICHAGE_HPP

#include<iostream>
#include<string>
#include<sys/ioctl.h>
#include<unistd.h>
#include<termios.h>
#include "./Donjon.hpp"
#include "./Inventaire.hpp"
#include "./Position.hpp"

#define RESET   "\033[0m"

class Affichage {
    public:
        // Terminal
        void tailleTerminal(Position& p);
        void desactiverTerminal(termios& original);
        void reactiverTerminal(termios& original);
        void effacerConsole();
        void placerCurseur(const Position& p) const;

        // Affichage boite
        void dessinerHorizontal(const Position& p, int taille) const;
        void dessinerVertical(Position& p, int taille);
        void dessinerBoite(Position& p, int hauteur, int largeur);

        // Affichage information
        void afficherMessage(const std::string& message, int hauteur) const;
        void afficherCarte(Position& p, const Donjon& donjon, const Position& positon) const;
        void afficherInventaire(const Inventaire<std::unique_ptr<Objet>, 5>& inventaire, int largeur) const;

        // Zone d'affichage
        void zoneCommande(Position& p, int hauteur, int largeur);
        void zoneInstruction(Position& p, int largeur);
        void zoneInventaire(Position& p, const Inventaire<std::unique_ptr<Objet>, 5>& inventaire, int largeur);
        void zoneMessage(int hauteur, int largeur);
        void zoneCarte(Position& p, const Donjon& donjon, const Position& position);
};

#endif