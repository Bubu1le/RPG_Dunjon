#include "../include/Position.hpp"

bool operator==(const Position& a, const Position& b) {
    if(a.ligne != b.ligne)
        return false;
    else {
        if(a.colonne != b.colonne)
            return false;
    }
    return true;
}

bool operator<(const Position& a, const Position& b) {
    if(a.ligne != b.ligne)
        return a.ligne < b.ligne;
    return a.colonne < b.colonne;
}

Position voisine(const Position& p, Direction d) {
    Position nouv;
    switch(d) {
        case Direction::Nord:
            nouv.ligne = p.ligne - 1;
            nouv.colonne = p.colonne;
            break;
        case Direction::Sud:
            nouv.ligne = p.ligne + 1;
            nouv.colonne = p.colonne;
            break;
        case Direction::Est:
            nouv.ligne = p.ligne;
            nouv.colonne = p.colonne + 1;
            break;
        case Direction::Ouest:
            nouv.ligne = p.ligne;
            nouv.colonne = p.colonne - 1;
            break;
    }
    return nouv;
}