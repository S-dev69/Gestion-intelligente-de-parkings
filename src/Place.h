#ifndef _PLACE
#define _PLACE
#include "Position.h"

struct Place {
	// Position de la place
	Position pos_place ;
	// Longueur (abscisses)
	int longueur ;
	// Largeur (ordonnées)
	int largeur ;
	// Indique la disponibilité de la place
	bool dispo ;
	// Construit une place à l'origine
	Place() ;
	// Construit une place en utilisant les données en paramètres
	Place( Position p ,int lo, int la, bool da) ;
	// Détruit la place
	~Place() ;
} ;

#endif
