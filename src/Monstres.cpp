#include "../include/Monstres.hpp"

// #-----------------------------------------------------------------------------------------------#
// #                    Méthode monstre                                                            #
// #-----------------------------------------------------------------------------------------------#

Monstre::Monstre(const std::string& _nom, int _maxHealth, int _atk): Entity(_nom, _maxHealth, _atk) {}

// #-----------------------------------------------------------------------------------------------#
// #                    Méthode Gobelin                                                            #
// #-----------------------------------------------------------------------------------------------#

Gobelin::Gobelin(): Monstre("Gobelin", 50, 3) {}

void Gobelin::take_damage(int amount) {
    vie.retirer(amount);
    if(vie.est_vide())
        alive = false;
}

int Gobelin::attack() const {
    return atk;
}

// #-----------------------------------------------------------------------------------------------#
// #                    Méthode Skeleton                                                           #
// #-----------------------------------------------------------------------------------------------#

Skeleton::Skeleton(int _armor): Monstre("Skeleton", 75, 5), armor(_armor) {}

void Skeleton::take_damage(int amount) {
    vie.retirer(std::max(1, (amount - armor)));
    if(vie.est_vide())
        alive = false;
}

int Skeleton::attack() const {
    return atk;
}

// #-----------------------------------------------------------------------------------------------#
// #                    Méthode Dragon                                                             #
// #-----------------------------------------------------------------------------------------------#

Dragon::Dragon(): Monstre("Dragon", 150, 8), nb_atk(0) {}

void Dragon::take_damage(int amount) {
    vie.retirer(amount);
    if(vie.est_vide())
        alive = false;
}

int Dragon::attack() const {
    nb_atk++;
    int total = atk;
    if(nb_atk % 3 == 0)
        total *= 2;
    return total;
}