// Parties en commentaires à modifier plus tard

#include <iostream>
#include <time.h>
#include <stdlib.h>
using namespace std;
#include "Date.h"
#include "Voiture.h"
#include "Parking.h"
#include "Position.h"


void Voiture::deplacer()
{
	Position p = get_position_voiture() ;
	int deplacement_x = vitesse / 50 ;
	int deplacement_y = vitesse / 20 ;
	int nb_tours = 0 ;
	// if (p.get_pX() < pi.get_pX() - 1 (avec pi un parking quelconque)) {
		// set_vitesse(0) ;
		// sleep(2) ;
		// set_vitesse(20) ;
	// }
	// if (p.get_pY() < pli.get_pY() - 1 && pli.dispo == true (avec pli une place quelconque)) {
		// set_position_voiture(pli.pos_place) ;
	// }
	// else {
		if (nb_tours % 2 == 0) {
			// if (voiture tourne à droite) {
				p.set_pX(p.get_pX() + deplacement_x) ;
			//
			// else {
				p.set_pX(p.get_pX() - deplacement_x) ;
			// }
		}
		else {
			// if (voiture tourne en haut) {
		 		p.set_pY(p.get_pY() + deplacement_y) ;
		 	// }
		 	// else {
		 		p.set_pY(p.get_pY() - deplacement_y) ;
		 	// }
		}
		set_position_voiture(p) ;
	// }
}


Voiture::Voiture()
{
    conducteur_voiture.nom ="" ;
    conducteur_voiture.prenom ="";
    //conducteur_voiture.date_naissance();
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
    //conducteur_voiture.date_naissance();
    conducteur_voiture.prix_max_reservation = 0;
    conducteur_voiture.solde = 0.0;
    vitesse = 0;
    marque = "";
    modele = "";


}


void Voiture::payer()
{
    Parking p;
    if (conducteur_voiture.prix_max_reservation < p.get_Prix() )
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
