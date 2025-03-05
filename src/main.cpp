#include <iostream>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include <unistd.h>
#include <stdexcept>
#include <SDL2/SDL.h>
#include "Date.h"
#include "Parking.h"
#include "Place.h"
#include "Position.h"
#include "Route.h"
#include "Voiture.h"
#include "Pixel.h"
#include "Image.h"
#include "ImageViewer.h"
using namespace std ;

int main() {
	Position po ;
	po.set_pX(0) ;
	po.set_pY(0) ;

	Parking pk ;
	pk.set_dimX(200) ;
	pk.set_dimY(200) ;
	pk.set_Position(po) ;
	Route rp ;
	rp.largeur = 190 ;
	rp.longueur = 30 ;
	rp.sens = 'e' ;
	rp.route.set_pX(50) ;
	rp.route.set_pY(50) ;
	pk.set_route_park(rp) ;
	Place tab[40] ;
	for (int i = 0 ; i < 4 ; i++) {
		for (int j = 0 ; j < 10 ; j++) {
			tab[10 * i + j].dispo = false ;
			tab[10 * i + j].longueur = 25 ;
			tab[10 * i + j].largeur = 17 ;
			tab[10 * i + j].pos_place.set_pX(pk.get_Position().get_pX() + 5 + i * (tab[10 * i + j].longueur + pk.get_route_park().longueur)) ;
			tab[10 * i + j].pos_place.set_pY(pk.get_Position().get_pY() + 5 + (j + 1) * tab[10 * i + j].largeur) ;
		}
	}


	Image image(201, 201) ;
	Pixel blanc(255, 255, 255);
    Pixel noir(0, 0, 0);
    Pixel rouge(255, 0, 0);
    Pixel bleu(0, 0, 255);
    Pixel vert(0, 255, 0);
    Pixel gris(127, 127, 127) ;
    image.effacer(blanc) ;
    image.dessinerRectangle(pk.get_Position().get_pX(), pk.get_Position().get_pY(), pk.get_dimX(), pk.get_dimY(), noir) ;
    image.dessinerRectangle(pk.get_dimX() / 2 - 10, pk.get_dimY() - 5, pk.get_dimX() / 2 + 10, pk.get_dimY(), blanc) ;
    image.dessinerRectangle(pk.get_Position().get_pX() + 5, pk.get_Position().get_pY() + 5, pk.get_dimX() - 5, pk.get_dimY() - 5, blanc);
    for (int i = 0 ; i < 4 ; i++) {
    	for (int j = 0 ; j < 10 ; j++) {
	    	image.dessinerRectangle(tab[10 * i + j].pos_place.get_pX(), tab[10 * i + j].pos_place.get_pY(), tab[10 * i + j].pos_place.get_pX() + tab[10 * i + j].longueur, tab[10 * i + j].pos_place.get_pY() + tab[10 * i + j].largeur, gris) ;
	    	image.dessinerRectangle(tab[10 * i + j].pos_place.get_pX() + 2, tab[10 * i + j].pos_place.get_pY() + 2, tab[10 * i + j].pos_place.get_pX() + tab[10 * i + j].longueur - 2, tab[10 * i + j].pos_place.get_pY() + tab[10 * i + j].largeur - 2, blanc) ;
    	}
    }
    ImageViewer imview; 
    imview.afficher(image);
	return 0 ;
}
