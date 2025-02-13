#ifndef _PLACE
#define _PLACE

struct Place {
	// Position des abscisses de base
	int x ;
	// Position des ordonnées de base
	int y ;
	// Longueur (abscisses)
	int longueur ;
	// Largeur (ordonnées)
	int largeur ;
	// Indique la disponibilité de la place
	bool dispo ;
	// Construit une place à l'origine
	Place() ;
	// Construit une place en utilisant les données en paramètres
	Place(int xo, int yo, int lo, int la, bool da) ;
	// Détruit la place
	~Place() ;
} ;

#endif
