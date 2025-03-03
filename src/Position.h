#ifndef _POSITION_H
#define _POSITION_H

/**
 * @class Position
 * @brief Classe représentant une position en coordonnées (x, y).
 */
class Position {
    private:
        int pX; ///< Coordonnée X de la position
        int pY; ///< Coordonnée Y de la position

    public:
        /**
         * @brief Constructeur par défaut de la classe Position.
         */
        Position();

        /**
         * @brief Destructeur de la classe Position.
         */
        ~Position();

        /**
         * @brief Récupère la coordonnée X de la position.
         * @return La coordonnée X.
         */
        int get_pX();

        /**
         * @brief Définit la coordonnée X de la position.
         * @param x Nouvelle valeur pour la coordonnée X.
         */
        void set_pX(int x);

        /**
         * @brief Récupère la coordonnée Y de la position.
         * @return La coordonnée Y.
         */
        int get_pY();

        /**
         * @brief Définit la coordonnée Y de la position.
         * @param y Nouvelle valeur pour la coordonnée Y.
         */
        void set_pY(int y);
};

#endif
