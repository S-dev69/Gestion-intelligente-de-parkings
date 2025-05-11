#include "Parking.h"
#include <cassert>
#include <iostream>

// Constructeur par défaut de la classe Parking
Parking::Parking() 
    : dimx(0), dimy(0), prix_park(0.0), id_park(0), tab(nullptr), est_plein(true), nb_place_libre(0), entrance(Position(0, 0)), exit(Position(0, 0)) {}

// Destructeur de la classe Parking
Parking::~Parking() {
    // Libération de la mémoire allouée pour le tableau de places
    delete[] tab;
}

// Constructeur de copie
Parking::Parking(const Parking& other)
    : dimx(other.dimx), dimy(other.dimy), prix_park(other.prix_park), id_park(other.id_park),
      est_plein(other.est_plein), nb_place_libre(other.nb_place_libre), route_park(other.route_park),
      position_originale(other.position_originale), internal_roads(other.internal_roads),
      entrance(other.entrance), exit(other.exit) {
    // Copie du tableau de places si celui-ci existe
    if (other.tab && other.nb_place_libre > 0) {
        tab = new Place[other.nb_place_libre];
        for (int i = 0; i < other.nb_place_libre; ++i) {
            tab[i] = other.tab[i];
        }
    } else {
        tab = nullptr;
    }
}

// Constructeur de déplacement
Parking::Parking(Parking&& other) noexcept
    : dimx(other.dimx), dimy(other.dimy), prix_park(other.prix_park), id_park(other.id_park),
      tab(other.tab), est_plein(other.est_plein), nb_place_libre(other.nb_place_libre),
      route_park(other.route_park), position_originale(other.position_originale),
      internal_roads(std::move(other.internal_roads)), entrance(other.entrance), exit(other.exit) {
    // Transfert de la propriété du tableau et réinitialisation de l'objet source
    other.tab = nullptr;
    other.nb_place_libre = 0;
}

// Opérateur d'assignation par copie
Parking& Parking::operator=(const Parking& other) {
    if (this != &other) {
        // Libération de la mémoire actuelle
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
        // Copie du tableau de places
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

// Opérateur d'assignation par déplacement
Parking& Parking::operator=(Parking&& other) noexcept {
    if (this != &other) {
        // Libération de la mémoire actuelle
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
        // Réinitialisation de l'objet source
        other.tab = nullptr;
        other.nb_place_libre = 0;
    }
    return *this;
}

// Fonction pour allouer un tableau de places
void Parking::affecter_tableau(int taille) {
    if (taille > 0) {
        // Libération de l'ancien tableau s'il existe
        delete[] tab; 
        // Allocation d'un nouveau tableau
        tab = new Place[taille];
        set_nb_place_libre(taille);
    } else {
        std::cout << "Erreur: taille invalide pour le tableau." << std::endl;
    }
}

// Fonction pour définir le nombre de places libres
void Parking::set_nb_place_libre(int nb_place) {
    nb_place_libre = nb_place;
    // Mise à jour de l'état du parking (plein ou non)
    est_plein = (nb_place_libre == 0);
}

// Fonction pour obtenir les routes internes du parking
const std::vector<Route>& Parking::get_internal_roads() const {
    return internal_roads;
}

// Fonction pour ajouter une route interne
void Parking::add_internal_road(const Route& road) {
    internal_roads.push_back(road);
}

// Fonction pour définir la position de sortie
void Parking::set_exit(Position e) {
    exit = e;
}

// Fonction pour obtenir la position de sortie
Position Parking::get_exit() const {
    return exit;
}

// Getters et setters pour les attributs du parking
int Parking::get_dimx() const { 
    return dimx; 
}
void Parking::set_dimx(int x) { 
    dimx = x; 
}
int Parking::get_dimy() const { 
    return dimy; 
}
void Parking::set_dimy(int y) { 
    dimy = y; 
}
Position Parking::get_position() const { 
    return position_originale; 
}
void Parking::set_position(Position p) { 
    position_originale = p; 
}
float Parking::get_prix() const { 
    return prix_park; 
}
void Parking::set_prix(float prix_propose) { 
    prix_park = prix_propose; 
}
int Parking::get_id_park() const { 
    return id_park; 
}
void Parking::set_id_park(int identif) { 
    id_park = identif; 
}

// Fonction pour obtenir une place spécifique
Place Parking::get_Place(int x) const {
    if (tab && x >= 0 && x < nb_place_libre) {
        return tab[x];
    }
    std::cerr << "Erreur: accès invalide à la place " << x << std::endl;
    return Place();
}

// Fonction pour définir une place spécifique
void Parking::set_Place(int x, Place p) {
    if (tab && x >= 0 && x < nb_place_libre) {
        tab[x] = p;
    } else {
        std::cerr << "Erreur: accès invalide à la place " << x << std::endl;
    }
}

bool Parking::get_est_plein() const { 
    return est_plein; 
}
void Parking::set_est_plein(bool libre) { 
    est_plein = libre; 
}
int Parking::get_nb_place_libre() const { 
    return nb_place_libre; 
}
Route Parking::get_route_park() const { 
    return route_park; 
}
void Parking::set_route_park(Route r) { 
    route_park = r; 
}
void Parking::set_entrance(Position e) { 
    entrance = e; 
}
Position Parking::get_entrance() const { 
    return entrance; 
}
void Parking::test_regression() {
    // Test du constructeur par défaut
    Parking p1;
    assert(p1.get_dimx() == 0);
    assert(p1.get_dimy() == 0);
    assert(p1.get_prix() == 0.0f);
    assert(p1.get_id_park() == 0);
    assert(p1.get_est_plein() == true);
    assert(p1.get_nb_place_libre() == 0);
    assert(p1.get_position().get_px() == 0);
    assert(p1.get_position().get_py() == 0);
    assert(p1.get_entrance().get_px() == 0);
    assert(p1.get_entrance().get_py() == 0);
    assert(p1.get_exit().get_px() == 0);
    assert(p1.get_exit().get_py() == 0);

    // Test des setters et getters
    p1.set_dimx(100);
    p1.set_dimy(200);
    p1.set_prix(10.0f);
    p1.set_id_park(1);
    p1.set_nb_place_libre(5);
    p1.set_position(Position(50, 60));
    p1.set_entrance(Position(10, 20));
    p1.set_exit(Position(30, 40));

    assert(p1.get_dimx() == 100);
    assert(p1.get_dimy() == 200);
    assert(p1.get_prix() == 10.0f);
    assert(p1.get_id_park() == 1);
    assert(p1.get_nb_place_libre() == 5);
    assert(p1.get_est_plein() == false); // Car nb_place_libre > 0
    assert(p1.get_position().get_px() == 50);
    assert(p1.get_position().get_py() == 60);
    assert(p1.get_entrance().get_px() == 10);
    assert(p1.get_entrance().get_py() == 20);
    assert(p1.get_exit().get_px() == 30);
    assert(p1.get_exit().get_py() == 40);

    // Test de l'allocation du tableau
    p1.affecter_tableau(3);
    assert(p1.get_nb_place_libre() == 3);
}