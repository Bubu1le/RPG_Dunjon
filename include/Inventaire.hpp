#ifndef INVENTAIRE_HPP
#define INVENTAIRE_HPP

#include<vector>
#include<utility>
#include<memory>
#include<iostream>
#include<stdexcept>
#include<algorithm>

template<typename T, int taille>
class Inventaire {
    public:
        Inventaire();
        void ajouter(T _element);
        T supprimer(std::size_t i);
        const T& at(std::size_t i) const;
        void afficher() const;
        bool est_plein() const;
        std::size_t index(const std::string& nom) const;
        int taille_() const {return capacite; };
    private:
        std::vector<T> element;
        int capacite;
};

template<typename T, int taille>
Inventaire<T, taille>::Inventaire(): capacite(0) {}

template<typename T, int taille>
void Inventaire<T, taille>::ajouter(T _element) {
    if(est_plein())
        throw std::length_error("Iventaire plein");
    capacite++;
    element.push_back(std::move(_element));
}

template<typename T, int taille>
T Inventaire<T, taille>::supprimer(std::size_t i) {
    if(i >= element.size())
        throw std::out_of_range("Erreur d'index");
    T objet = std::move(element[i]);
    element.erase(element.begin() + i);
    capacite--;
    return objet;
}

template<typename T, int taille>
const T& Inventaire<T, taille>::at(std::size_t i) const {
    if(i >= element.size())
        throw std::out_of_range("Erreur d'index");
    return element[i];
}

template<typename T, int taille>
void Inventaire<T, taille>::afficher() const {
    std::cout << "Total d'objet : " << capacite << std::endl;
    for(const auto& objet : element)
        std::cout << "Nom : " << objet->nom() << std::endl;
}
/*
template<typename T, int taille>
std::string Inventaire<T, taille>::afficher(std::size_t) const {
    return element[i]->nom();
}*/

template<typename T, int taille>
bool Inventaire<T, taille>::est_plein() const {
    return capacite == taille;
}

#endif