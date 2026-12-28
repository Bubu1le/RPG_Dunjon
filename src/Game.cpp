#include "../include/Game.hpp"

Game::Game(const std::string& filename) {
    int choix;
    donjon_(filename);
    position_ = donjon.depart();

    std::cout << "Choisissez votre héro : " << std::endl;
    std::cout << "1- Paladin" << std::endl;
    std::cout << "2- Archer" << std::endl;
    std::cout << "3- Magicien" << std::endl;

    std::cin >> choix;
    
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
    if(position_ == donjon.sortie())
        return Etat::Gagnee;
    if(!heroes.is_alive())
        return Etat::Perdue;
    return Etat::EnCours;
}