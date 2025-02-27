#include "Route.h"
#include <cassert>
using namespace std ;

Route::Route() {
	position_route.pX = 0 ;
	position_route.pY = 190 ;
	longueur = 500 ;
	largeur = 20 ;
	sens = "e" ;
}

Route::Route(Position r, int lo, int la, char s) {
	assert(s != "o" || s != "e" || s != "s" || s != "n", "The circulation's sens can only be 's' or 'n' or 'o' or 'e'") ;
	position_route.pX = r.pX ;
	position_route.pY = r.pY ;
	longueur = lo ;
	largeur = la ;
	sens = s ;
}

Route::~Route() {
	position_route.pX = 0 ;
	position_route.pY = 0 ;
	longueur = 0 ;
	largeur = 0 ;
	sens = "s" ;
}
