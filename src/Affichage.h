#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include <SFML/Graphics.hpp>
#include <vector>
#include "Parking.h"
#include "Place.h"
#include "Route.h"
#include "Voiture.h"

class Affichage {
private:
    sf::RenderWindow window;
    std::vector<Parking> parkings;
    std::vector<Place> places;
    std::vector<Voiture> voitures;
    Route route1; // Route horizontale
    Route route2; // Route verticale
    int spawnTimer;
    const int spawnInterval;

    void initializeLogFile();
    void initializeRoutes();
    void initializeParkings();
    void initializePlaces();
    void handleEvents();
    void spawnVoiture();
    void updateVoitures();
    void render();

public:
    Affichage();
    ~Affichage();
    void run();
};

#endif