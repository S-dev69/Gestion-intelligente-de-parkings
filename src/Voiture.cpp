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

void Voiture::deplacer(const Route & r, Parking & pi, const Place & pli, Position p, float deplacement_x, float deplacement_y, int & nb_tours)
{
	set_vitesse(50);
	if (nb_tours % 2 == 0) {
		if (r.sens == 'e') {
			p.set_pX(p.get_pX() + deplacement_x) ;
			cout << "N°1" << endl ;
		}
		if (r.sens == 'o') {
			p.set_pX(p.get_pX() - deplacement_x) ;
			cout << "N°2" << endl ;
		}
	}
	else {
		if (r.sens == 'n') {
			p.set_pY(p.get_pY() + deplacement_y) ;
			cout << "N°3" << endl ;
		}
		if (r.sens == 's') {
			p.set_pY(p.get_pY() - deplacement_y) ;
			cout << "N°4" << endl ;
		}
	}
	if (p.get_pX() > pi.get_Position().get_pX() - 10 ) {
		set_vitesse(0) ;
		cout << "N°5" << endl ;
		sleep(2) ;
		if (conducteur_voiture.prix_max_reservation < pi.get_Prix() || conducteur_voiture.solde < pi.get_Prix() || pi.get_EstPlein()) {
			set_vitesse(50) ;
			cout << "N°6" << endl ;
		}
		else {
			cout << "N°7" << endl ;
			nb_tours ++ ;
			set_vitesse(20) ;
			if (p.get_pY() > pli.pos_place.get_pY() - 10 && pli.dispo == true) {
				p.set_pX(pli.pos_place.get_pX()) ;
				p.set_pY(pli.pos_place.get_pY()) ;
				cout << "N°8" << endl ;
				set_vitesse(0) ;
			}
		}
	}
	set_position_voiture(p) ;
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
    return modele ;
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
	position_voiture.set_pX(pv.get_pX()) ;
	position_voiture.set_pY(pv.get_pY()) ;
}

unsigned int Voiture::get_vitesse() const {
	return vitesse ;
}

void Voiture::set_vitesse(unsigned int v) {
	vitesse = v ;
}
