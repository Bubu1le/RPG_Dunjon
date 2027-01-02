#include "../include/Donjon.hpp"

Donjon::Donjon(const std::string& filename): lignes_(0), colonnes_(0) {
    if(!loadDunjon(filename))
        throw std::runtime_error("Impossible de charger le donjon !");
}

bool Donjon::loadDunjon(const std::string& filename) {
    // Fonction : Lire un donjon depuis un fichier
    // Paramètre : filename -> nomdu fichier
    std::ifstream fichier(filename);

    if(!fichier.is_open()) {
        std::cerr << "Erreur : Impossible d'ouvrir le fichier :" << filename << std::endl;
        return false;
    }

    json donnees;
    try {
        fichier >> donnees;
        // évite de garder d'ancienne données
        montres_.clear();
        objets_.clear();
    } catch(const json::exception& e) {
        std::cerr << "Erreur de parsing JSON : " << e.what() << std::endl;
        return false;
    }
    // Fermeture du fichier
    fichier.close();

    // Récupération des données
    lignes_ = donnees.at("lignes").get<int>();
    colonnes_ = donnees.at("colonnes").get<int>();

    depart_.ligne = donnees.at("entree").at("x").get<int>();
    depart_.colonne = donnees.at("entree").at("y").get<int>();
    sortie_.ligne = donnees.at("sortie").at("x").get<int>();
    sortie_.colonne = donnees.at("sortie").at("y").get<int>();

    // Monstres
    for(const auto& monster : donnees.at("monstres")) {
        Position p;
        std::string nom;
        p.ligne = monster.at("position").at("x").get<int>();
        p.colonne = monster.at("position").at("y").get<int>();
        nom = monster.at("type").get<std::string>();
        montres_.emplace(p, std::move(fabriqueMonstre(nom)));
    }

    // Objets
    for(const auto& object : donnees.at("objets")) {
        Position p;
        std::string nom;
        p.ligne = object.at("position").at("x").get<int>();
        p.colonne = object.at("position").at("y").get<int>();
        nom = object.at("type").get<std::string>();
        objets_.emplace(p, std::move(fabriqueObjet(nom)));
    }

    // Lecture du plan du donjon
    if(!lireplan(donnees)) {
        throw std::runtime_error("Erreur lors du chargement du plan");
        return false;
    }

    // Vérification cohérence des données
    if(lignes_ <= 0 || colonnes_ <= 0)
        return false;
    if(depart_.ligne < 0 || depart_.ligne >= lignes_)
        return false;
    if(depart_.colonne < 0 || depart_.ligne >= lignes_)
        return false;
    if(sortie_.ligne < 0 || sortie_.ligne >= colonnes_)
        return false;
    if(sortie_.colonne < 0 || sortie_.colonne >= colonnes_)
        return false;
    return true;
}

bool Donjon::lireplan(const json& donnees) {
    // Fonction : lire le plan du donjon depuis un fichier
    // Paramètre : donnees -> fichier de donnees

    // Nettoyage du vecteut afin de ne pas garder d'ancienne valeur
    plan.clear();
    try {
        // Vérification du nombre de lignes
        const auto& jsonplan = donnees.at("plan");
        if(jsonplan.size() != static_cast<std::size_t>(lignes_)) {
            throw std::invalid_argument("Nombre de ligne invalide !");
            return false;
        }
        // Vérification de la taille et lecture de chaque objet
        for(const auto& etage : jsonplan) {
            if(!etage.is_string()) {
                throw std::invalid_argument("N'est pas une chaîne de charactère !");
                return false;
            }
            if(etage.get<std::string>().size() != static_cast<std::size_t>(colonnes_)) {
                throw std::invalid_argument("Taille de l'étage invalide !");
                return false;
            }
            plan.push_back(etage.get<std::string>());
        }
    } catch(const json::exception& e) {
        std::cerr << "Erreur lors du chargement du niveau :" << e.what() << std::endl;
        return false;
    }
    return true;
}

std::unique_ptr<Monstre> fabriqueMonstre(const std::string& type) {
    if(type == "gobelin")
        return std::make_unique<Gobelin>();
    else if(type == "skeleton")
        return std::make_unique<Skeleton>(7);
    else if(type == "Dragon")
        return std::make_unique<Dragon>();
    throw std::invalid_argument("Type de monstre inconnu" + type);
}

std::unique_ptr<Objet> fabriqueObjet(const std::string& type) {
    if(type == "Heal")
        return std::make_unique<HealPotion>(15);
    else if(type == "Armor")
        return std::make_unique<Armor>(7);
    else if(type == "Weapon")
        return std::make_unique<Weapon>(5);
    throw std::invalid_argument("Type d'objet inconnu" + type);
}

Tiletype Donjon::symboleEn(const Position& p) const {
    char symbole = plan[p.ligne][p.colonne];
    switch(symbole) {
        case '<':
            return Tiletype::EXIT;
        case '#':
            return Tiletype::WALL;
        case '.':
            return Tiletype::PATH;
        case '!':
        case '/':
        case '[':
            return Tiletype::OBJECT;
        default:
            return Tiletype::MONSTER;
    }
}

Monstre* Donjon::monstreEn(const Position& p) const {
    // .get() ne transfère pas la propriété et ne libère pas l'objet
    auto it = montres_.find(p);
    if(it == montres_.end())
        return nullptr;
    return it->second.get();
}

void Donjon::retirermonstre(const Position& p) {
    // Fonction : Supprime un monstre, ne fait rien si la position est absente
    // map contient des unique_ptr la supression de l'élèment détruit aussi le monstre
    montres_.erase(p);
    changer_valeur(p, '.');
}

std::unique_ptr<Objet> Donjon::prendreObjet(const Position& p, bool placeSac) {
    // Paramètre : p -> position de l'objet, placeSac -> indique si il reste de la place dans le sac
    auto it = objets_.find(p);
    if(it == objets_.end() || placeSac)
        return nullptr;
    std::unique_ptr<Objet> objet = std::move(it->second);
    objets_.erase(it);
    changer_valeur(p, '.');
    return objet;
}

void Donjon::changer_valeur(const Position& p, char symbole) {
    plan[p.ligne][p.colonne] = symbole;
}

Position Donjon::depart() const {
    return depart_;
}

Position Donjon::sortie() const {
    return sortie_;
}

std::size_t Donjon::taille() const {
    return plan.size();
}

std::string Donjon::operator[](int index) const {
    return plan[index];
}