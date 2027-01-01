#include "../include/Game.hpp"

Game::Game(const std::string& filename): donjon_(filename) {
    int choix;
    position_ = donjon_.depart();

    std::cout << "Choisissez votre héro : " << std::endl;
    std::cout << "1- Paladin" << std::endl;
    std::cout << "2- Archer" << std::endl;
    std::cout << "3- Magicien" << std::endl;

    std::cin >> choix;
    
    // Permet de choisir et d'initialiser le bon héros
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
    // Fonction : Renvoie l'état de la partie en cours
    // Paramètre : Aucun
    if(position_ == donjon_.sortie())
        return Etat::Gagnee;
    if(!heroes->is_alive())
        return Etat::Perdue;
    return Etat::EnCours;
}

std::string Game::deplacer(const Direction& d) {
    // Fonction : Déplacer le personnage sur le donjon
    // Paramètre : d -> sens du personnage
    Position next = voisine(position_, d);
    Tiletype tile = donjon_.symboleEn(next);

    // Teste de l'état de la partie
    if(etat() == Etat::Gagnee || etat() == Etat::Perdue)
        throw std::logic_error("La partie est terminé !");

    // Switch pour les différents types de cases
    switch(tile) {
        case Tiletype::EXIT:
            position_ = next;
            return "Le personnage a atteint la sortie !";
        case Tiletype::WALL:
            return "Le personnage ne peut pas avancer c'est un mur !";
        case Tiletype::MONSTER:
            return "Le personnage fait face à un monstre il entame le combat !";
        case Tiletype::OBJECT:
            position_ = next;
            return "Le personnage vient de trouver un objet !";
        default:
            position_ = next; // Changement de positon
            return "Le personnage a avancé";
    }
}

std::string Game::combattre(const Direction& d) {
    // 1- Récupérer le monstre
    // 2- Boucler tant que le monstre ou le héros est vivant
    // 3- Faire attaquer chaque entités
    Monstre* monstre;
    int amount;

    // Position du monstre devant le héro
    Position p = voisine(position_, d);
    monstre = donjon_.monstreEn(p);
    if(monstre == nullptr)
        return "Erreur : Aucun monstre trouver";

    while(heroes->is_alive() && monstre->is_alive()) {
        // Tour du héros
        amount = heroes->attack();
        monstre->take_damage(amount);
        if(!monstre->is_alive()) {
            donjon_.retirermonstre(p);
            monstre = nullptr;
            return "Le monstre est mort.";
        }

        // Tour du monstre
        amount = monstre->attack();
        heroes->take_damage(amount);
        if(!heroes->is_alive())
            return "Le héros est mort ! Dommage.";
    }
    return "Le combat est terminée !";
}

void Game::jouerTerminal(int hauteur, int largeur) {
    Direction d = Direction::Est;
    std::string message;
    bool running = true;

    // 
    termios original;
    std::cout << "\033[?125l";
    affichage_.desactiverTerminal(original);

    Position p;
    p.ligne = hauteur - 1;
    p.colonne = 4;

    while(running) {
        affichage_.placerCurseur(p);
        std::cout << std::flush;
        char key;
        read(STDIN_FILENO, &key, 1);
        if(key == 'x')
            running = false;

        // le caractère lu correspond à un objet
        else if(key >= '1' && key <= '5') {
            if(heroes->est_vide()) {
                message = "L'inventaire est vide Impossible d'utiliser un objet.";
            } else {
                heroes->utiliser(static_cast<std::size_t>(key - 49));
                message = "Le héro à utiliser un objet !";
                affichage_.afficherInventaire(heroes->inventaire(), largeur);
            }
            affichage_.afficherMessage(message, hauteur);

        // Le caractère lu correspond à un déplacement
        } else {
            // Vérification que la touche correspond à une direction
            auto it = touches.find(key);
            if(it != touches.end()) {
                d = it->second;
                Position next = voisine(position_, d);

                // Prochain symbole est un monstre
                if(donjon_.symboleEn(next) == Tiletype::MONSTER)
                    message = combattre(d);

                // Prochain symbole est un objet 
                else if(donjon_.symboleEn(next) == Tiletype::OBJECT) {
                    heroes->ramasser(donjon_.prendreObjet(next, heroes->est_plein()));
                    message = "Le personnage à trouver un objet !";
                    affichage_.afficherMessage(message, hauteur);
                    affichage_.afficherInventaire(heroes->inventaire(), largeur);

                // Prochain symbole est un chemin
                } else
                    message = deplacer(d);
            }
            p.ligne = 3;
            p.colonne = 3;
            affichage_.afficherMessage(message, hauteur);
            affichage_.afficherCarte(p, donjon_, position_);
            if(etat() == Etat::Perdue || etat() == Etat::Gagnee) {
                key = '\0';
                if(etat() == Etat::Perdue)
                    message = "VOUS ETES MORT ! Appuyez sur x pour quitter.";
                else
                    message = "VOUS AVEZ GAGNEE ! Appuyez sur x pour quitter.";
                affichage_.afficherMessage(message, hauteur);
                p.ligne = hauteur - 1;
                p.colonne = 4;
                affichage_.placerCurseur(p);
                std::cout << std::flush;
                do {
                    read(STDIN_FILENO, &key, 1);
                } while(key != 'x');
                running = false;
            }
        }
        p.ligne = hauteur - 1;
        p.colonne = 4;
    }
    affichage_.reactiverTerminal(original);
    std::cout << "\033[?25h";
    affichage_.effacerConsole();
}

const Donjon& Game::donjon() const {
    return donjon_;
}

const Position& Game::position() const {
    return position_;
}