#ifndef PARKING_H
#define PARKING_H

#include "Position.h"
#include "Place.h"
#include "Route.h"

class Parking {
private:
    int dimX;
    int dimY;
    Position Position_Originale;
    float PrixPark;
    int idPark;
    Place* tab;
    bool Est_Plein;
    int NbPlaceLibre;
    Route route_park;
    Position entrance;  // Entrée du parking

public:
    Parking();
    ~Parking();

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
    void set_NbPlaceLibre(int nbPlace);
    Route get_route_park() const;
    void set_route_park(Route r);
    void affecter_tableau(int taille);

    // Ajout des méthodes manquantes
    void set_entrance(Position e);
    Position get_entrance() const;
};

#endif