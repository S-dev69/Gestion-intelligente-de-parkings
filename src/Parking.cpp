#include "Parking.h"
#include <iostream>

Parking::Parking() 
    : dimX(0), dimY(0), PrixPark(0.0), idPark(0), tab(nullptr), Est_Plein(true), NbPlaceLibre(0), entrance(Position(0, 0)), exit(Position(0, 0)) {}

Parking::~Parking() {
    delete[] tab;
}

Parking::Parking(const Parking& other)
    : dimX(other.dimX), dimY(other.dimY), PrixPark(other.PrixPark), idPark(other.idPark),
      Est_Plein(other.Est_Plein), NbPlaceLibre(other.NbPlaceLibre), route_park(other.route_park),
      Position_Originale(other.Position_Originale), internalRoads(other.internalRoads),
      entrance(other.entrance), exit(other.exit) {
    if (other.tab && other.NbPlaceLibre > 0) {
        tab = new Place[other.NbPlaceLibre];
        for (int i = 0; i < other.NbPlaceLibre; ++i) {
            tab[i] = other.tab[i];
        }
    } else {
        tab = nullptr;
    }
}

Parking::Parking(Parking&& other) noexcept
    : dimX(other.dimX), dimY(other.dimY), PrixPark(other.PrixPark), idPark(other.idPark),
      tab(other.tab), Est_Plein(other.Est_Plein), NbPlaceLibre(other.NbPlaceLibre),
      route_park(other.route_park), Position_Originale(other.Position_Originale),
      internalRoads(std::move(other.internalRoads)), entrance(other.entrance), exit(other.exit) {
    other.tab = nullptr;
    other.NbPlaceLibre = 0;
}

Parking& Parking::operator=(const Parking& other) {
    if (this != &other) {
        delete[] tab;
        dimX = other.dimX;
        dimY = other.dimY;
        PrixPark = other.PrixPark;
        idPark = other.idPark;
        Est_Plein = other.Est_Plein;
        NbPlaceLibre = other.NbPlaceLibre;
        route_park = other.route_park;
        Position_Originale = other.Position_Originale;
        internalRoads = other.internalRoads;
        entrance = other.entrance;
        exit = other.exit;
        if (other.tab && other.NbPlaceLibre > 0) {
            tab = new Place[other.NbPlaceLibre];
            for (int i = 0; i < other.NbPlaceLibre; ++i) {
                tab[i] = other.tab[i];
            }
        } else {
            tab = nullptr;
        }
    }
    return *this;
}

Parking& Parking::operator=(Parking&& other) noexcept {
    if (this != &other) {
        delete[] tab;
        dimX = other.dimX;
        dimY = other.dimY;
        PrixPark = other.PrixPark;
        idPark = other.idPark;
        tab = other.tab;
        Est_Plein = other.Est_Plein;
        NbPlaceLibre = other.NbPlaceLibre;
        route_park = other.route_park;
        Position_Originale = other.Position_Originale;
        internalRoads = std::move(other.internalRoads);
        entrance = other.entrance;
        exit = other.exit;
        other.tab = nullptr;
        other.NbPlaceLibre = 0;
    }
    return *this;
}

void Parking::affecter_tableau(int taille) {
    if (taille > 0) {
        delete[] tab; // Free existing memory
        tab = new Place[taille];
        set_NbPlaceLibre(taille);
    } else {
        std::cout << "Erreur: taille invalide pour le tableau." << std::endl;
    }
}

void Parking::set_NbPlaceLibre(int nbPlace) {
    NbPlaceLibre = nbPlace;
    Est_Plein = (NbPlaceLibre == 0);
}

const std::vector<Route>& Parking::get_internalRoads() const {
    return internalRoads;
}

void Parking::add_internalRoad(const Route& road) {
    internalRoads.push_back(road);
}

void Parking::set_exit(Position e) {
    exit = e;
}

Position Parking::get_exit() const {
    return exit;
}

int Parking::get_dimX() const { return dimX; }
void Parking::set_dimX(int x) { dimX = x; }
int Parking::get_dimY() const { return dimY; }
void Parking::set_dimY(int y) { dimY = y; }
Position Parking::get_Position() const { return Position_Originale; }
void Parking::set_Position(Position p) { Position_Originale = p; }
float Parking::get_Prix() const { return PrixPark; }
void Parking::set_Prix(float PrixProposer) { PrixPark = PrixProposer; }
int Parking::get_idPark() const { return idPark; }
void Parking::set_idPark(int identif) { idPark = identif; }

Place Parking::get_Place(int x) const {
    if (tab && x >= 0 && x < NbPlaceLibre) {
        return tab[x];
    }
    std::cerr << "Erreur: accès invalide à la place " << x << std::endl;
    return Place();
}

void Parking::set_Place(int x, Place p) {
    if (tab && x >= 0 && x < NbPlaceLibre) {
        tab[x] = p;
    } else {
        std::cerr << "Erreur: accès invalide à la place " << x << std::endl;
    }
}

bool Parking::get_EstPlein() const { return Est_Plein; }
void Parking::set_EstPlein(bool libre) { Est_Plein = libre; }
int Parking::get_NbPlaceLibre() const { return NbPlaceLibre; }
Route Parking::get_route_park() const { return route_park; }
void Parking::set_route_park(Route r) { route_park = r; }
void Parking::set_entrance(Position e) { entrance = e; }
Position Parking::get_entrance() const { return entrance; }