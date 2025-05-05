#include "Parking.h"
#include <iostream>

Parking::Parking() 
    : dimx(0), dimy(0), prix_park(0.0), id_park(0), tab(nullptr), est_plein(true), nb_place_libre(0), entrance(Position(0, 0)), exit(Position(0, 0)) {}

Parking::~Parking() {
    delete[] tab;
}

Parking::Parking(const Parking& other)
    : dimx(other.dimx), dimy(other.dimy), prix_park(other.prix_park), id_park(other.id_park),
      est_plein(other.est_plein), nb_place_libre(other.nb_place_libre), route_park(other.route_park),
      position_originale(other.position_originale), internal_roads(other.internal_roads),
      entrance(other.entrance), exit(other.exit) {
    if (other.tab && other.nb_place_libre > 0) {
        tab = new Place[other.nb_place_libre];
        for (int i = 0; i < other.nb_place_libre; ++i) {
            tab[i] = other.tab[i];
        }
    } else {
        tab = nullptr;
    }
}

Parking::Parking(Parking&& other) noexcept
    : dimx(other.dimx), dimy(other.dimy), prix_park(other.prix_park), id_park(other.id_park),
      tab(other.tab), est_plein(other.est_plein), nb_place_libre(other.nb_place_libre),
      route_park(other.route_park), position_originale(other.position_originale),
      internal_roads(std::move(other.internal_roads)), entrance(other.entrance), exit(other.exit) {
    other.tab = nullptr;
    other.nb_place_libre = 0;
}

Parking& Parking::operator=(const Parking& other) {
    if (this != &other) {
        delete[] tab;
        dimx = other.dimx;
        dimy = other.dimy;
        prix_park = other.prix_park;
        id_park = other.id_park;
        est_plein = other.est_plein;
        nb_place_libre = other.nb_place_libre;
        route_park = other.route_park;
        position_originale = other.position_originale;
        internal_roads = other.internal_roads;
        entrance = other.entrance;
        exit = other.exit;
        if (other.tab && other.nb_place_libre > 0) {
            tab = new Place[other.nb_place_libre];
            for (int i = 0; i < other.nb_place_libre; ++i) {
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
        dimx = other.dimx;
        dimy = other.dimy;
        prix_park = other.prix_park;
        id_park = other.id_park;
        tab = other.tab;
        est_plein = other.est_plein;
        nb_place_libre = other.nb_place_libre;
        route_park = other.route_park;
        position_originale = other.position_originale;
        internal_roads = std::move(other.internal_roads);
        entrance = other.entrance;
        exit = other.exit;
        other.tab = nullptr;
        other.nb_place_libre = 0;
    }
    return *this;
}

void Parking::affecter_tableau(int taille) {
    if (taille > 0) {
        delete[] tab; // Free existing memory
        tab = new Place[taille];
        set_nb_place_libre(taille);
    } else {
        std::cout << "Erreur: taille invalide pour le tableau." << std::endl;
    }
}

void Parking::set_nb_place_libre(int nb_place) {
    nb_place_libre = nb_place;
    est_plein = (nb_place_libre == 0);
}

const std::vector<Route>& Parking::get_internal_roads() const {
    return internal_roads;
}

void Parking::add_internal_road(const Route& road) {
    internal_roads.push_back(road);
}

void Parking::set_exit(Position e) {
    exit = e;
}

Position Parking::get_exit() const {
    return exit;
}

int Parking::get_dimx() const { return dimx; }
void Parking::set_dimx(int x) { dimx = x; }
int Parking::get_dimy() const { return dimy; }
void Parking::set_dimy(int y) { dimy = y; }
Position Parking::get_position() const { return position_originale; }
void Parking::set_position(Position p) { position_originale = p; }
float Parking::get_prix() const { return prix_park; }
void Parking::set_prix(float prix_propose) { prix_park = prix_propose; }
int Parking::get_id_park() const { return id_park; }
void Parking::set_id_park(int identif) { id_park = identif; }

Place Parking::get_Place(int x) const {
    if (tab && x >= 0 && x < nb_place_libre) {
        return tab[x];
    }
    std::cerr << "Erreur: accès invalide à la place " << x << std::endl;
    return Place();
}

void Parking::set_Place(int x, Place p) {
    if (tab && x >= 0 && x < nb_place_libre) {
        tab[x] = p;
    } else {
        std::cerr << "Erreur: accès invalide à la place " << x << std::endl;
    }
}

bool Parking::get_est_plein() const { return est_plein; }
void Parking::set_est_plein(bool libre) { est_plein = libre; }
int Parking::get_nb_place_libre() const { return nb_place_libre; }
Route Parking::get_route_park() const { return route_park; }
void Parking::set_route_park(Route r) { route_park = r; }
void Parking::set_entrance(Position e) { entrance = e; }
Position Parking::get_entrance() const { return entrance; }

void Parking::test_regression() {
    // A compléter
}