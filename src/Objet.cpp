#include "../include/Objet.hpp"
#include "../include/Personnage.hpp"

// #-----------------------------------------------------------------------------------------------#
// #                    Potion de soin                                                             #
// #-----------------------------------------------------------------------------------------------#

std::string HealPotion::nom() const {
    return "Potion de soin";
}

void HealPotion::utiliser(Heros& heroe) const {
    heroe.soigner(15);
}