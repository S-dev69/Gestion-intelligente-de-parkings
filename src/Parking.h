#ifndef _PARKING_H
#define _PARKING_H
#include "Position.h"
#include "Place.h" 

class Parking {
    private:
<<<<<<< HEAD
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
	    void set_dimY();
	    float get_Prix();
	    void set_Prix(float PrixProposer);
	    int get_idPark();
	    bool get_EstPlein();
	    void set_EstPlein(bool libre);
	    int get_NbPlaceLibre();
	    void set_NbPlaceLibre( int nbPlace);
=======
    int dimX, dimY;
    Position Position_Originale;
    float PrixPark;
    int idPark;
    Place* tab;             
    bool Est_Plein;
    int NbPlaceLibre;

    public:
    
    Parking();                     
    ~Parking();                     

    int get_dimX() const;
    void set_dimX(int x);

    int get_dimY() const;
    void set_dimY(int y);

    float get_Prix() const;
    void set_Prix(float PrixProposer);

    int get_idPark() const;
    void set_idPark(int IdP);

    bool get_EstPlein() const;
    void set_EstPlein(bool libre);
>>>>>>> eea78ba40bfd15312b8ed87e71b1c6f3d5a2b4a1

    int get_NbPlaceLibre() const;
    void set_NbPlaceLibre(int nbPlace);
};

<<<<<<< HEAD





=======
>>>>>>> eea78ba40bfd15312b8ed87e71b1c6f3d5a2b4a1
#endif
