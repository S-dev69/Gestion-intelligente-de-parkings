#ifndef VOITURE_H
#define VOITURE_H

#include <string>
#include <vector>
#include "Parking.h"
#include "Place.h"
#include "Position.h"
#include "Route.h"
#include "Date.h"

class Voiture {
public:
    // Constructeur et destructeur
    Voiture();
    ~Voiture();
    
    // Méthodes pour les attributs de la voiture
    std::string get_marque() const;
    void set_marque(std::string m);
    std::string get_modele() const;
    void set_modele(std::string mdl);
    Position get_position_voiture() const;
    void set_position_voiture(Position pv);
    unsigned int get_vitesse() const;
    void set_vitesse(unsigned int v);
    
    // Méthodes liées au parking
    bool negocierAvecParking(Parking* parking, std::vector<Parking>& parkings, std::vector<Place>& places);
    void deplacerVoiture(const Route& route, std::vector<Parking>& parkings, std::vector<Place>& places);
    void quitterParking(Parking& pi, Place& pli);
    void payer(Parking &p);
    void set_targetParking(Parking* p);
    Parking* get_targetParking() const;
    void set_targetPlace(Place* p);
    int get_parkedTimer() const;
    void increment_parkedTimer();
    void reset_parkedTimer();

    // Récupérer l'état et la couleur de la voiture
    sf::Color get_color() const;
    VoitureState get_state() const;
    void set_state(VoitureState s);

    // Getter pour le nom et prénom du conducteur
    std::string get_nom() const;
    std::string get_prenom() const;

private:
    // Attributs de la voiture
    struct Conducteur {
        std::string nom;
        std::string prenom;
        float prix_max_reservation;
        float solde;
    } conducteur_voiture;

    std::string marque;
    std::string modele;
    Position position_voiture;
    unsigned int vitesse;
    VoitureState state;
    Parking* targetParking;
    Place* targetPlace;
    int parkedTimer;
    sf::Color color;
    
    // Fonction pour loguer la négociation
    void logNegociation(const Voiture& voiture, const Parking* parking, float prixInitial, float prixFinal, bool succes);
};

#endif // VOITURE_H
