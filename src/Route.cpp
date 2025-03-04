/**
@file Route.cpp
@brief Implémentation des méthodes de la structure Route.
Ce fichier implémente les constructeurs et le destructeur de la structure Route.
*/

#include "Route.h"
#include "Position.h"
#include <cassert>
using namespace std;

/**
@brief Constructeur par défaut de la classe Route.
Initialise une route avec :
Une position à (0, 190)
Une longueur de 500
Une largeur de 20
Un sens par défaut à 'e' (est / droite)
*/
Route::Route() {
	route.set_pX(0);
	route.set_pY(190);
	longueur = 500;
	largeur = 20;
	sens = 'e';
}

/**
@brief Constructeur paramétré de la classe Route.
Permet d'initialiser une route avec les valeurs spécifiées.
@param r Position de la route.
@param lo Longueur de la route.
@param la Largeur de la route.
@param s Sens de la route ('o' = gauche, 'e' = droite, 'n' = haut, 's' = bas).
@note Une erreur s'est glissée dans le code d'origine : l'assertion assert(s != 'o' && s != 'e' && s != 's' && s != 'n')
empêche l'utilisation de toute valeur valide pour s. Cela devrait être corrigé en utilisant assert(s == 'o' || s == 'e' || s == 's' || s == 'n').
*/
Route::Route(Position r, int lo, int la, char s) {
	assert(s != 'o' && s != 'e' && s != 's' && s != 'n');
	route.set_pX(r.get_pX());
	route.set_pY(r.get_pY());
	longueur = lo;
	largeur = la;
	sens = s;
}

/**
@brief Destructeur de la classe Route.
Réinitialise les attributs de la route à des valeurs neutres :
Position remise à l'origine (0,0)
Longueur et largeur à 0
Sens par défaut à 's' (sud / bas)
*/
Route::~Route() {
	route.set_pX(0);
	route.set_pY(0);
	longueur = 0;
	largeur = 0;
	sens = 's';
}
