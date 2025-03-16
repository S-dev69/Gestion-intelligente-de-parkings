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

void Voiture::deplacer(const Route & r, Parking & pi, Place & pli, Position p, float deplacement_x, float deplacement_y, int & nb_tours)
{
    set_vitesse(50);  // Vitesse initiale de la voiture
    
    // Déplacement selon la direction de la route
    if (nb_tours % 2 == 0) {
        if (r.sens == 'e') {
            p.set_pX(p.get_pX() + deplacement_x);
            cout << "Déplacement vers l'est" << endl;
        }
        else if (r.sens == 'o') {
            p.set_pX(p.get_pX() - deplacement_x);
            cout << "Déplacement vers l'ouest" << endl;
        }
    }
    else {
        if (r.sens == 'n') {
            p.set_pY(p.get_pY() + deplacement_y);
            cout << "Déplacement vers le nord" << endl;
        }
        else if (r.sens == 's') {
            p.set_pY(p.get_pY() - deplacement_y);
            cout << "Déplacement vers le sud" << endl;
        }
    }

    // Vérification si la voiture est proche du parking
    if (p.get_pX() > pi.get_Position().get_pX() - 10) {
        set_vitesse(0); // Arrêt avant le parking
        cout << "Voiture proche du parking, arrêtée." << endl;
        
        // Vérification des conditions avant de se garer
        if (conducteur_voiture.solde < pi.get_Prix() || pi.get_EstPlein()) {
            set_vitesse(50); // Reprendre la vitesse si les conditions sont mauvaises
            cout << "Conditions non remplies pour garer, mouvement repris." << endl;
        }
        else {
            cout << "Conditions remplies pour garer." << endl;
            nb_tours++;
            set_vitesse(20); // Ralentir pour se garer

            // Vérifier si la place est libre et se garer
            if (p.get_pY() > pli.pos_place.get_pY() - 10 && pli.dispo) {
                p.set_pX(pli.pos_place.get_pX());
                p.set_pY(pli.pos_place.get_pY());
                cout << "Voiture garée à la place." << endl;
                set_vitesse(0); // Arrêt complet
                pli.dispo = false; // La place devient occupée

                // Simuler un temps d'arrêt au parking sans bloquer l'exécution
                int timeInParking = 0;
                while (timeInParking < 120) { // Simuler 2 secondes d'arrêt dans le parking
                    // Vous pouvez ajouter un délai ou logique d'animation ici si nécessaire
                    timeInParking++;
                    usleep(10000);  // Attendre 10ms (une petite pause pour ne pas bloquer)
                }
                quitterParking(pi, pli);  // Quitter le parking après un temps d'arrêt
            }
            else {
                cout << "Place non disponible ou position incorrecte." << endl;
            }
        }
    }

    set_position_voiture(p); // Mettre à jour la position de la voiture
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
