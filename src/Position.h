/**
 * @file Position.h
 * @brief Définition de la classe Position représentant une position dans un espace 2D.
 * 
 * Cette classe permet de gérer une position définie par deux coordonnées : x (abscisse) et y (ordonnée).
 * Elle offre des méthodes pour accéder et modifier ces coordonnées, ainsi que pour comparer des objets
 * Position entre eux.
 */

#ifndef _POSITION
#define _POSITION

/**
 * @class Position
 * @brief Classe représentant une position dans un espace 2D.
 * 
 * La classe Position permet de définir une position par deux entiers, `px` pour l'abscisse et `py` pour
 * l'ordonnée. Elle offre des méthodes pour obtenir, définir et comparer ces coordonnées.
 */
class Position {
    public:
        /**
         * @brief Constructeur par défaut de la classe Position.
         * 
         * Ce constructeur initialise la position à (0, 0) par défaut.
         */
        Position();
    
        /**
         * @brief Constructeur paramétré de la classe Position.
         * 
         * Ce constructeur permet de spécifier directement les coordonnées x et y de la position.
         * 
         * @param x Coordonnée X (abscisse) de la position.
         * @param y Coordonnée Y (ordonnée) de la position.
         */
        Position(int x, int y);
    
        /**
         * @brief Destructeur de la classe Position.
         * 
         * Le destructeur est utilisé pour libérer les ressources associées à l'objet Position si nécessaire.
         */
        ~Position();

        /**
         * @brief Opérateur de comparaison pour vérifier si deux positions sont différentes.
         * 
         * Cette méthode permet de comparer deux objets Position. Elle retourne true si les positions
         * sont différentes, sinon false.
         * 
         * @param other L'autre objet Position avec lequel la comparaison est effectuée.
         * @return true si les positions sont différentes, false sinon.
         */
        bool operator!=(const Position& other) const;

        /**
         * @brief Récupère la coordonnée X de la position.
         * 
         * Cette méthode retourne la valeur de la coordonnée `px` de la position.
         * 
         * @return La coordonnée X (abscisse).
         */
        int get_px() const;
        
        /**
         * @brief Modifie la coordonnée X de la position.
         * 
         * Cette méthode permet de définir la valeur de la coordonnée `px` (abscisse) de la position.
         * 
         * @param x La nouvelle valeur pour la coordonnée X.
         */
        void set_px(int x);

        /**
         * @brief Récupère la coordonnée Y de la position.
         * 
         * Cette méthode retourne la valeur de la coordonnée `py` de la position.
         * 
         * @return La coordonnée Y (ordonnée).
         */
        int get_py() const;
        
        /**
         * @brief Modifie la coordonnée Y de la position.
         * 
         * Cette méthode permet de définir la valeur de la coordonnée `py` (ordonnée) de la position.
         * 
         * @param y La nouvelle valeur pour la coordonnée Y.
         */
        void set_py(int y);

        /**
         * @brief Méthode de test de régression pour la classe Position.
         * 
         * Cette méthode est utilisée pour effectuer des tests de régression sur les fonctionnalités
         * de la classe Position.
         */
        void test_regression();
    
    private:
        int px, py; ///< Coordonnées de la position : px (abscisse) et py (ordonnée).
};

#endif // _POSITION
