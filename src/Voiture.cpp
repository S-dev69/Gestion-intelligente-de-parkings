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
    }
}



Voiture::Voiture()
{
    conducteur_voiture.nom = "";
    conducteur_voiture.prenom = "";
    conducteur_voiture.prix_max_reservation = 0;
    conducteur_voiture.solde = 0.0;
    vitesse = 0;
    marque = "";
    modele = "";
}

Voiture::~Voiture()
{
    conducteur_voiture.nom = "";
    conducteur_voiture.prenom = "";
    conducteur_voiture.prix_max_reservation = 0;
    conducteur_voiture.solde = 0.0;
    vitesse = 0;
    marque = "";
    modele = "";
}

void Voiture::payer(Parking &p)
{
    // Si le conducteur peut payer, on déduit le prix du parking
    if (conducteur_voiture.solde >= p.get_Prix()) {
        conducteur_voiture.solde -= p.get_Prix();
    }
}

string Voiture::get_marque() const
{
    return marque;
}

void Voiture::set_marque(string m)
{
    marque = m;
}

string Voiture::get_modele() const
{
    return modele;
}

void Voiture::set_modele(string mdl)
{
    modele = mdl;
}

Position Voiture::get_position_voiture() const
{
    return position_voiture;
}

void Voiture::set_position_voiture(Position pv)
{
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
    if (!pli.dispo) {  // Si la place est occupée
        pli.dispo = true;  // Libérer la place
        set_vitesse(50);  // Reprendre la vitesse
        cout << "Voiture quitte le parking." << endl;
    }
}
