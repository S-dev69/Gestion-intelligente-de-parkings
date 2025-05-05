#ifndef PARKING_H
#define PARKING_H

#include "Place.h"
#include "Position.h"
#include "Route.h"
#include <vector>

class Parking {
private:
    int dimx, dimy;
    float prix_park;
    int id_park;
    Place* tab;
    bool est_plein;
    int nb_place_libre;
    Route route_park;
    Position position_originale;
    std::vector<Route> internal_roads;
    Position entrance;
    Position exit;

public:
    Parking();
    ~Parking();

    // Copy constructor
    Parking(const Parking& other);
    // Move constructor
    Parking(Parking&& other) noexcept;
    // Copy assignment operator
    Parking& operator=(const Parking& other);
    // Move assignment operator
    Parking& operator=(Parking&& other) noexcept;

    void affecter_tableau(int taille);
    const std::vector<Route>& get_internal_roads() const;
    void add_internal_road(const Route& road);
    Position get_exit() const;
    void set_exit(Position e);
    int get_dimx() const;
    void set_dimx(int x);
    int get_dimy() const;
    void set_dimy(int y);
    Position get_position() const;
    void set_position(Position p);
    float get_prix() const;
    void set_prix(float prix_propose);
    int get_id_park() const;
    void set_id_park(int identif);
    Place get_Place(int x) const;
    void set_Place(int x, Place p);
    bool get_est_plein() const;
    void set_est_plein(bool libre);
    int get_nb_place_libre() const;
    void set_nb_place_libre(int nb_place);
    Route get_route_park() const;
    void set_route_park(Route r);
    void set_entrance(Position e);
    Position get_entrance() const;
    void test_regression();
};

#endif