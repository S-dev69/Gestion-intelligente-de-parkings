#ifndef _ROUTE
#define _ROUTE

struct Route {
	// Position des abscisses de base
	int x ;
	// Position des ordonnées de base
	int y ;
	// Longueur (abscisses)
	int longueur ;
	// Largeur (ordonnées)
	int largeur ;
	// Sens de la route ("o" = gauche, "e" = droite, "n" = haut, "s" = bas)
	char sens ;
	// Construit la route
	Route() ;
	// Construit la route avec les données en paramètre
	Route(int xo, int yo, int lo, int la, char s) ;
	// Détruit la route
	~Route() ;
} ;

#endif
