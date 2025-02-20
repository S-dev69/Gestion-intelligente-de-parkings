#ifndef _PARKING
#define _PARKING
#include "Position.h"
#include "Place.h"

class Parking{
    private:

    int dimX, dimY;
    Position Position_Originale;
    float PrixPark;
    int idPark;
    Place * tab;
    bool Est_Plein; 
    int NbPlaceLibre;

    public:

    Parking();
    ~Parking();
    int get_dimX();
    void set_dimX(int x);
    int get_dimY();
    void set_dimY(int y);
    float get_Prix();
    void set_Prix(float PrixProposer);
    void set_idPark(int identif);
    int get_idPark();
    bool get_EstPlein();
    void set_EstPlein(bool libre);
    int get_NbPlaceLibre();
    void set_NbPlaceLibre( int nbPlace);

};






#endif