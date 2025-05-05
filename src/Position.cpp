// Position.cpp
#include "Position.h"
#include <iostream>
#include <cassert>
using namespace std;

Position::Position() : px(0), py(0) {}

Position::Position(int x, int y) : px(x), py(y) {}  // Nouveau constructeur avec paramètres

Position::~Position() {
    px = 0;
    py = 0;
}

int Position::get_px() const {
    return px;
}

void Position::set_px(int x) {
    px = x;
}

int Position::get_py() const {
    return py;
}

void Position::set_py(int y) {
    py = y;
}

bool Position::operator!=(const Position& other) const {
    return px != other.px || py != other.py;
}

// Test de régression : vérifie que la position est bien valide
void Position::test_regression() {
	Position p1 ; // par défaut
	assert(p1.get_px() == 0);
	assert(p1.get_py() == 0);
	Position p2(5, 10); // avec valeurs spécifiques
	assert(p2.get_px() == 5);
	assert(p2.get_py() == 10);
	p2.set_px(3);
	p2.set_py(7);
	assert(p2.get_px() == 3);
	assert(p2.get_py() == 7);
    assert(p1 != p2);
}