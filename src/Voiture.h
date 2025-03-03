#ifndef _VOITURE
#define _VOITURE
#include <string.h>
using namespace std ;
#include "Date.h"
#include "Position.h"
#include "Parking.h"
#include "Route.h"
#include "Place.h"
struct Conducteur {

    public:

        string nom;
        string prenom;
        Date date_naissance;
        float prix_max_reservation;
        float solde;

    private :
        
        

};

class Voiture {

    public:

    void deplacer(Route & r, Parking & pi, Place & pli);
    /*Precondition : aucune*/
    /*Postcondition : la voiture peut se deplacer*/

    Voiture();
    /*Postcondition : constructeur de la voiture*/

    ~Voiture();
    /*Postcondition : destructeur de la voiture*/

    void payer(Parking &p);
    /*Postcondition : payer le prix du parking*/

    string get_marque();
    /*Postcondition: recuperer la marque*/

    void set_marque(string marque);
    /*Postcondition: saisir la marque*/

    string get_modele();
    /*Postcondition: recuperer le modele*/

    void set_modele(string modele);
    /*Postcondition: saisir le modele*/

    Position get_position_voiture();
    /*Postcondition: recuperer la position_voiture*/

    void set_position_voiture(Position position_voiture);
    /*Postcondition: saisir la position_voiture*/

    unsigned int get_vitesse();
    /*Postcondition: recuperer  la vitesse*/

    void set_vitesse(unsigned int vitesse);
    /*Postcondition: saisir la vitesse*/


    private:

        Conducteur conducteur_voiture ;
        string marque;
        string modele;
        Position position_voiture;
        unsigned int vitesse ;



};

#endif
