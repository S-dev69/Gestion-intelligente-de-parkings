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
using namespace std;

int main() {
    Position po;
    po.set_pX(0);
    po.set_pY(0);
    int nb_tours = 0 ;

    Parking pk;
    pk.set_dimX(200);
    pk.set_dimY(200);
    pk.set_Position(po);
    Route rp;
    rp.largeur = 190;
    rp.longueur = 30;
    rp.sens = 'n';
    rp.route.set_pX(50);
    rp.route.set_pY(50);
    pk.set_route_park(rp);

    Place t[40];
    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 10; j++) {
            t[10 * i + j].dispo = true;
            t[10 * i + j].longueur = 25;
            t[10 * i + j].largeur = 17;
            t[10 * i + j].pos_place.set_pX(pk.get_Position().get_pX() + 5 + i * (t[10 * i + j].longueur + pk.get_route_park().longueur));
            t[10 * i + j].pos_place.set_pY(pk.get_Position().get_pY() + 5 + (j + 1) * t[10 * i + j].largeur);
        }
    }
    pk.affecter_tableau(40);
    for (int i = 0; i < 40; i++) {
        pk.set_Place(i, t[i]);
    }

    
    Voiture voitures[40] ;
//	for (int i = 0; i < 40; i++) {
		// Place les voitures horizontalement dans les places
//		Position p;
//		p.set_pX(pk.get_Place(i).pos_place.get_pX() + 5);  // Déplace la voiture horizontalement dans la place
//		p.set_pY(pk.get_Place(i).pos_place.get_pY() + pk.get_Place(i).largeur / 2);  // Centre la voiture verticalement dans la place
//		voitures[i].set_position_voiture(p);  // Appel sur chaque objet "Voiture"
//	}
	
	Voiture v ;
	Position p0 ;
	p0.set_pX(95) ;
	p0.set_pY(180) ;
	v.set_position_voiture(p0) ;
	v.set_vitesse(50) ;

    Image image(201, 201);
    Pixel blanc(255, 255, 255);
    Pixel noir(0, 0, 0);
    Pixel rouge(255, 0, 0);
    Pixel bleu(0, 0, 255);
    Pixel vert(0, 255, 0);
    Pixel jaune(255, 255, 0);
    Pixel cyan(0, 255, 255);
    Pixel magenta(255, 0, 255);
    Pixel gris(127, 127, 127);

    image.effacer(blanc);
    image.dessinerRectangle(pk.get_Position().get_pX(), pk.get_Position().get_pY(), pk.get_dimX(), pk.get_dimY(), noir);
    image.dessinerRectangle(pk.get_dimX() / 2 - 10, pk.get_dimY() - 5, pk.get_dimX() / 2 + 10, pk.get_dimY(), blanc);
    image.dessinerRectangle(pk.get_Position().get_pX() + 5, pk.get_Position().get_pY() + 5, pk.get_dimX() - 5, pk.get_dimY() - 5, blanc);

    for (int i = 0; i < 4; i++) {
        for (int j = 0; j < 10; j++) {
            image.dessinerRectangle(pk.get_Place(10 * i + j).pos_place.get_pX(), pk.get_Place(10 * i + j).pos_place.get_pY(),pk.get_Place(10 * i + j).pos_place.get_pX() + pk.get_Place(10 * i + j).longueur,pk.get_Place(10 * i + j).pos_place.get_pY() + pk.get_Place(10 * i + j).largeur, gris);
            image.dessinerRectangle(pk.get_Place(10 * i + j).pos_place.get_pX() + 2, pk.get_Place(10 * i + j).pos_place.get_pY() + 2,pk.get_Place(10 * i + j).pos_place.get_pX() + pk.get_Place(10 * i + j).longueur - 2,pk.get_Place(10 * i + j).pos_place.get_pY() + pk.get_Place(10 * i + j).largeur - 2, blanc);
        }
    }

//    for (int i = 0; i < 40; i++) {
//        image.dessinerRectangle(voitures[i].get_position_voiture().get_pX(), voitures[i].get_position_voiture().get_pY() - 5, voitures[i].get_position_voiture().get_pX() + 20, voitures[i].get_position_voiture().get_pY() + 5, bleu); 
//        image.dessinerRectangle(voitures[i].get_position_voiture().get_pX() + 5, voitures[i].get_position_voiture().get_pY() - 2,voitures[i].get_position_voiture().get_pX() + 15, voitures[i].get_position_voiture().get_pY() + 2, rouge); 
//    }
//    image.dessinerRectangle(v.get_position_voiture().get_pX(), v.get_position_voiture().get_pY() - 10, v.get_position_voiture().get_pX() + 10, v.get_position_voiture().get_pY() + 10, bleu); 
//	image.dessinerRectangle(v.get_position_voiture().get_pX() + 3, v.get_position_voiture().get_pY() - 5, v.get_position_voiture().get_pX() + 7, v.get_position_voiture().get_pY() + 5, rouge);
	do {
		srand((unsigned int)time(NULL)) ;
//	    sleep(1) ;
	    image.dessinerRectangle(v.get_position_voiture().get_pX(), v.get_position_voiture().get_pY() - 10, v.get_position_voiture().get_pX() + 10, v.get_position_voiture().get_pY() + 10, blanc); 
	    v.deplacer(pk.get_route_park(), pk, pk.get_Place(rand() % 40), v.get_position_voiture(), v.get_vitesse() / 50, v.get_vitesse() / 20, nb_tours) ;
	    cout << "Position voiture : (" << v.get_position_voiture().get_pX() << ", " << v.get_position_voiture().get_pY() << ")" << endl ;
	    image.dessinerRectangle(v.get_position_voiture().get_pX(), v.get_position_voiture().get_pY() - 10, v.get_position_voiture().get_pX() + 10, v.get_position_voiture().get_pY() + 10, bleu); 
		image.dessinerRectangle(v.get_position_voiture().get_pX() + 3, v.get_position_voiture().get_pY() - 5, v.get_position_voiture().get_pX() + 7, v.get_position_voiture().get_pY() + 5, rouge);
	} while (v.get_vitesse() != 0) ;
	image.dessinerRectangle(v.get_position_voiture().get_pX(), v.get_position_voiture().get_pY() - 10, v.get_position_voiture().get_pX() + 10, v.get_position_voiture().get_pY() + 10, blanc);
    image.dessinerRectangle(v.get_position_voiture().get_pX(), v.get_position_voiture().get_pY(), v.get_position_voiture().get_pX() + 20, v.get_position_voiture().get_pY() + 10, bleu); 
	image.dessinerRectangle(v.get_position_voiture().get_pX() + 5, v.get_position_voiture().get_pY() + 3, v.get_position_voiture().get_pX() + 15, v.get_position_voiture().get_pY() + 7, rouge); 
    ImageViewer imview;
    imview.afficher(image);
    return 0;
}
