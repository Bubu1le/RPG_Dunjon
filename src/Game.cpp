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

void Game::avancer(Position& p, const Direction& d) {
    // Fonction : Avance d'une case
    // Paramètre : p -> position du personnage, d -> sens du personnage
    switch(d) {
        case Direction::Nord:
            p.ligne -= 1;
            break;
        case Direction::Sud:
            p.ligne += 1;
            break;
        case Direction::Ouest:
            p.colonne -= 1;
            break;
        case Direction::Est:
            p.colonne += 1;
            break;
    }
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
        case Tiletype::Wall:
            return "Le personnage ne peut pas avancer c'est un mur !";
        case Tiletype::Monster:
            return "Le personnage fait face à un monstre il entame le combat !";
        case Tiletype::Object:
            donjon_.changer_valeur(position_, '.'); // Symbole ancienne position
            avancer(position_, d);
            donjon_.changer_valeur(position_, '@'); // Symbole nouvelle position
            return "Le personnage vient de trouver un objet !";
        default:
            donjon_.changer_valeur(position_, '.'); // Symbole ancienne position
            avancer(position_, d);
            donjon_.changer_valeur(position_, '@'); // Symbole nouvelle position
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
}

void Game::jouer(int hauteur) {
    Direction d = Direction::Est;
    std::string message;
    bool running = true;

    // 
    termios original;
    std::cout << "\033[?125l";
    desactiverTerminal(original);

    Position p;
    p.ligne = hauteur - 1;
    p.colonne = 4;
    while(running) {
        placerCurseur(p);
        std::cout << std::flush;
        char key;
        read(STDIN_FILENO, &key, 1);
        if(key == 'x')
            running = false;
        else {
            // Vérification que la touche correspond à une direction
            auto it = touches.find(key);
            if(it != touches.end()) {
                d = it->second;
                Position next = voisine(position_, d);
                if(donjon_.symboleEn(next) == Tiletype::Monster)
                    message = combattre(d);
                else
                    message = deplacer(d);
            }
            p.ligne = 3;
            p.colonne = 3;
            afficherMessage(message, hauteur);
            afficherCarte(p);
        }
        p.ligne = hauteur - 1;
        p.colonne = 4;
    }
    reactiverTerminal(original);
    std::cout << "\033[?25h";
    effacerConsole();
}

// #---------------------------------------------------------------------------------#
// #        Fonction pour affichage en console                                       #
// #---------------------------------------------------------------------------------#

void placerCurseur(const Position& p) {
    std::cout << "\033[" << p.ligne << ";" << p.colonne << "H";
}

void effacerConsole() {
    std::cout << "\033[2J";
    std::cout << "\033[H";
}

void desactiverTerminal(termios& original) {
    tcgetattr(STDIN_FILENO, &original);
    termios raw = original;
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

void reactiverTerminal(termios& original) {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &original);
}

void tailleTerminal(Position& p) {
    struct winsize size;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &size);
    p.ligne = size.ws_row;
    p.colonne = size.ws_col;
}

void dessinerHorizontal(const Position& p, int taille) {
    placerCurseur(p);
    std::cout << "+";
    for(int i = 1; i < taille - 1; i++)
        std::cout << "-";
    std::cout << "+";
}

void dessinerVertical(Position& p, int taille) {
    for(int i = 1; i < taille - 1; i++) {
        p.ligne++;
        placerCurseur(p);
        std::cout << "|";
    }
}

void dessinerBoite(Position& p, int hauteur, int largeur) {
    effacerConsole();
    placerCurseur(p);

    // Bord supérieur et gauche
    dessinerHorizontal(p, largeur);
    dessinerVertical(p, hauteur);


    // Bord droit
    p.ligne = 1;
    p.colonne = largeur;
    dessinerVertical(p, hauteur);

    // Bord inférieur
    p.ligne += hauteur - 1;
    p.colonne -= largeur - 1;
    dessinerHorizontal(p, largeur);
    zoneInstruction(p, largeur);
    zoneMessage(hauteur, largeur);
    zoneCommande(p, hauteur, largeur);
}

void zoneCommande(Position& p, int hauteur, int largeur) {
    // Bord zone de commandes
    p.ligne = hauteur - 4;
    p.colonne = 1;
    dessinerHorizontal(p, largeur);

    // Texte
    p.ligne = hauteur - 3;
    p.colonne = 5;
    placerCurseur(p);
    std::cout << "ZONE DE COMMANDE" << RESET;
    p.ligne += 2;
    p.colonne -= 2;
    placerCurseur(p);
    std::cout << ">" << RESET;
}

void zoneInstruction(Position& p, int largeur) {
    p.colonne = (largeur / 2) + 5;
    p.ligne = 2;
    placerCurseur(p);
    std::cout << "INSTRUCTION" << RESET;

    p.colonne -= 5;
    p.ligne += 2;
    placerCurseur(p);
    std::cout << "z : Avancer en haut" << RESET;
    p.ligne += 1;
    placerCurseur(p);
    std::cout << "s : Avancer en bas" << RESET;
    p.ligne += 1;
    placerCurseur(p);
    std::cout << "q : Avancer a gauche" << RESET;
    p.ligne += 1;
    placerCurseur(p);
    std::cout << "d : Avancer a droite" << RESET;
    p.ligne += 1;
    placerCurseur(p);
    std::cout << "x : Quitter" << RESET;
}

void zoneMessage(int hauteur, int largeur) {
    // Bord de zone
    Position p;
    p.ligne = hauteur - 8;
    p.colonne = 1;
    dessinerHorizontal(p, largeur);

    // Texte
    p.ligne += 1;
    p.colonne = 5;
    placerCurseur(p);
    std::cout << "NOTIFICATIONS" << RESET;
    p.ligne += 2;
    p.colonne -= 2;
    placerCurseur(p);
    std::cout << ">" << RESET;
}

void afficherMessage(std::string& message, int hauteur) {
    Position p;
    // Nettoyage de la zone
    p.ligne = hauteur - 5;
    p.colonne = 4;
    placerCurseur(p);
    std::cout << std::string(75, ' ');

    // Ecriture du message
    p.colonne = 4;
    placerCurseur(p);
    std::cout << message << std::flush;
}

void zoneCarte(Position& p, const Game& g) {
    p.ligne = 2;
    p.colonne = 5;
    placerCurseur(p);
    std::cout << "CARTE" << RESET;
    p.ligne = 3;
    p.colonne = 3;
    g.afficherCarte(p);
}

void Game::afficherCarte(Position& p) const {
    placerCurseur(p);
    int j = 0;
    for(std::size_t i = 0; i < donjon_.taille(); i++) {
        p.ligne++;
        placerCurseur(p);
        std::cout << donjon_[j] << RESET;
        j++;
    }
}