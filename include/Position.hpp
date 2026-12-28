#ifndef POSITION_HPP
#define POSITION_HPP

#include<iostream>

struct Position {
    int ligne;
    int colonne;
};

enum class Direction {Nord, Sud, Est, Ouest};

bool operator==(const Position& a, const Position& b);

bool operator<(const Position& a, const Position& b);

Position voisine(const Position& p, Direction d);

#endif