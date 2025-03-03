#ifndef _ROUTE
#define _ROUTE
#include "Position.h"
struct Route {
	// Position route
	Position route ;
	// Longueur (abscisses)
	int longueur ;
	// Largeur (ordonnées)
	int largeur ;
	// Sens de la route ("o" = gauche, "e" = droite, "n" = haut, "s" = bas)
	char sens ;
	// Construit la route
	Route() ;
	// Construit la route avec les données en paramètre
	Route(Position r, int lo, int la, char s) ;
	// Détruit la route
	~Route() ;
} ;

#endif
