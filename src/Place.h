/**
@file Place.h
@brief Définition de la structure Place représentant une place avec une position, des dimensions et une disponibilité.
Cette structure permet de définir une place en spécifiant sa position,
ses dimensions (longueur et largeur) ainsi que sa disponibilité.
*/

#ifndef _PLACE
#define _PLACE
#include "Position.h"

/**
@struct Place
@brief Structure représentant une place avec ses caractéristiques.
La structure Place permet de stocker les informations relatives à une place,
y compris sa position, ses dimensions et son état de disponibilité.
*/
struct Place {
	Position pos_place; ///< Position de la place.
	int longueur; ///< Longueur de la place (abscisse).
	int largeur; ///< Largeur de la place (ordonnée).
	bool dispo; ///< Indique si la place est disponible (true) ou occupée (false).
	/**
	@brief Constructeur par défaut de la structure Place.
	Initialise une place avec des valeurs par défaut :
	Position initialisée à l'origine (selon Position)
	Longueur et largeur à 0
	Disponibilité à false (non disponible par défaut)
	*/
	Place();
	/**
	@brief Constructeur paramétré de la structure Place.
	Permet de créer une place en spécifiant sa position, ses dimensions et son état de disponibilité.
	@param p Position de la place.
	@param lo Longueur de la place.
	@param la Largeur de la place.
	@param da Disponibilité de la place (true pour disponible, false pour occupée).
	*/
	Place(Position p, int lo, int la, bool da);
	/**
	@brief Destructeur de la structure Place.
	Détruit une instance de Place si nécessaire.
	*/
	~Place();
	};
#endif // _PLACE
