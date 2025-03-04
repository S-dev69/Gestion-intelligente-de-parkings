#include <iostream>
#include <string.h>
#include <time.h>
#include <stdlib.h>
#include <unistd.h>
#include "Date.h"
#include "Parking.h"
#include "Place.h"
#include "Position.h"
#include "Route.h"
#include "Voiture.h"
#include "Pixel.h"
#include "Image.h"
#include "ImageViewer.h"
#include <SDL2/SDL.h>
#include <vector>

using namespace std ;


// Fonction pour afficher une place de parking
void afficherPlace(SDL_Renderer* renderer, Place& place) {
    SDL_Rect rect;
    rect.x = place.pos_place.get_pX();
    rect.y = place.pos_place.get_pY();
    rect.w = place.longueur;  // Largeur de la place
    rect.h = place.largeur;   // Hauteur de la place
    
    if (place.dispo) {
        SDL_SetRenderDrawColor(renderer, 0, 255, 0, 255);  // Vert pour une place libre
    } else {
        SDL_SetRenderDrawColor(renderer, 255, 0, 0, 255);  // Rouge pour une place occupée
    }

    SDL_RenderFillRect(renderer, &rect);
}

// Fonction pour afficher une voiture dans le parking
void afficherVoiture(SDL_Renderer* renderer, Voiture& voiture) {
    Position pos = voiture.get_position_voiture();
    
    SDL_Rect rect;
    rect.x = pos.get_pX();
    rect.y = pos.get_pY();
    rect.w = 30;  // Largeur de la voiture
    rect.h = 60;  // Hauteur de la voiture

    SDL_SetRenderDrawColor(renderer, 0, 0, 255, 255);  // Bleu pour la voiture
    SDL_RenderFillRect(renderer, &rect);
}

int main() {
    // Initialiser SDL
    if (SDL_Init(SDL_INIT_VIDEO) != 0) {
        cerr << "Erreur d'initialisation SDL: " << SDL_GetError() << endl;
        return -1;
    }

    // Créer la fenêtre et le renderer
    SDL_Window* window = SDL_CreateWindow("Parking avec SDL", SDL_WINDOWPOS_CENTERED, SDL_WINDOWPOS_CENTERED, 800, 600, 0);
    if (!window) {
        cerr << "Erreur de création de fenêtre: " << SDL_GetError() << endl;
        SDL_Quit();
        return -1;
    }

    SDL_Renderer* renderer = SDL_CreateRenderer(window, -1, SDL_RENDERER_ACCELERATED);
    if (!renderer) {
        cerr << "Erreur de création de renderer: " << SDL_GetError() << endl;
        SDL_DestroyWindow(window);
        SDL_Quit();
        return -1;
    }

    // Créer un parking avec quelques places
    Parking parking;
    parking.set_dimX(10);  // 10 places en largeur
    parking.set_dimY(5);   // 5 places en hauteur
    parking.set_Prix(10.0f);
    parking.set_idPark(1);
    parking.set_EstPlein(false);
    parking.set_NbPlaceLibre(10);

    // Créer des places dans le parking
    vector<Place> places;
    for (int i = 0; i < 10; ++i) {
        Position pos(i * 70, i < 5 ? 100 : 200);  // Disposer les places dans 2 lignes
        Place place(pos, 60, 60, true);  // Taille des places: 60x60
        places.push_back(place);
    }

    // Créer une voiture
    Voiture voiture;
    voiture.set_position_voiture(Position(100, 100));  // Position initiale de la voiture

    // Gestion des événements
    SDL_Event event;
    bool quit = false;
    while (!quit) {
        while (SDL_PollEvent(&event)) {
            if (event.type == SDL_QUIT) {
                quit = true;
            }
        }

        // Effacer la fenêtre
        SDL_RenderClear(renderer);

        // Afficher les places de parking
        for (Place& place : places) {
            afficherPlace(renderer, place);
        }

        // Afficher la voiture
        afficherVoiture(renderer, voiture);

        // Mettre à jour l'écran
        SDL_RenderPresent(renderer);

        // Délai pour rendre l'affichage
        SDL_Delay(100);
    }

    // Nettoyage et fermeture
    SDL_DestroyRenderer(renderer);
    SDL_DestroyWindow(window);
    SDL_Quit();

    return 0;
}
