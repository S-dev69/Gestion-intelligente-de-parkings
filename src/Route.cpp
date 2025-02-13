#include "Route.h"
#include <cassert>
using namespace std ;

Route::Route() {
	x = 0 ;
	y = 190 ;
	longueur = 500 ;
	largeur = 20 ;
	sens = "e" ;
}

Route::Route(int xo, int yo, int lo, int la, char s) {
	assert(s != "w" || s != "e" || s != "s" || s != "n", "The circulation's sens can only be 's' or 'n' or 'w' or 'e'") ;
	x = xo ;
	y = yo ;
	longueur = lo ;
	largeur = la ;
	sens = s ;
}

Route::~Route() {
	x = 0 ;
	y = 0 ;
	longueur = 0 ;
	largeur = 0 ;
	sens = "s" ;
}
