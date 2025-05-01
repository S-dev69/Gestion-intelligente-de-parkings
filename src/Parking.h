#ifndef PARKING_H
#define PARKING_H

#include "Place.h"
#include "Position.h"
#include "Route.h"
#include <vector>

class Parking {
private:
    int dimX, dimY;
    float PrixPark;
    int idPark;
    Place* tab;
    bool Est_Plein;
    int NbPlaceLibre;
    Route route_park;
    Position Position_Originale;
    std::vector<Route> internalRoads;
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
    void set_NbPlaceLibre(int nbPlace);
    const std::vector<Route>& get_internalRoads() const;
    void add_internalRoad(const Route& road);
    void set_exit(Position e);
    Position get_exit() const;
    int get_dimX() const;
    void set_dimX(int x);
    int get_dimY() const;
    void set_dimY(int y);
    Position get_Position() const;
    void set_Position(Position p);
    float get_Prix() const;
    void set_Prix(float PrixProposer);
    int get_idPark() const;
    void set_idPark(int identif);
    Place get_Place(int x) const;
    void set_Place(int x, Place p);
    bool get_EstPlein() const;
    void set_EstPlein(bool libre);
    int get_NbPlaceLibre() const;
    Route get_route_park() const;
    void set_route_park(Route r);
    void set_entrance(Position e);
    Position get_entrance() const;
};

#endif