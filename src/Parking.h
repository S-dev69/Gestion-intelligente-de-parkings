#ifndef _PARKING_H
#define _PARKING_H

#include "Position.h"
#include "Place.h"
#include "Route.h"

/**
 * @class Parking
 * @brief Classe représentant un parking avec ses caractéristiques et fonctionnalités.
 */
class Parking {
    private:
        int dimX;  ///< Largeur du parking
        int dimY;  ///< Hauteur du parking
        Position Position_Originale;  ///< Position initiale du parking
        float PrixPark;  ///< Prix du stationnement
        int idPark;  ///< Identifiant unique du parking
        Place * tab;  ///< Tableau des places du parking
        bool Est_Plein;  ///< Indique si le parking est plein
        int NbPlaceLibre;  ///< Nombre de places libres
        Route route_park;  ///< Route associée au parking

    public:
        /**
         * @brief Constructeur par défaut de la classe Parking.
         */
        Parking();

        /**
         * @brief Destructeur de la classe Parking.
         */
        ~Parking();

        /**
         * @brief Récupère la largeur du parking.
         * @return La largeur du parking.
         */
        int get_dimX() const;

        /**
         * @brief Définit la largeur du parking.
         * @param x Nouvelle largeur du parking.
         */
        void set_dimX(int x);

        /**
         * @brief Récupère la hauteur du parking.
         * @return La hauteur du parking.
         */
        int get_dimY() const;

        /**
         * @brief Définit la hauteur du parking.
         * @param y Nouvelle hauteur du parking.
         */
        void set_dimY(int y);

        /**
         * @brief Récupère la position du parking.
         * @return La position actuelle du parking.
         */
        Position get_Position() const;

        /**
         * @brief Définit la position du parking.
         * @param p Nouvelle position du parking.
         */
        void set_Position(Position p);

        /**
         * @brief Récupère le prix du stationnement.
         * @return Le prix du parking.
         */
        float get_Prix() const;

        /**
         * @brief Définit le prix du stationnement.
         * @param PrixProposer Nouveau prix proposé.
         */
        void set_Prix(float PrixProposer);

        /**
         * @brief Définit l'identifiant du parking.
         * @param identif Identifiant du parking.
         */
        void set_idPark(int identif);

        /**
         * @brief Récupère l'identifiant du parking.
         * @return L'identifiant du parking.
         */
        int get_idPark() const;

        /**
         * @brief Indique si le parking est plein.
         * @return true si le parking est plein, false sinon.
         */
        
        Place get_Place(int x) const ;
        void set_Place(int x, Place p) ;
        
        bool get_EstPlein() const;

        /**
         * @brief Définit l'état de remplissage du parking.
         * @param libre true si le parking est plein, false sinon.
         */
        void set_EstPlein(bool libre);

        /**
         * @brief Récupère le nombre de places libres dans le parking.
         * @return Nombre de places libres.
         */
        int get_NbPlaceLibre() const;

        /**
         * @brief Définit le nombre de places libres dans le parking.
         * @param nbPlace Nombre de places libres.
         */
        void set_NbPlaceLibre(int nbPlace);

        /**
         * @brief Récupère la route associée au parking.
         * @return La route du parking.
         */
        Route get_route_park() const;

        /**
         * @brief Définit la route associée au parking.
         * @param r Nouvelle route du parking.
         */
        void set_route_park(Route r);
        void affecter_tableau(int taille) ;
        bool contient(const Place& p) const;
		Position get_entree() const;
};

#endif
