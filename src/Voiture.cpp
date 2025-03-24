#include <iostream>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
using namespace std;
#include "Date.h"
#include "Voiture.h"
#include "Parking.h"
#include "Position.h"
#include "Route.h"
#include "Place.h"
#include <vector>
#include <cmath>

void Voiture::deplacerVoiture(const Route& route, std::vector<Parking>& parkings, std::vector<Place>& places) {
    Position currentPos = get_position_voiture();
    cout << "🚗 Position actuelle de la voiture : (" << currentPos.get_pX() << ", " << currentPos.get_pY() << ")" << endl;

<<<<<<< HEAD
    // Étape 1 : Avancer sur la route
    if (currentPos.get_pX() < 800) {
        set_position_voiture(Position(currentPos.get_pX() + 2, currentPos.get_pY()));
        cout << "➡️ La voiture avance sur la route : (" << get_position_voiture().get_pX() << ", " << get_position_voiture().get_pY() << ")" << endl;
        return;
    }

    // Étape 2 : Vérifier la présence d'un parking
    for (auto& parking : parkings) {
        Position entreeParking = parking.get_entree();
        cout << "🅿️ Parking détecté à : (" << parking.get_Position().get_pX() << ", " << parking.get_Position().get_pY() << ")" << endl;
        cout << "📍 Entrée du parking : (" << entreeParking.get_pX() << ", " << entreeParking.get_pY() << ")" << endl;

        // Vérifier si la voiture doit avancer vers l'entrée
        if (currentPos.get_pX() != entreeParking.get_pX() || currentPos.get_pY() != entreeParking.get_pY()) {
            float deltaX = entreeParking.get_pX() - currentPos.get_pX();
            float deltaY = entreeParking.get_pY() - currentPos.get_pY();
            float distance = std::sqrt(deltaX * deltaX + deltaY * deltaY);

            if (distance > 1) {  
                float deplacement_x = deltaX / distance;
                float deplacement_y = deltaY / distance;
                set_position_voiture(Position(currentPos.get_pX() + deplacement_x, currentPos.get_pY() + deplacement_y));
                cout << "🚘 La voiture avance vers l'entrée du parking : (" << get_position_voiture().get_pX() << ", " << get_position_voiture().get_pY() << ")" << endl;
                return;
            }
        }

        // Étape 3 : Chercher une place et se garer
        cout << "🔍 La voiture cherche une place dans le parking..." << endl;
        for (auto& place : places) {
            cout << "➡️ Vérification d'une place à (" << place.pos_place.get_pX() << ", " << place.pos_place.get_pY() << ") - Disponible : " << place.dispo << endl;

            if (place.dispo && parking.contient(place)) {  
                float deltaXP = place.pos_place.get_pX() - currentPos.get_pX();
                float deltaYP = place.pos_place.get_pY() - currentPos.get_pY();
                float distancePlace = std::sqrt(deltaXP * deltaXP + deltaYP * deltaYP);

                if (distancePlace > 1) { 
                    float deplacement_x = deltaXP / distancePlace;
                    float deplacement_y = deltaYP / distancePlace;
                    set_position_voiture(Position(currentPos.get_pX() + deplacement_x, currentPos.get_pY() + deplacement_y));
                    cout << "🅿️ La voiture avance vers une place libre : (" << get_position_voiture().get_pX() << ", " << get_position_voiture().get_pY() << ")" << endl;
                } else { 
                    set_position_voiture(place.pos_place);
                    place.dispo = false;
                    cout << "✅ Voiture garée à la place (" << place.pos_place.get_pX() << ", " << place.pos_place.get_pY() << ")" << endl;
                }
                return;
            }
        }
        cout << "❌ Aucune place libre trouvée !" << endl;
=======
    if (get_state() == MOVING_TO_ROAD) {
        if (currentPos.get_pX() < 425) {
            set_position_voiture(Position(currentPos.get_pX() + 2, currentPos.get_pY()));
            return;
        }

        if (targetParking && targetParking->get_NbPlaceLibre() > 0) {
            set_state(MOVING_TO_ENTRANCE);
        } else {
            Parking* nearestParking = nullptr;
            float minDistance = std::numeric_limits<float>::max();
            for (auto& parking : parkings) {
                bool hasFreeSpot = false;
                for (auto& place : places) {
                    if (place.dispo && 
                        place.pos_place.get_pX() >= parking.get_Position().get_pX() &&
                        place.pos_place.get_pX() <= parking.get_Position().get_pX() + parking.get_dimX() &&
                        place.pos_place.get_pY() >= parking.get_Position().get_pY() &&
                        place.pos_place.get_pY() <= parking.get_Position().get_pY() + parking.get_dimY()) {
                        hasFreeSpot = true;
                        break;
                    }
                }
                if (hasFreeSpot) {
                    float deltaX = parking.get_entrance().get_pX() - currentPos.get_pX();
                    float deltaY = parking.get_entrance().get_pY() - currentPos.get_pY();
                    float distance = std::sqrt(deltaX * deltaX + deltaY * deltaY);
                    if (distance < minDistance) {
                        minDistance = distance;
                        nearestParking = &parking;
                    }
                }
            }
            if (nearestParking) {
                set_targetParking(nearestParking);
                set_state(MOVING_TO_ENTRANCE);
            }
        }
        return;
    }

    if (get_state() == MOVING_TO_ENTRANCE) {
        Position entrancePos = targetParking->get_entrance();
        float deltaX = entrancePos.get_pX() - currentPos.get_pX();
        float deltaY = entrancePos.get_pY() - currentPos.get_pY();
        float distance = std::sqrt(deltaX * deltaX + deltaY * deltaY);

        if (distance > 1) {
            float deplacement_x = deltaX / distance * 2;
            float deplacement_y = deltaY / distance * 2;
            Position newPos(currentPos.get_pX() + deplacement_x, currentPos.get_pY() + deplacement_y);
            set_position_voiture(newPos);
        } else {
            set_position_voiture(entrancePos);
            set_state(MOVING_TO_SPOT);
        }
        return;
    }

    if (get_state() == MOVING_TO_SPOT) {
        for (auto& place : places) {
            if (place.dispo &&
                place.pos_place.get_pX() >= targetParking->get_Position().get_pX() &&
                place.pos_place.get_pX() <= targetParking->get_Position().get_pX() + targetParking->get_dimX() &&
                place.pos_place.get_pY() >= targetParking->get_Position().get_pY() &&
                place.pos_place.get_pY() <= targetParking->get_Position().get_pY() + targetParking->get_dimY()) {
                set_targetPlace(&place);
                break;
            }
        }

        if (targetPlace) {
            float deltaX = targetPlace->pos_place.get_pX() - currentPos.get_pX();
            float deltaY = targetPlace->pos_place.get_pY() - currentPos.get_pY();
            float distance = std::sqrt(deltaX * deltaX + deltaY * deltaY);

            if (distance > 1) {
                float deplacement_x = deltaX / distance * 2;
                float deplacement_y = deltaY / distance * 2;
                Position newPos(currentPos.get_pX() + deplacement_x, currentPos.get_pY() + deplacement_y);
                set_position_voiture(newPos);
            } else {
                set_position_voiture(targetPlace->pos_place);
                targetPlace->dispo = false;
                targetParking->set_NbPlaceLibre(targetParking->get_NbPlaceLibre() - 1);
                set_state(PARKED);
                reset_parkedTimer();
            }
        }
        return;
    }

    if (get_state() == PARKED) {
        increment_parkedTimer();
        if (get_parkedTimer() >= 300) {
            quitterParking(*targetParking, *targetPlace);
            set_state(LEAVING);
        }
        return;
    }

    if (get_state() == LEAVING) {
        Position entrancePos = targetParking->get_entrance();
        float deltaX = entrancePos.get_pX() - currentPos.get_pX();
        float deltaY = entrancePos.get_pY() - currentPos.get_pY();
        float distance = std::sqrt(deltaX * deltaX + deltaY * deltaY);

        if (distance > 1) {
            float deplacement_x = deltaX / distance * 2;
            float deplacement_y = deltaY / distance * 2;
            Position newPos(currentPos.get_pX() + deplacement_x, currentPos.get_pY() + deplacement_y);
            set_position_voiture(newPos);
        } else {
            set_position_voiture(entrancePos);
        }
        return;
>>>>>>> bda7f0ff3e06d7569a92268c841865844ca5a007
    }
}

Voiture::Voiture() {
    conducteur_voiture.nom = "";
    conducteur_voiture.prenom = "";
    conducteur_voiture.prix_max_reservation = 0;
    conducteur_voiture.solde = 0.0;
    vitesse = 0;
    marque = "";
    modele = "";
    state = MOVING_TO_ROAD;
    targetParking = nullptr;
    targetPlace = nullptr;
    parkedTimer = 0;
    static sf::Color colors[] = {sf::Color::Red, sf::Color::Blue, sf::Color::Yellow, sf::Color::Green};
    int colorIndex = rand() % 4;
    color = colors[colorIndex];
}

<<<<<<< HEAD

Voiture::Voiture()
{
=======
Voiture::~Voiture() {
>>>>>>> bda7f0ff3e06d7569a92268c841865844ca5a007
    conducteur_voiture.nom = "";
    conducteur_voiture.prenom = "";
    conducteur_voiture.prix_max_reservation = 0;
    conducteur_voiture.solde = 0.0;
    vitesse = 0;
    marque = "";
    modele = "";
}

void Voiture::payer(Parking &p) {
    if (conducteur_voiture.solde >= p.get_Prix()) {
        conducteur_voiture.solde -= p.get_Prix();
    }
}

string Voiture::get_marque() const {
    return marque;
}

void Voiture::set_marque(string m) {
    marque = m;
}

string Voiture::get_modele() const {
    return modele;
}

void Voiture::set_modele(string mdl) {
    modele = mdl;
}

Position Voiture::get_position_voiture() const {
    return position_voiture;
}

void Voiture::set_position_voiture(Position pv) {
    position_voiture.set_pX(pv.get_pX());
    position_voiture.set_pY(pv.get_pY());
}

unsigned int Voiture::get_vitesse() const {
    return vitesse;
}

void Voiture::set_vitesse(unsigned int v) {
    if (v >= 0) {
        vitesse = v;
    }
}

void Voiture::quitterParking(Parking &pi, Place &pli) {
    if (!pli.dispo) {
        pli.dispo = true;
        pi.set_NbPlaceLibre(pi.get_NbPlaceLibre() + 1);
        set_vitesse(50);
        cout << "Voiture quitte le parking." << endl;
    }
}

void Voiture::set_targetParking(Parking* p) {
    targetParking = p;
}

Parking* Voiture::get_targetParking() const {
    return targetParking;
}

sf::Color Voiture::get_color() const {
    return color;
}

VoitureState Voiture::get_state() const {
    return state;
}

void Voiture::set_state(VoitureState s) {
    state = s;
}

void Voiture::set_targetPlace(Place* p) {
    targetPlace = p;
}

int Voiture::get_parkedTimer() const {
    return parkedTimer;
}

void Voiture::increment_parkedTimer() {
    parkedTimer++;
}

void Voiture::reset_parkedTimer() {
    parkedTimer = 0;
}