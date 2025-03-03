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

void Voiture::deplacer(Route & r, Parking & pi, Place & pli)
{
	Position p = get_position_voiture() ;
	Position p0 ;
	p0.set_pX(r.route.get_pX()) ;
	p0.set_pY(r.route.get_pY()) ;
	int deplacement_x = vitesse / 50 ;
	int deplacement_y = vitesse / 20 ;
	int nb_tours = 0 ;
	do {
		set_vitesse(50);
		if (nb_tours % 2 == 0) {
			if (r.sens == 'e') {
				p.set_pX(p.get_pX() + deplacement_x) ;
			}
			if (r.sens == 'o') {
				p.set_pX(p.get_pX() - deplacement_x) ;
			}
		}
		else {
			if (r.sens == 'n') {
				p.set_pY(p.get_pY() + deplacement_y) ;
			}
			if (r.sens == 's') {
				p.set_pY(p.get_pY() - deplacement_y) ;
			}
		}
		if (p.get_pX() > pi.get_Position().get_pX() - 1 ) {
			set_vitesse(0) ;
			sleep(2) ;
			if (conducteur_voiture.prix_max_reservation < pi.get_Prix() || conducteur_voiture.solde < pi.get_Prix() || pi.get_EstPlein()) {
				set_vitesse(50) ;
			}

			else {
				p.set_pY(pi.get_Position().get_pY() + 1) ;
				nb_tours ++ ;
				set_vitesse(20) ;
				if (p.get_pY() > pli.pos_place.get_pY() - 1 && pli.dispo == true) {
					set_position_voiture(pli.pos_place) ;
					set_vitesse(0) ;
				}
				set_position_voiture(p) ;
			}
		}
	} while(get_vitesse() != 0) ;
}



Voiture::Voiture()
{
    conducteur_voiture.nom ="" ;
    conducteur_voiture.prenom ="";
    conducteur_voiture.prix_max_reservation = 0;
    conducteur_voiture.solde = 0.0;

    vitesse = 0;
    marque = "";
    modele = "";
    
}

Voiture::~Voiture()
{
    conducteur_voiture.nom ="" ;
    conducteur_voiture.prenom ="";
    conducteur_voiture.prix_max_reservation = 0;
    conducteur_voiture.solde = 0.0;
    vitesse = 0;
    marque = "";
    modele = "";


}


void Voiture::payer( Parking &p)
{
    
    if (conducteur_voiture.prix_max_reservation >= p.get_Prix() && conducteur_voiture.prix_max_reservation >= p.get_Prix())
    {
        conducteur_voiture.solde -= p.get_Prix() ;

    }

}

string Voiture::get_marque()
{
    return marque;
}

void Voiture::set_marque(string m)
{
 marque = m;
}

string Voiture::get_modele()
{
    return modele ;
}

void Voiture::set_modele(string mdl)
{
    modele = mdl;
}

 Position Voiture::get_position_voiture()
 {
    return position_voiture;
 }


void Voiture::set_position_voiture(Position pv)
{
	position_voiture = pv;
}

unsigned int Voiture::get_vitesse() {
	return vitesse ;
}

void Voiture::set_vitesse(unsigned int v) {
	vitesse = v ;
}
