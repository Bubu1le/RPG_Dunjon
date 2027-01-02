#include "../include/Personnage.hpp"

// #-----------------------------------------------------------------------------------------------#
// #                    Méthode Entity                                                             #
// #-----------------------------------------------------------------------------------------------#

Entity::Entity(const std::string& _nom, int _maxHealth, int _atk): nom(_nom), vie(_maxHealth), atk(_atk) {}

bool Entity::is_alive() const {
    return !vie.est_vide();
}

// #-----------------------------------------------------------------------------------------------#
// #                    Méthode Heros                                                              #
// #-----------------------------------------------------------------------------------------------#

Heros::Heros(const std::string& _nom, int _maxHealth, int _atk): Entity(_nom, _maxHealth, _atk), atkBonus(0), armorBonus(0) {}

void Heros::ramasser(std::unique_ptr<Objet> objet) {
    if(objet == nullptr)
        return;
    sac.ajouter(std::move(objet));
}

void Heros::soigner(int quantite) {
    vie.ajouter(quantite);
}

void Heros::equiperArme(int amount) {
    atkBonus = amount;
}

void Heros::equiperArmure(int amount) {
    armorBonus = amount;
}

std::string Heros::utiliser(std::size_t i) {
    auto objet = sac.supprimer(i);
    std::string nom = objet->nom();
    objet->utiliser(*this);
    return nom;
}

int Heros::BonusAtk() const {
    return atkBonus;
}

int Heros::BonusArmor() const {
    return armorBonus;
}

bool Heros::est_plein() const {
    return sac.est_plein();
}

bool Heros::est_vide() const {
    return sac.taille_() == 0;
}

const Inventaire<std::unique_ptr<Objet>, 5>& Heros::inventaire() const {
    return sac;
}

// #-----------------------------------------------------------------------------------------------#
// #                    Méthode Paladin                                                            #
// #-----------------------------------------------------------------------------------------------#

Paladin::Paladin(int _armor): Heros("Paladin", 150, 5), armor(_armor), atk_subis(0) {}

void Paladin::take_damage(int amount) {
    atk_subis++;
    int totalArmor = armor + BonusArmor();
    vie.retirer(std::max(1, (amount - totalArmor)));
    if(vie.est_vide())
        alive = false;
}

int Paladin::attack() const {
    return atk + BonusAtk();
}

// #-----------------------------------------------------------------------------------------------#
// #                    Méthode Archer                                                             #
// #-----------------------------------------------------------------------------------------------#

Archer::Archer(float _esquive, float _crit): Heros("Archer", 75, 12), esquive(_esquive), crit(_crit) {}

void Archer::take_damage(int amount) {
    // Fonction : L'archer à une chance d'esquiver les attaques
    // Paramètre : amount -> quantite de degat subi
    if(!passif(esquive))
        vie.retirer(amount);
    if(vie.est_vide())
        alive = false;
}

int Archer::attack() const {
    int n_atk = atk + BonusAtk();
    if(!passif(crit))
        n_atk = std::roundf(atk * 1.5);
    return n_atk;
}

bool passif(int probabilite) {
    if(probabilite <= 0)
        return false;
    if(probabilite >= 100)
        return true;
    return Random::entier(1, 100) <= probabilite;
}

// #-----------------------------------------------------------------------------------------------#
// #                    Méthode Magicien                                                           #
// #-----------------------------------------------------------------------------------------------#

Magicien::Magicien(): Heros("Magicien", 60, 7), mana(150) {}

void Magicien::take_damage(int amount) {
    vie.retirer(amount);
    if(vie.est_vide())
        alive = false;
}

int Magicien::attack() const {
    return atk + BonusAtk();
}

// #-----------------------------------------------------------------------------------------------#
// #                    Méthode Valkyrie                                                           #
// #-----------------------------------------------------------------------------------------------#

Valkyrie::Valkyrie(int _armor, float _crit): Heros("Valkyrie", 110, 18), armor(_armor), crit(_crit) {}

void Valkyrie::take_damage(int amount) {
    vie.retirer(amount);
    if(vie.est_vide())
        alive = false;
}

int Valkyrie::attack() const {
    return atk + BonusAtk();
}