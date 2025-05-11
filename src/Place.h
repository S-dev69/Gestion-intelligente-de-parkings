/**
 * @file Place.h
 * @brief Définition de la structure Place représentant une place avec une position, des dimensions et une disponibilité.
 * 
 * Cette structure permet de définir une place en spécifiant sa position, ses dimensions (longueur et largeur)
 * ainsi que sa disponibilité (si elle est libre ou occupée). Elle est utilisée pour gérer les places de parking,
 * les emplacements disponibles et leur occupation.
 */

#ifndef _PLACE
#define _PLACE
#include "Position.h"

/**
 * @struct Place
 * @brief Structure représentant une place avec ses caractéristiques.
 * 
 * La structure Place permet de stocker les informations relatives à une place,
 * y compris sa position, ses dimensions (longueur et largeur) et son état de disponibilité.
 * Elle permet de savoir si la place est occupée ou disponible.
 */
struct Place {
    Position pos_place; ///< Position de la place.
    int longueur;       ///< Longueur de la place (abscisse).
    int largeur;        ///< Largeur de la place (ordonnée).
    bool dispo;         ///< Indique si la place est disponible (true) ou occupée (false).

    /**
     * @brief Constructeur par défaut de la structure Place.
     * 
     * Ce constructeur initialise une place avec des valeurs par défaut :
     * - Position initialisée à l'origine (selon la structure Position)
     * - Longueur et largeur à 0
     * - Disponibilité à false (place non disponible par défaut)
     */
    Place();

    /**
     * @brief Constructeur paramétré de la structure Place.
     * 
     * Ce constructeur permet de créer une place en spécifiant sa position, ses dimensions
     * et son état de disponibilité.
     * 
     * @param p Position de la place, définie selon la structure Position.
     * @param lo Longueur de la place (abscisse).
     * @param la Largeur de la place (ordonnée).
     * @param da Disponibilité de la place (true si la place est disponible, false si elle est occupée).
     */
    Place(Position p, int lo, int la, bool da);

    /**
     * @brief Destructeur de la structure Place.
     * 
     * Le destructeur est utilisé pour détruire une instance de Place et libérer
     * les ressources associées si nécessaire.
     */
    ~Place();
};

#endif // _PLACE
