#ifndef _PARKING
#define _PARKING
#include "Position.h"
#include "Place.h"
#include "Route.h"
class Parking{
    private:

    int dimX, dimY;
    Position Position_Originale;
    float PrixPark;
    int idPark;
    Place * tab;
    bool Est_Plein; 
    int NbPlaceLibre;
    Route route_park ;

    public:

    Parking();
    ~Parking();
    int get_dimX();
    void set_dimX(int x);
    int get_dimY();
    void set_dimY(int y);
    Position get_Position() ;
    void set_Position(Position p) ;
    float get_Prix();
    void set_Prix(float PrixProposer);
    void set_idPark(int identif);
    int get_idPark();
    bool get_EstPlein();
    void set_EstPlein(bool libre);
    int get_NbPlaceLibre();
    void set_NbPlaceLibre( int nbPlace);
	Route get_route_park() ;
	void set_route_park(Route r) ;
};






#endif
