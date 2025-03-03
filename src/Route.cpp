#include "Route.h"
#include "Position.h"
#include <cassert>
using namespace std ;

Route::Route() {
	route.set_pX(0) ;
	route.set_pY(190)  ;
	longueur = 500 ;
	largeur = 20 ;
	sens = 'e' ;
}

Route::Route(Position r, int lo, int la, char s) {
	assert(s != 'o' && s != 'e' && s != 's' && s != 'n') ;
	route.set_pX(r.get_pX())  ;
	route.set_pY(r.get_pY())  ;
	longueur = lo ;
	largeur = la ;
	sens = s ;
}

Route::~Route() {
	route.set_pX (0) ;
	route.set_pY (0 );
	longueur = 0 ;
	largeur = 0 ;
	sens = 's' ;
}
