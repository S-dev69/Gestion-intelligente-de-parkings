#include "Position.h"
#include "Place.h"
#include "Parking.h"
#include <iostream>
#include "Route.h"
using namespace std;

Parking::Parking() 
    : dimX(0), dimY(0), PrixPark(0.0), idPark(0), tab(nullptr), Est_Plein(false), NbPlaceLibre(0), entrance(Position(0, 0)) {}
Parking::~Parking() {
    if (tab != nullptr){
        delete[] tab;
    }
    tab = nullptr;
}

int Parking::get_dimX() const {
    return dimX;
}

void Parking::set_dimX(int x) {
    dimX = x;
}

int Parking::get_dimY() const {
    return dimY;
}

void Parking::set_dimY(int y) {
    dimY = y;
}

Position Parking::get_Position() const {
    return Position_Originale;
}

void Parking::set_Position(Position p) {
    Position_Originale = p;
}

float Parking::get_Prix() const {
    return PrixPark;
}

void Parking::set_Prix(float PrixProposer) {
    PrixPark = PrixProposer;
}

int Parking::get_idPark() const {
    return idPark;
}

void Parking::set_idPark(int identif) {
    idPark = identif;
}

Place Parking::get_Place(int x) const {
    return tab[x];
}

void Parking::set_Place(int x, Place p) {
    if (x >= 0 && x < NbPlaceLibre) {  // Assurez-vous que l'indice est valide
        tab[x].dispo = p.dispo;
        tab[x].longueur = p.longueur;
        tab[x].largeur = p.largeur;
        tab[x].pos_place = p.pos_place;  // Affectation directe
    }
}

bool Parking::get_EstPlein() const {
    return Est_Plein;
}

void Parking::set_EstPlein(bool libre) {
    Est_Plein = libre;
}

int Parking::get_NbPlaceLibre() const {
    return NbPlaceLibre;
}

void Parking::set_NbPlaceLibre(int nbPlace) {
    NbPlaceLibre = nbPlace;
    Est_Plein = (NbPlaceLibre == 0);  // Synchronisation avec Est_Plein
}

Route Parking::get_route_park() const {
    return route_park;
}

void Parking::set_route_park(Route r) {
    route_park.route.set_pX(r.route.get_pX());
    route_park.route.set_pY(r.route.get_pY());
    route_park.longueur = r.longueur;
    route_park.largeur = r.largeur;
    route_park.sens = r.sens;

    cout << "🛣 Route associée au parking : (" 
         << r.route.get_pX() << ", " << r.route.get_pY() << ")" << endl;
}


void Parking::affecter_tableau(int taille) {
    if (taille > 0) {
        tab = new Place[taille];
    } else {
        cout << "Erreur: taille invalide pour le tableau." << endl;
    }
}

<<<<<<< HEAD
bool Parking::contient(const Place& p) const {
    for (int i = 0; i < NbPlaceLibre; i++) {
        if (tab[i].pos_place.get_pX() == p.pos_place.get_pX() &&
            tab[i].pos_place.get_pY() == p.pos_place.get_pY()) {
            return true;
        }
    }
    return false;
}

Position Parking::get_entree() const {
    int entreeX = Position_Originale.get_pX();
    int entreeY = Position_Originale.get_pY();

    if (route_park.sens == 'n') entreeY -= 10; // Entrée en haut
    else if (route_park.sens == 's') entreeY += 10; // Entrée en bas
    else if (route_park.sens == 'e') entreeX += 10; // Entrée à droite
    else if (route_park.sens == 'o') entreeX -= 10; // Entrée à gauche

    cout << "📍 Entrée du parking : (" << entreeX << ", " << entreeY << ")" << endl;
    
    return Position(entreeX, entreeY);
}

=======
// Implémentation des nouvelles méthodes
void Parking::set_entrance(Position e) {
    entrance = e;
}

Position Parking::get_entrance() const {
    return entrance;
}
>>>>>>> bda7f0ff3e06d7569a92268c841865844ca5a007
