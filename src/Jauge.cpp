#include "../include/Jauge.hpp"

Jauge::Jauge(int maximum): maximum_(maximum), valeur_(maximum) {
    if(maximum <= 0)
        throw std::invalid_argument("La jauge ne peut être nulle ou négative");
}

void Jauge::ajouter(int quantite) {
    // Fonction : Ajoute une quantite à la jauge
    // Paramètre : quantite -> la valeur à ajouter
    if(quantite < 0)
        throw std::invalid_argument("quantite doit être positif" + quantite);
    valeur_ = std::min(maximum_, (valeur_ + quantite));
}

void Jauge::retirer(int quantite) {
    // Fonction : Retire une quantite à la jauge
    // Paramètre : quantite -> la valeur à ajouter
    if(quantite < 0)
        throw std::invalid_argument("quantite doit être positif" + quantite);
    valeur_ = std::max(0, (valeur_ - quantite));
}

bool Jauge::est_vide() const {
    return valeur_ == 0;
}

int Jauge::maximum() const {
    return maximum_;
}

int Jauge::valeur() const {
    return valeur_;
}

std::ostream& operator<<(std::ostream& os, const Jauge& j) {
    os << j.valeur_ << "/" << j.maximum_;
    return os;
}