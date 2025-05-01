#ifndef VOITURE_H
#define VOITURE_H

#include <string>
#include <SFML/Graphics.hpp>
#include "Position.h"
#include "Parking.h"
#include "Place.h"

enum VoitureState {
    MOVING_TO_ROAD,
    APPROACHING_ROUNDABOUT,
    CIRCULATING_IN_ROUNDABOUT,
    MOVING_TO_ENTRANCE,
    MOVING_TO_SPOT,
    PARKED,
    LEAVING
};

enum Orientation {
    HORIZONTAL,
    VERTICAL
};

struct Conducteur {
    std::string nom;
    std::string prenom;
    float prix_max_reservation;
    float solde;
};

class Voiture {
private:
    Conducteur conducteur_voiture;
    unsigned int vitesse;
    std::string marque;
    std::string modele;
    Position position_voiture;
    VoitureState state;
    Parking* targetParking;
    Place* targetPlace;
    int parkedTimer;
    sf::Color color;
    Orientation orientation;
    float roundaboutAngle;
    float exitAngle;
    int movementStep;
    char initialDirection;
    float angle;

public:
    Voiture();
    ~Voiture();

    void deplacerVoiture(const Route& route, std::vector<Parking>& parkings, std::vector<Place>& places, std::vector<Voiture>& voitures);
    bool negocierAvecParking(Parking* parking, std::vector<Parking>& parkings, std::vector<Place>& places);
    float findNearestRoadY(float placeY, Parking* parking);
    void payer(Parking &p);
    void quitterParking(Parking &pi, Place &pli);

    std::string get_marque() const;
    void set_marque(std::string m);
    std::string get_modele() const;
    void set_modele(std::string mdl);
    Position get_position_voiture() const;
    void set_position_voiture(Position pv);
    unsigned int get_vitesse() const;
    void set_vitesse(unsigned int v);
    void set_targetParking(Parking* p);
    Parking* get_targetParking() const;
    sf::Color get_color() const;
    VoitureState get_state() const;
    void set_state(VoitureState s);
    void set_targetPlace(Place* p);
    int get_parkedTimer() const;
    void increment_parkedTimer();
    void reset_parkedTimer();
    std::string get_nom() const;
    std::string get_prenom() const;
    Orientation get_orientation() const;
    void set_orientation(Orientation o);
    void set_initialDirection(char dir);
    char get_initialDirection() const;
    float get_angle() const;
    void set_angle(float a);
    float get_roundaboutAngle() const; // Added declaration
};

#endif