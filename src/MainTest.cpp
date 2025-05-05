#include "Date.h"
#include "Position.h"
#include "Place.h"
#include "Route.h"
#include "Parking.h"
#include "Voiture.h"
#include <iostream>
using namespace std;

int main(void) {
    Date d;
    d.test_regression();
    Position po ;
    po.test_regression();
    Parking pk ;
    pk.test_regression();
    Voiture v;
    v.test_regression();
    cout << "Tout fonctionne !" << endl ;
}