#include <iostream>
using namespace std;
#include "Date.h"
#include "Voiture.h"
#include "Parking.h"
#include "Position.h"
#include <time.h>
#include <stdlib.h>


void Voiture::deplacer()
{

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

    unsigned int Voiture::get_vitesse()
    {
        return vitesse;
    }

    void Voiture::set_vitesse(unsigned int vt)
    {
        vitesse = vt;
    }
