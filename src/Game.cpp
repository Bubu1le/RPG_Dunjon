#include "../include/Game.hpp"

Game::Game(const std::string& filename): donjon_(filename) {
    int choix;
    position_ = donjon_.depart();

    std::cout << "Choisissez votre héro : " << std::endl;
    std::cout << "1- Paladin" << std::endl;
    std::cout << "2- Archer" << std::endl;
    std::cout << "3- Magicien" << std::endl;

    std::cin >> choix;
    
    // Permet de choisir et d'initialiser le bon héros
    switch(choix) {
        case 1:
            heroes = std::make_unique<Paladin>(10);
            break;
        case 2:
            heroes = std::make_unique<Archer>(0.2f, 0.3f);
            break;
        case 3:
            heroes = std::make_unique<Magicien>();
            break;
        default:
            throw std::invalid_argument("Choix invalide !");
            break;
    }
}

Etat Game::etat() const {
    if(position_ == donjon_.sortie())
        return Etat::Gagnee;
    if(!heroes->is_alive())
        return Etat::Perdue;
    return Etat::EnCours;
}

void Game::avancer(Position& p, Direction& d) {
    switch(d) {
        case Direction::Nord:
            p.ligne += 1;
            break;
        case Direction::Sud:
            p.ligne -= 1;
            break;
        case Direction::Ouest:
            p.colonne -= 1;
            break;
        case Direction::Est:
            p.colonne += 1;
            break;
    }
}

void Game::deplacer(Direction d) {
    Position next = voisine(position_, d);
    Tiletype tile = donjon_.symboleEn(next);

    // Teste de l'état de la partie
    if(etat() == Etat::Gagnee || etat() == Etat::Perdue)
        throw std::logic_error("La partie est terminé !");

    // Switch pour les différents types de cases
    switch(tile) {
        case Tiletype::Wall:
            std::cout << "Le personnage ne peut pas avancer c'est un mur !" << std::endl;
            break;
        case Tiletype::Monster:
            std::cout << "Le personnage fait face à un monstre il entame le combat !" << std::endl;
            break;
        case Tiletype::Object:
            std::cout << "Le personnage vient de trouver un objet !" << std::endl;
            break;
        default:
            donjon_.changer_valeur(position_, '.'); // Symbole ancienne position
            avancer(position_, d);
            donjon_.changer_valeur(position_, '@'); // Symbole nouvelle position
            position_ = next; // Changement de positon
            std::cout << "Le personnage a avancé" << std::endl;
            break;
    }
}

void Game::afficherdonjon() const {
    donjon_.afficher();
}