#include "../include/Objet.hpp"
#include "../include/Personnage.hpp"

// #-----------------------------------------------------------------------------------------------#
// #                    Potion de soin                                                             #
// #-----------------------------------------------------------------------------------------------#

HealPotion::HealPotion(int _soin): soin(_soin) {}

std::string HealPotion::nom() const {
    return "Potion de soin";
}

void HealPotion::utiliser(Heros& heroe) const {
    heroe.soigner(soin);
}

// #-----------------------------------------------------------------------------------------------#
// #                    Armure                                                                     #
// #-----------------------------------------------------------------------------------------------#

Armor::Armor(int _armor): armor(_armor) {}

std::string Armor::nom() const {
    return "Armure de bronze";
}

void Armor::utiliser(Heros& heroe) const {
    heroe.equiperArmure(armor);
}

// #-----------------------------------------------------------------------------------------------#
// #                    Arme                                                                       #
// #-----------------------------------------------------------------------------------------------#

Weapon::Weapon(int _atk): atk(_atk) {}

std::string Weapon::nom() const {
    return "Epée de bronze";
}

void Weapon::utiliser(Heros& heroe) const {
    heroe.equiperArme(atk);
}