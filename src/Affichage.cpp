#include "../include/Affichage.hpp"

// #-----------------------------------------------------------------------------------------------#
// #                    Méthode terminal                                                           #
// #-----------------------------------------------------------------------------------------------#

void Affichage::placerCurseur(const Position& p) const {
    std::cout << "\033[" << p.ligne << ";" << p.colonne << "H";
}

void Affichage::effacerConsole() {
    std::cout << "\033[2J";
    std::cout << "\033[H";
}

void Affichage::desactiverTerminal(termios& original) {
    tcgetattr(STDIN_FILENO, &original);
    termios raw = original;
    raw.c_lflag &= ~(ICANON | ECHO);
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &raw);
}

void Affichage::reactiverTerminal(termios& original) {
    tcsetattr(STDIN_FILENO, TCSAFLUSH, &original);
}

void Affichage::tailleTerminal(Position& p) {
    struct winsize size;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &size);
    p.ligne = size.ws_row;
    p.colonne = size.ws_col;
}

// #-----------------------------------------------------------------------------------------------#
// #                    Affichage boite                                                            #
// #-----------------------------------------------------------------------------------------------#

void Affichage::dessinerHorizontal(const Position& p, int taille) const {
    placerCurseur(p);
    std::cout << "+";
    for(int i = 1; i < taille - 1; i++)
        std::cout << "-";
    std::cout << "+";
}

void Affichage::dessinerVertical(Position& p, int taille) {
    for(int i = 1; i < taille - 1; i++) {
        p.ligne++;
        placerCurseur(p);
        std::cout << "|";
    }
}

void Affichage::dessinerBoite(Position& p, int hauteur, int largeur) {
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

// #-----------------------------------------------------------------------------------------------#
// #                    Zone d'affichage                                                           #
// #-----------------------------------------------------------------------------------------------#

void Affichage::zoneCommande(Position& p, int hauteur, int largeur) {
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

void Affichage::zoneInstruction(Position& p, int largeur) {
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

void Affichage::zoneInventaire(Position& p, const Inventaire<std::unique_ptr<Objet>, 5>& inventaire, int largeur) {
    p.colonne = (largeur / 2) + 5;
    p.ligne = 9;
    placerCurseur(p);
    afficherInventaire(inventaire, largeur);
}

void Affichage::zoneMessage(int hauteur, int largeur) {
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

void Affichage::zoneCarte(Position& p, const Donjon& donjon, const Position& position) {
    p.ligne = 2;
    p.colonne = 5;
    placerCurseur(p);
    std::cout << "CARTE" << RESET;
    p.ligne = 3;
    p.colonne = 3;
    afficherCarte(p, donjon, position);
}

// #-----------------------------------------------------------------------------------------------#
// #                    Affichage information                                                      #
// #-----------------------------------------------------------------------------------------------#

void Affichage::afficherCarte(Position& p, const Donjon& donjon, const Position& position) const {
    placerCurseur(p);
    for(std::size_t i = 0; i < donjon.taille(); i++) {
        std::string ligne = donjon[i];
        if(position.ligne == static_cast<int>(i))
            ligne[position.colonne] = '@';
        p.ligne++;
        placerCurseur(p);
        std::cout << ligne << RESET;
    }
}

void Affichage::afficherMessage(const std::string& message, int hauteur) const {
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

void Affichage::afficherInventaire(const Inventaire<std::unique_ptr<Objet>, 5>& inventaire, int largeur) const {
    Position p;
    p.ligne = 9;
    p.colonne = (largeur / 2);
    // Effacer l'ancien inventaire
    for(int i = 0; i < 5; i++) {
        p.ligne += 1;
        p.colonne = (largeur / 2);
        placerCurseur(p);
        std::cout << std::string(20, ' ');
    }

    // Afficher le nouveau
    p.ligne = 9;
    p.colonne = (largeur / 2);
    std::size_t size = static_cast<std::size_t>(inventaire.taille_());
    for(std::size_t i = 0; i < size; i++) {
        p.ligne += 1;
        placerCurseur(p);
        std::cout << (i + 1) << " : " << inventaire.afficher(i) << RESET;
    }
}