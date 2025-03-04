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

	Image image(201, 201) ;
	Pixel blanc(255, 255, 255);
    Pixel noir(0, 0, 0);
    Pixel rouge(255, 0, 0);
    Pixel bleu(0, 0, 255);
    Pixel vert(0, 255, 0);
    image.effacer(blanc) ;
    image.dessinerRectangle(pk.get_Position().get_pX(), pk.get_Position().get_pY(), pk.get_dimX(), pk.get_dimY(), noir) ;
    image.dessinerRectangle(pk.get_dimX() / 2 - 10, pk.get_dimY() - 5, pk.get_dimX() / 2 + 10, pk.get_dimY(), blanc) ;
    image.dessinerRectangle(pk.get_Position().get_pX() + 5, pk.get_Position().get_pY() + 5, pk.get_dimX() - 5, pk.get_dimY() - 5, blanc);
    ImageViewer imview; 
    imview.afficher(image);
	return 0 ;
}
