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
    Position targetPos = places[0].pos_place;  // Cible la première place de parking pour l'exemple

    // Calcul de la distance entre les deux positions (sans utiliser la méthode distance)
    float deltaX = targetPos.get_pX() - currentPos.get_pX();
    float deltaY = targetPos.get_pY() - currentPos.get_pY();
    float distance = std::sqrt(deltaX * deltaX + deltaY * deltaY);  // Calcul de la distance euclidienne

    // Si la distance est suffisante, on déplace la voiture
    if (distance > 1) {
        // Calculer l'incrément du déplacement (animation fluide)
        float deplacement_x = deltaX / distance;
        float deplacement_y = deltaY / distance;

        // Mettre à jour la position de la voiture
        Position newPos(currentPos.get_pX() + deplacement_x, currentPos.get_pY() + deplacement_y);
        set_position_voiture(newPos);
    } else {
        // Si la voiture a atteint sa destination (parking), elle reste sur place
        set_position_voiture(targetPos);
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
