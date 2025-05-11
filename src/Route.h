/**
 * @file Route.h
 * @brief Définition de la structure Route représentant une route avec une position, des dimensions et un sens.
 * 
 * Cette structure permet de définir une route en spécifiant sa position, ses dimensions (longueur et largeur)
 * ainsi que son orientation. Elle peut être utilisée pour gérer les informations liées aux routes dans un
 * système de gestion de circulation ou de cartographie.
 */

#ifndef _ROUTE
#define _ROUTE
#include "Position.h"

/**
 * @struct Route
 * @brief Structure représentant une route avec ses caractéristiques.
 * 
 * La structure Route permet de stocker les informations relatives à une route,
 * y compris sa position, ses dimensions et son orientation. Elle inclut un constructeur
 * permettant d'initialiser ces valeurs et un destructeur pour nettoyer les ressources si nécessaire.
 */
struct Route {
    Position route; ///< Position de la route (origine de la route).
    int longueur;   ///< Longueur de la route (abscisse).
    int largeur;    ///< Largeur de la route (ordonnée).
    char sens;      ///< Sens de la route : 'o' (gauche), 'e' (droite), 'n' (haut), 's' (bas).

    /**
     * @brief Constructeur par défaut de la structure Route.
     * 
     * Ce constructeur initialise une route avec des valeurs par défaut :
     * - Position initialisée à l'origine (selon la structure Position)
     * - Longueur et largeur à 0
     * - Sens par défaut à 'e' (droite)
     */
    Route();

    /**
     * @brief Constructeur paramétré de la structure Route.
     * 
     * Ce constructeur permet de créer une route en spécifiant sa position, ses dimensions et son orientation.
     * 
     * @param r Position de la route, représentant la position de départ.
     * @param lo Longueur de la route, définie selon l'axe des abscisses.
     * @param la Largeur de la route, définie selon l'axe des ordonnées.
     * @param s Sens de la route, spécifié par un caractère : 
     *          'o' = gauche, 'e' = droite, 'n' = haut, 's' = bas.
     */
    Route(Position r, int lo, int la, char s);

    /**
     * @brief Destructeur de la structure Route.
     * 
     * Ce destructeur est utilisé pour détruire une instance de Route et libérer les ressources associées si nécessaire.
     */
    ~Route();
};

#endif // _ROUTE
