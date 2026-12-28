#include "../include/Personnage.hpp"
#include "../include/Position.hpp"
#include "../include/Donjon.hpp"

#include<iostream>
#include<memory>
#include<string>
#include<cassert>

int main() {
    Paladin H_paladin(5);
    H_paladin.ramasser(std::make_unique<HealPotion>());
    H_paladin.ramasser(std::make_unique<HealPotion>());
    H_paladin.afficherSac();

    Position p{1, 4};
    Donjon d("./data/level_01.json");
    d.afficher();
    d.retirermonstre(p);
    d.afficher();
    return EXIT_SUCCESS;
}