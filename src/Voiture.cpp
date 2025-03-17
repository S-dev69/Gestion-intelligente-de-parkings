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

    // Étape 1 : Tant que la voiture est sur la route, elle avance
    if (currentPos.get_pX() < 800) {  // Déplacement vers la droite sur la route
        set_position_voiture(Position(currentPos.get_pX() + 2, currentPos.get_pY()));
        return; // Continue de rouler sur la route
    }

    // Étape 2 : Une fois arrivée à la fin de la route, chercher une place libre
    for (auto& place : places) {
        if (place.dispo) {  // Vérifier si la place est libre
            float deltaX = place.pos_place.get_pX() - currentPos.get_pX();
            float deltaY = place.pos_place.get_pY() - currentPos.get_pY();
            float distance = std::sqrt(deltaX * deltaX + deltaY * deltaY);

            if (distance > 1) { // Si pas encore arrivé à la place, avancer vers elle
                float deplacement_x = deltaX / distance;
                float deplacement_y = deltaY / distance;

                Position newPos(currentPos.get_pX() + deplacement_x, currentPos.get_pY() + deplacement_y);
                set_position_voiture(newPos);
            } else { // Arrêt de la voiture sur la place
                set_position_voiture(place.pos_place);
                place.dispo = false; // Marquer la place comme occupée
            }
            return; // Arrêter la recherche après avoir trouvé une place
        }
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
