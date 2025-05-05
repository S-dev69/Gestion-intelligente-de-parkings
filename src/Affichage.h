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
    int spawn_timer;
    const int spawn_interval;

    void initialize_log_file();
    void initialize_routes();
    void initialize_parkings();
    void initialize_places();
    void handle_events();
    void spawn_voiture();
    void update_voitures();
    void render();

public:
    Affichage();
    ~Affichage();
    void run();
};

#endif