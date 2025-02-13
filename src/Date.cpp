#include <iostream>
using namespace std;
#include "Date.h"

class Date {

public:
    int jour, mois, annee;

    Date::Date()
    {
        jour = 1;
        mois = 1;
        annee = 1930;
    }

    Date::~Date() {
        cout << "Date détruite";
    }

    void Date::saisir() {

    cout << "Saisir le jour:";
    cin >> jour;
    cout << "Saisir le mois:";
    cin >> mois;
    cout << "Saisir l’annee:";
    cin >> annee;
}

void Date::afficher() const {
    cout << jour << "/" << mois << "/" << annee;
}

private:
    
};