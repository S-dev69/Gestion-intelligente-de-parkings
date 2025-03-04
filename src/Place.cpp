/**
@file Place.cpp
@brief Implémentation des méthodes de la structure Place.
Ce fichier implémente les constructeurs et le destructeur de la structure Place.
*/

#include "Place.h"
#include "Position.h"

/**
@brief Constructeur par défaut de la classe Place.
Initialise une place avec :
Une position à l'origine (0,0)
Une longueur de 1
Une largeur de 1
Une disponibilité à true (disponible)
*/
Place::Place() {
	pos_place.set_pX(0);
	pos_place.set_pY(0);
	longueur = 1;
	largeur = 1;
	dispo = true;
}

/**
@brief Constructeur paramétré de la classe Place.
Permet d'initialiser une place avec les valeurs spécifiées.
@param p Position de la place.
@param lo Longueur de la place.
@param la Largeur de la place.
@param da Disponibilité de la place (true pour disponible, false pour occupée).
*/
Place::Place(Position p, int lo, int la, bool da) {
	pos_place.set_pX(p.get_pX());
	pos_place.set_pY(p.get_pY());
	longueur = lo;
	largeur = la;
	dispo = da;
}

/**
@brief Destructeur de la classe Place.
Réinitialise les attributs de la place à des valeurs neutres :
Position remise à l'origine (0,0)
Longueur et largeur à 0
Disponibilité à false (indisponible)
*/
Place::~Place() {
	pos_place.set_pX(0);
	pos_place.set_pY(0);
	longueur = 0;
	largeur = 0;
	dispo = false;
}
