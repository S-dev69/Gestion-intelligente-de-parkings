#include "Position.h"
#include "Place.h"
#include "Parking.h"
#include <iostream>
#include "Route.h"
using namespace std;

Parking::Parking() 
    : dimX(0), dimY(0), PrixPark(0.0), idPark(0), tab(nullptr), Est_Plein(false), NbPlaceLibre(0) {}

Parking::~Parking() {
    if (tab != nullptr){
        delete[] tab;
        
    }
    
    tab = nullptr;
    
}

int Parking::get_dimX() {
    return dimX;
}

void Parking::set_dimX(int x) {
    dimX = x;
}

int Parking::get_dimY()  {
    return dimY;
}

void Parking::set_dimY(int y) {
    dimY = y;
}

Position Parking::get_Position() {
	return Position_Originale ;
}

void Parking::set_Position(Position p) {
	Position_Originale.set_pX(p.get_pX()) ;
	Position_Originale.set_pY(p.get_pY()) ;
}

float Parking::get_Prix()  {
    return PrixPark;
}

void Parking::set_Prix(float PrixProposer) {
    PrixPark = PrixProposer;
}

int Parking::get_idPark()  {
    return idPark;
}
void Parking:: set_idPark(int identif){
    idPark=identif;
}

bool Parking::get_EstPlein()  {
    return Est_Plein;
}

void Parking::set_EstPlein(bool libre) {
    Est_Plein = libre;
}

int Parking::get_NbPlaceLibre()  {
    return NbPlaceLibre;
}

void Parking::set_NbPlaceLibre(int nbPlace) {
    NbPlaceLibre = nbPlace;
}

Route Parking::get_route_park() {
	return route_park ;
}

void Parking::set_route_park(Route r) {
	route_park.route.set_pX(r.route.get_pX()) ;
	route_park.route.set_pY(r.route.get_pY()) ;
	route_park.longueur = r.longueur ;
	route_park.largeur = r.largeur ;
	route_park.sens = r.sens ;
}