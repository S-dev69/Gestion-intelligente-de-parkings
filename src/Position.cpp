#include "Position.h"
#include <iostream>
#include <cassert>
using namespace std;

Position::Position() : px(0), py(0) {
    // Constructeur par défaut : initialise la position à (0, 0)
}

Position::Position(int x, int y) : px(x), py(y) {
    // Constructeur avec paramètres : initialise la position avec les coordonnées spécifiées (x, y)
}

Position::~Position() {
    // Destructeur : réinitialise les coordonnées px et py à 0
    px = 0;
    py = 0;
}

int Position::get_px() const {
    // Accesseur pour la coordonnée x
    return px;
}

void Position::set_px(int x) {
    // Mutateur pour définir la coordonnée x
    px = x;
}

int Position::get_py() const {
    // Accesseur pour la coordonnée y
    return py;
}

void Position::set_py(int y) {
    // Mutateur pour définir la coordonnée y
    py = y;
}

bool Position::operator!=(const Position& other) const {
    // Surcharge de l'opérateur != pour comparer deux objets Position
    // Retourne vrai si les coordonnées x ou y sont différentes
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