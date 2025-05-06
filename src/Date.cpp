#include <iostream>
#include <cassert>
using namespace std;
#include "Date.h"

Date::Date()
{
	jour = 1;
    mois = 1;
    annee = 1930;
}

Date::~Date() {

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

void Date::test_regression() {
        // Test du constructeur par défaut
        Date d1;
        assert(d1.jour == 1);
        assert(d1.mois == 1);
        assert(d1.annee == 1930);
        // Test de modification manuelle (si les attributs sont publics)
        d1.jour = 15;
        d1.mois = 8;
        d1.annee = 1945;
        assert(d1.jour == 15);
        assert(d1.mois == 8);
        assert(d1.annee == 1945);
        // Test de cohérence après modification
        d1.jour = 31;
        d1.mois = 12;
        d1.annee = 1999;
        assert(d1.jour == 31);
        assert(d1.mois == 12);
        assert(d1.annee == 1999);
}