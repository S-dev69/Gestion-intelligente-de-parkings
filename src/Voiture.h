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
    Parking* target_parking;
    Place* target_place;
    int parked_timer;
    sf::Color color;
    Orientation orientation;
    float round_about_angle;
    float exit_angle;
    int movement_step;
    char initial_direction;
    float angle;

public:
    Voiture();
    ~Voiture();

    void deplacer_voiture(const Route& route, std::vector<Parking>& parkings, std::vector<Place>& places, std::vector<Voiture>& voitures);
    bool negocier_avec_parking(Parking* parking, std::vector<Parking>& parkings, std::vector<Place>& places);
    float find_nearest_roady(float placey, Parking* parking);
    void payer(Parking &p);
    void quitter_parking(Parking &pi, Place &pli);

    std::string get_marque() const;
    void set_marque(std::string m);
    std::string get_modele() const;
    void set_modele(std::string mdl);
    Position get_position_voiture() const;
    void set_position_voiture(Position pv);
    unsigned int get_vitesse() const;
    void set_vitesse(unsigned int v);
    void set_target_parking(Parking* p);
    Parking* get_target_parking() const;
    sf::Color get_color() const;
    VoitureState get_state() const;
    void set_state(VoitureState s);
    void set_target_place(Place* p);
    int get_parked_timer() const;
    void increment_parked_timer();
    void reset_parked_timer();
    std::string get_nom() const;
    std::string get_prenom() const;
    Orientation get_orientation() const;
    void set_orientation(Orientation o);
    void set_initial_direction(char dir);
    char get_initial_direction() const;
    float get_angle() const;
    void set_angle(float a);
    float get_round_about_angle() const; // Added declaration
    void test_regression();
};

#endif