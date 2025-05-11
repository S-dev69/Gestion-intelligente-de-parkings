#ifndef VOITURE_H
#define VOITURE_H

#include <string>
#include <SFML/Graphics.hpp>
#include "Position.h"
#include "Parking.h"
#include "Place.h"

/**
 * @enum VoitureState
 * @brief Enumération des différents états d'une voiture.
 */
enum VoitureState {
    MOVING_TO_ROAD,            /**< La voiture se déplace vers la route */
    APPROACHING_ROUNDABOUT,    /**< La voiture approche d'un rond-point */
    CIRCULATING_IN_ROUNDABOUT, /**< La voiture circule dans le rond-point */
    MOVING_TO_ENTRANCE,       /**< La voiture se déplace vers l'entrée d'un parking */
    MOVING_TO_SPOT,           /**< La voiture se déplace vers une place de parking */
    PARKED,                   /**< La voiture est stationnée */
    LEAVING                   /**< La voiture quitte le parking */
};

/**
 * @enum Orientation
 * @brief Enumération des orientations possibles pour la voiture.
 */
enum Orientation {
    HORIZONTAL, /**< Orientation horizontale */
    VERTICAL    /**< Orientation verticale */
};

/**
 * @struct Conducteur
 * @brief Structure représentant un conducteur.
 */
struct Conducteur {
    std::string nom;                  /**< Nom du conducteur */
    std::string prenom;               /**< Prénom du conducteur */
    float prix_max_reservation;       /**< Prix maximum que le conducteur est prêt à réserver pour une place */
    float solde;                      /**< Solde du conducteur */
};

/**
 * @class Voiture
 * @brief Classe représentant une voiture dans un système de gestion de parking et de circulation.
 */
class Voiture {
private:
    Conducteur conducteur_voiture;  /**< Conducteur associé à la voiture */
    unsigned int vitesse;           /**< Vitesse de la voiture */
    std::string marque;             /**< Marque de la voiture */
    std::string modele;             /**< Modèle de la voiture */
    Position position_voiture;      /**< Position actuelle de la voiture */
    VoitureState state;             /**< État actuel de la voiture */
    Parking* target_parking;        /**< Parking ciblé par la voiture */
    Place* target_place;            /**< Place ciblée par la voiture */
    int parked_timer;               /**< Compteur pour suivre combien de temps la voiture est stationnée */
    sf::Color color;                /**< Couleur de la voiture */
    Orientation orientation;        /**< Orientation de la voiture */
    float round_about_angle;        /**< Angle du rond-point (pour les déplacements dans le rond-point) */
    float exit_angle;               /**< Angle pour sortir du parking ou du rond-point */
    int movement_step;              /**< Étape du mouvement de la voiture */
    char initial_direction;         /**< Direction initiale de la voiture */
    float angle;                    /**< Angle actuel de la voiture */
    float total_angle_traveled;

public:
    /**
     * @brief Constructeur par défaut de la classe Voiture.
     */
    Voiture();

    /**
     * @brief Destructeur de la classe Voiture.
     */
    ~Voiture();

    /**
     * @brief Déplace la voiture selon la route, les parkings et les places disponibles.
     * 
     * @param route La route à suivre pour déplacer la voiture.
     * @param parkings Liste des parkings disponibles.
     * @param places Liste des places disponibles dans les parkings.
     * @param voitures Liste des voitures présentes dans le système.
     */
    void deplacer_voiture(const Route& route, std::vector<Parking>& parkings, std::vector<Place>& places, std::vector<Voiture>& voitures);

    /**
     * @brief Négocie avec le parking pour réserver une place.
     * 
     * @param parking Parking avec lequel la voiture négocie.
     * @param parkings Liste des parkings disponibles.
     * @param places Liste des places dans les parkings.
     * @return true si la négociation est réussie, false sinon.
     */
    bool negocier_avec_parking(Parking* parking, std::vector<Parking>& parkings, std::vector<Place>& places);

    /**
     * @brief Trouve la route la plus proche d'une place de parking.
     * 
     * @param placey Coordonnée Y de la place.
     * @param parking Parking où se trouve la place.
     * @return Distance de la route la plus proche.
     */
    float find_nearest_roady(float placey, Parking* parking);

    /**
     * @brief Effectue le paiement pour le stationnement.
     * 
     * @param p Parking dans lequel la voiture est stationnée.
     */
    void payer(Parking &p);

    /**
     * @brief Quitte le parking et la place associée.
     * 
     * @param pi Parking à quitter.
     * @param pli Place à libérer.
     */
    void quitter_parking(Parking &pi, Place &pli);

    /**
     * @brief Récupère la marque de la voiture.
     * 
     * @return La marque de la voiture.
     */
    std::string get_marque() const;

    /**
     * @brief Modifie la marque de la voiture.
     * 
     * @param m La nouvelle marque.
     */
    void set_marque(std::string m);

    /**
     * @brief Récupère le modèle de la voiture.
     * 
     * @return Le modèle de la voiture.
     */
    std::string get_modele() const;

    /**
     * @brief Modifie le modèle de la voiture.
     * 
     * @param mdl Le nouveau modèle.
     */
    void set_modele(std::string mdl);

    /**
     * @brief Récupère la position actuelle de la voiture.
     * 
     * @return La position de la voiture.
     */
    Position get_position_voiture() const;

    /**
     * @brief Modifie la position de la voiture.
     * 
     * @param pv La nouvelle position de la voiture.
     */
    void set_position_voiture(Position pv);

    /**
     * @brief Récupère la vitesse de la voiture.
     * 
     * @return La vitesse de la voiture.
     */
    unsigned int get_vitesse() const;

    /**
     * @brief Modifie la vitesse de la voiture.
     * 
     * @param v La nouvelle vitesse.
     */
    void set_vitesse(unsigned int v);

    /**
     * @brief Définit le parking ciblé par la voiture.
     * 
     * @param p Le parking cible.
     */
    void set_target_parking(Parking* p);

    /**
     * @brief Récupère le parking ciblé par la voiture.
     * 
     * @return Le parking cible.
     */
    Parking* get_target_parking() const;

    /**
     * @brief Récupère la couleur de la voiture.
     * 
     * @return La couleur de la voiture.
     */
    sf::Color get_color() const;

    /**
     * @brief Récupère l'état actuel de la voiture.
     * 
     * @return L'état de la voiture.
     */
    VoitureState get_state() const;

    /**
     * @brief Modifie l'état de la voiture.
     * 
     * @param s Le nouvel état.
     */
    void set_state(VoitureState s);

    /**
     * @brief Définit la place ciblée par la voiture.
     * 
     * @param p La place cible.
     */
    void set_target_place(Place* p);

    /**
     * @brief Récupère le timer de stationnement.
     * 
     * @return Le timer de stationnement.
     */
    int get_parked_timer() const;

    /**
     * @brief Incrémente le timer de stationnement.
     */
    void increment_parked_timer();

    /**
     * @brief Réinitialise le timer de stationnement.
     */
    void reset_parked_timer();

    /**
     * @brief Récupère le nom du conducteur.
     * 
     * @return Le nom du conducteur.
     */
    std::string get_nom() const;

    /**
     * @brief Récupère le prénom du conducteur.
     * 
     * @return Le prénom du conducteur.
     */
    std::string get_prenom() const;

    /**
     * @brief Récupère l'orientation de la voiture.
     * 
     * @return L'orientation de la voiture.
     */
    Orientation get_orientation() const;

    /**
     * @brief Modifie l'orientation de la voiture.
     * 
     * @param o La nouvelle orientation.
     */
    void set_orientation(Orientation o);

    /**
     * @brief Définit la direction initiale de la voiture.
     * 
     * @param dir La direction initiale.
     */
    void set_initial_direction(char dir);

    /**
     * @brief Récupère la direction initiale de la voiture.
     * 
     * @return La direction initiale de la voiture.
     */
    char get_initial_direction() const;

    /**
     * @brief Récupère l'angle actuel de la voiture.
     * 
     * @return L'angle actuel de la voiture.
     */
    float get_angle() const;

    /**
     * @brief Modifie l'angle de la voiture.
     * 
     * @param a Le nouvel angle.
     */
    void set_angle(float a);

    /**
     * @brief Récupère l'angle du rond-point pour la voiture.
     * 
     * @return L'angle du rond-point.
     */
    float get_round_about_angle() const;

    /**
     * @brief Méthode de test de régression pour la voiture.
     */
    void test_regression();
};

#endif
