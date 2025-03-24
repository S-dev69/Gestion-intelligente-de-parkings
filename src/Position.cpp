// Position.cpp
#include "Position.h"
#include <iostream>
using namespace std;

Position::Position() : pX(0), pY(0) {}

Position::Position(int x, int y) : pX(x), pY(y) {}  // Nouveau constructeur avec paramètres

Position::~Position() {
    pX = 0;
    pY = 0;
}

int Position::get_pX() const {
    return pX;
}

void Position::set_pX(int x) {
    pX = x;
}

int Position::get_pY() const {
    return pY;
}

void Position::set_pY(int y) {
    pY = y;
}

bool Position::operator!=(const Position& other) const {
    return pX != other.pX || pY != other.pY;
}
