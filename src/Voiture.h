#ifndef VOITURE_H
#define VOITURE_H

#include <string>
#include <SFML/Graphics.hpp>
#include "Parking.h"
#include "Place.h"
#include "Position.h"
#include <string.h>
using namespace std;
#include <vector>
#include <cmath>
#include <unistd.h>
#include <cstdlib>
#include <ctime>
#include "Parking.h"
#include "Place.h"
#include "Position.h"
#include "Route.h"
#include <fstream>
#include <iostream>
#include <string.h>


enum VoitureState {
    MOVING_TO_ROAD,
    MOVING_TO_ENTRANCE,
    MOVING_TO_SPOT,
    PARKED,
    LEAVING
};
struct Conducteur {
    std::string nom;
    std::string prenom;
    int prix_max_reservation;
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
    Parking* targetParking;  // Parking cible
    Place* targetPlace;      // Place cible
    sf::Color color;         // Couleur de la voiture
    int parkedTimer;         // Compteur de temps passé garé

public:
    Voiture();
    ~Voiture();
    bool negocierAvecParking(Parking* parking, std::vector<Parking>& parkings, std::vector<Place>& places, string name);
    void deplacerVoiture(const Route& route, std::vector<Parking>& parkings, std::vector<Place>& places, string name);
    void payer(Parking &p);
    std::string get_marque() const;
    void set_marque(std::string m);
    std::string get_modele() const;
    void set_modele(std::string mdl);
    Position get_position_voiture() const;
    void set_position_voiture(Position pv);
    unsigned int get_vitesse() const;
    void set_vitesse(unsigned int v);
    void quitterParking(Parking &pi, Place &pli);

    void set_targetParking(Parking* p);
    Parking* get_targetParking() const;  // Nouvelle méthode ajoutée
    sf::Color get_color() const;
    VoitureState get_state() const;
    void set_state(VoitureState s);
    void set_targetPlace(Place* p);

    int get_parkedTimer() const;
    void increment_parkedTimer();
    void reset_parkedTimer();
    string get_nom() const;
    string get_prenom() const ;

};








#endif
