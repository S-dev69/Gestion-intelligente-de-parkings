#ifndef _Date
#define _Date
#include <string.h>

class Date {

    public :
        int jour, mois, annee;
        void saisir();
        /*Postcondition : permet de saisir une date*/

        void afficher()const ;
        /*Postcondition : permet d'afficher une date*/

        Date();
        /*Postconditon : constructeur*/
        ~Date();
        /*Postconditon : destructeur*/

}

#endif