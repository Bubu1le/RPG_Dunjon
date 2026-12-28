#ifndef DONJON_HPP
#define DONJON_HPP

#include<map>
#include<string>
#include<vector>
#include<memory>
#include<fstream>
#include<algorithm>
#include<stdexcept>
#include<nlohmann/json.hpp>
#include "./Objet.hpp"
#include "./Monstres.hpp"
#include "./Position.hpp"

using json = nlohmann::json;

class Donjon {
    public:
        explicit Donjon(const std::string& filename);
        bool loadDunjon(const std::string& filename);
        bool lireplan(const json& donnees);
        Monstre* monstreEn(const Position& p) const;
        //char symboleEn(const Position& p) const;
        void retirermonstre(const Position& p);
        std::unique_ptr<Objet> prendreObjet(const Position& p, bool placeSac);
        Position depart() const;
        Position sortie() const;
        void afficher() const;
    private:
        int lignes_;
        int colonnes_;
        std::vector<std::string> plan;
        std::map<Position, std::unique_ptr<Monstre>> montres_;
        std::map<Position, std::unique_ptr<Objet>> objets_;
        Position depart_{0, 0};
        Position sortie_{0, 0};
};

std::unique_ptr<Monstre> fabriqueMonstre(const std::string& type);

std::unique_ptr<Objet> fabriqueObjet(const std::string& type);

#endif