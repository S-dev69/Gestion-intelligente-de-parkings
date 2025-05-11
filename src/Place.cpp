#include "Place.h"
#include "Position.h"

Place::Place() {
    // Constructeur par défaut : initialise la place avec des coordonnées (0, 0),
    // une longueur et une largeur de 1, et indique que la place est disponible.
    pos_place.set_px(0);
    pos_place.set_py(0);
    longueur = 1;
    largeur = 1;
    dispo = true;
}

Place::Place(Position p, int lo, int la, bool da) {
    // Constructeur avec paramètres : initialise la place avec une position donnée (p),
    // une longueur (lo), une largeur (la) et un état de disponibilité (da).
    pos_place.set_px(p.get_px());
    pos_place.set_py(p.get_py());
    longueur = lo;
    largeur = la;
    dispo = da;
}

Place::~Place() {
    // Destructeur : réinitialise les valeurs de la place (coordonnées, dimensions, et disponibilité).
    pos_place.set_px(0);
    pos_place.set_py(0);
    longueur = 0;
    largeur = 0;
    dispo = false;
}
