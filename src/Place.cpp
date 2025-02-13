#include "Place.h"

Place::Place() {
	x = 0 ;
	y = 0 ;
	longueur = 1 ;
	largeur = 1 ;
	dispo = false ;
}

Place::Place(int xo, int yo, int lo, int la, bool da) {
	x = xo ;
	y = yo ;
	longueur = lo ;
	largeur = la ;
	dispo = da ;
}

Place::~Place() {
	x = 0 ;
	y = 0 ;
	longueur = 0 ;
	largeur = 0 ;
	dispo = false ;
}
