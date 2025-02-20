#include "Parking.h"
#include <iostream>
using namespace std;

Parking::Parking() 
    : dimX(0), dimY(0), PrixPark(0.0), idPark(0), tab(nullptr), Est_Plein(false), NbPlaceLibre(0) {}

Parking::~Parking() {
    if (tab!=nullptr){
        delete[] tab;
    }
    tab=nullptr;
    
}

int Parking::get_dimX() const {
    return dimX;
}

void Parking::set_dimX(int x) {
    dimX = x;
}

int Parking::get_dimY() const {
    return dimY;
}

void Parking::set_dimY(int y) {
    dimY = y;
}

float Parking::get_Prix() const {
    return PrixPark;
}

void Parking::set_Prix(float PrixProposer) {
    PrixPark = PrixProposer;
}

int Parking::get_idPark() const {
    return idPark;
}
void Parking:: set_idPark(int identif){
    idPark=identif;
}

bool Parking::get_EstPlein() const {
    return Est_Plein;
}

void Parking::set_EstPlein(bool libre) {
    Est_Plein = libre;
}

int Parking::get_NbPlaceLibre() const {
    return NbPlaceLibre;
}

void Parking::set_NbPlaceLibre(int nbPlace) {
    NbPlaceLibre = nbPlace;
}
