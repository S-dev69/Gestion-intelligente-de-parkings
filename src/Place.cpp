#include "Place.h"
#include "Position.h"
Place::Place() {
	pos_place.set_pX(0);
	pos_place.set_pY(0);
	longueur = 1 ;
	largeur = 1 ;
	dispo = false ;
}

Place::Place( Position p ,int lo, int la, bool da) {
	pos_place.set_pX(p.get_pX()) ;
	pos_place.set_pY(p.get_pY())  ;
	longueur = lo ;
	largeur = la ;
	dispo = da ;
}

Place::~Place() {
	pos_place.set_pX(0);
	pos_place.set_pY(0);
	longueur = 0 ;
	largeur = 0 ;
	dispo = false ;
}
