#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>
#include <unistd.h>
#include <cstdlib>
#include <ctime>
#include "Parking.h"
#include "Place.h"
#include "Position.h"
#include "Route.h"
#include "Voiture.h"
#include <fstream>
#include <iostream>
#include <string.h>
using namespace std;

int main() {
    srand(time(0));
    ofstream logFile("data/negociation_log.txt", std::ios::trunc);
    if (logFile.is_open()) {
        logFile << "Journal des négociations\n";
        logFile << "=======================\n";
        logFile.close();
    } else {
        cerr << "Erreur : Impossible de créer ou vider le fichier " << "data/negociation_log.txt" << endl;
    }

    sf::RenderWindow window(sf::VideoMode(900, 700), "Simulation Parking");
    window.setFramerateLimit(60);
    
    // Routes (40 pixels de large, comme dans les modifications précédentes)
    Route route1(Position(0, 330), 900, 40, 'e'); // Route horizontale
    Route route2(Position(430, 0), 40, 700, 's'); // Route verticale

    std::vector<Parking> parkings;
    // Parking 1 (haut gauche)
    Parking parking1;
    parking1.set_Position(Position(0, 0));
    parking1.set_dimX(430); // Ajusté pour la route verticale (900 - 40) / 2
    parking1.set_dimY(330); // Ajusté pour la route horizontale (700 - 40) / 2
    parking1.affecter_tableau(24); // 24 places (6x4)
    parking1.set_entrance(Position(430, 165));
    parking1.set_Prix(30.0f); // Prix du parking 1
    parkings.push_back(parking1);

    // Parking 2 (haut droite)
    Parking parking2;
    parking2.set_Position(Position(470, 0));
    parking2.set_dimX(430);
    parking2.set_dimY(330);
    parking2.affecter_tableau(24);
    parking2.set_entrance(Position(470, 165));
    parking2.set_Prix(40.0f); // Prix du parking 2
    parkings.push_back(parking2);

    // Parking 3 (bas gauche)
    Parking parking3;
    parking3.set_Position(Position(0, 370));
    parking3.set_dimX(430);
    parking3.set_dimY(330);
    parking3.affecter_tableau(24);
    parking3.set_entrance(Position(430, 535)); // Ajusté pour correspondre à la flèche
    parking3.set_Prix(25.0f); // Prix du parking 3
    parkings.push_back(parking3);

    // Parking 4 (bas droite)
    Parking parking4;
    parking4.set_Position(Position(470, 370));
    parking4.set_dimX(430);
    parking4.set_dimY(330);
    parking4.affecter_tableau(24);
    parking4.set_entrance(Position(470, 535)); // Ajusté pour correspondre à la flèche
    parking4.set_Prix(35.0f); // Prix du parking 4
    parkings.push_back(parking4);

    std::vector<Place> places;
    for (auto& parking : parkings) {
        // Disposition en grille 6x4 (24 places par parking), avec des places plus petites
        for (int i = 0; i < 24; ++i) {
            Place place(Position(parking.get_Position().get_pX() + 5 + (i % 6) * 70,  // 6 colonnes (ajusté pour 430 pixels)
                               parking.get_Position().get_pY() + 5 + (i / 6) * 80),   // 4 lignes (ajusté pour 330 pixels)
                        35, 35, true);  // Places plus petites (35x35 au lieu de 50x50)
            places.push_back(place);
        }
    }

    std::vector<Voiture> voitures;
    int spawnTimer = 0;
    const int spawnInterval = 60;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();
        }

        spawnTimer++;
        if (spawnTimer >= spawnInterval) {
            Voiture voiture;
            int spawnPoint = rand() % 4;
            switch (spawnPoint) {
                case 0: voiture.set_position_voiture(Position(0, 350)); break;
                case 1: voiture.set_position_voiture(Position(900 - 40, 350)); break;
                case 2: voiture.set_position_voiture(Position(450, 0)); break;
                case 3: voiture.set_position_voiture(Position(450, 700 - 20)); break;
            }

            bool parkingAssigned = false;
            int attempts = 0;
            while (!parkingAssigned && attempts < 4) { // Tentatives sur les 4 parkings
                int parkIndex = rand() % parkings.size();
                int availableSpots = 0;
                for (const auto& place : places) {
                    if (place.dispo && 
                        place.pos_place.get_pX() >= parkings[parkIndex].get_Position().get_pX() &&
                        place.pos_place.get_pX() < parkings[parkIndex].get_Position().get_pX() + parkings[parkIndex].get_dimX() &&
                        place.pos_place.get_pY() >= parkings[parkIndex].get_Position().get_pY() &&
                        place.pos_place.get_pY() < parkings[parkIndex].get_Position().get_pY() + parkings[parkIndex].get_dimY()) {
                        availableSpots++;
                    }
                }
                if (availableSpots > 0) {
                    voiture.set_targetParking(&parkings[parkIndex]);
                    voiture.get_marque();
                    voiture.get_modele();
                    voitures.push_back(voiture);
                    parkingAssigned = true;
                }
                attempts++;
            }
            spawnTimer = 0;
        }

        for (auto it = voitures.begin(); it != voitures.end();) {
            it->deplacerVoiture(route1, parkings, places);
            Position pos = it->get_position_voiture();
            bool shouldRemove = false;

            // Remove car if it reaches the parking entrance while leaving
            if (it->get_state() == LEAVING) {
                if (it->get_targetParking()) {
                    Position entrance = it->get_targetParking()->get_entrance();
                    if (std::abs(pos.get_pX() - entrance.get_pX()) < 2 && 
                        std::abs(pos.get_pY() - entrance.get_pY()) < 2) {
                        shouldRemove = true;
                    }
                }
                // Remove car if it reaches the edge of the map (exit points)
                if (std::abs(pos.get_pX() - 0) < 2 && pos.get_pY() == 350) { // Left edge
                    shouldRemove = true;
                } else if (std::abs(pos.get_pX() - 900) < 2 && pos.get_pY() == 350) { // Right edge
                    shouldRemove = true;
                }
            }

            if (shouldRemove) {
                it = voitures.erase(it);
            } else {
                ++it;
            }
        }

        window.clear(sf::Color::Black);
        // Dessiner les routes
        sf::RectangleShape roadHorizontal(sf::Vector2f(route1.longueur, route1.largeur));
        roadHorizontal.setFillColor(sf::Color(169, 169, 169));
        roadHorizontal.setPosition(route1.route.get_pX(), route1.route.get_pY());
        window.draw(roadHorizontal);

        sf::RectangleShape lineHorizontal(sf::Vector2f(route1.longueur, 2));
        lineHorizontal.setFillColor(sf::Color::White);
        lineHorizontal.setPosition(route1.route.get_pX(), route1.route.get_pY() + route1.largeur / 2 - 1);
        window.draw(lineHorizontal);

        sf::RectangleShape roadVertical(sf::Vector2f(route2.longueur, route2.largeur));
        roadVertical.setFillColor(sf::Color(169, 169, 169));
        roadVertical.setPosition(route2.route.get_pX(), route2.route.get_pY());
        window.draw(roadVertical);

        sf::RectangleShape lineVertical(sf::Vector2f(2, route2.largeur));
        lineVertical.setFillColor(sf::Color::White);
        lineVertical.setPosition(route2.route.get_pX() + route2.longueur / 2 - 1, route2.route.get_pY());
        window.draw(lineVertical);

        for (auto& parking : parkings) {
            sf::RectangleShape parkingShape(sf::Vector2f(parking.get_dimX(), parking.get_dimY()));
            parkingShape.setFillColor(sf::Color(50, 50, 50));
            parkingShape.setPosition(parking.get_Position().get_pX(), parking.get_Position().get_pY());
            window.draw(parkingShape);
        }

        // Dessiner les flèches pour indiquer les entrées
        // Entrée P1 (haut gauche)
        sf::ConvexShape p1Arrow(3);
        p1Arrow.setPoint(0, sf::Vector2f(420, 145));
        p1Arrow.setPoint(1, sf::Vector2f(420, 165));
        p1Arrow.setPoint(2, sf::Vector2f(440, 155));
        p1Arrow.setFillColor(sf::Color::White);
        window.draw(p1Arrow);

        // Entrée P2 (haut droite)
        sf::ConvexShape p2Arrow(3);
        p2Arrow.setPoint(0, sf::Vector2f(480, 145));
        p2Arrow.setPoint(1, sf::Vector2f(480, 165));
        p2Arrow.setPoint(2, sf::Vector2f(460, 155));
        p2Arrow.setFillColor(sf::Color::White);
        window.draw(p2Arrow);

        // Entrée P3 (bas gauche)
        sf::ConvexShape p3Arrow(3);
        p3Arrow.setPoint(0, sf::Vector2f(420, 530));
        p3Arrow.setPoint(1, sf::Vector2f(420, 550));
        p3Arrow.setPoint(2, sf::Vector2f(440, 540));
        p3Arrow.setFillColor(sf::Color::White);
        window.draw(p3Arrow);

        // Entrée P4 (bas droite)
        sf::ConvexShape p4Arrow(3);
        p4Arrow.setPoint(0, sf::Vector2f(480, 530));
        p4Arrow.setPoint(1, sf::Vector2f(480, 550));
        p4Arrow.setPoint(2, sf::Vector2f(460, 540));
        p4Arrow.setFillColor(sf::Color::White);
        window.draw(p4Arrow);

        for (auto& place : places) {
            sf::RectangleShape placeShape(sf::Vector2f(place.longueur, place.largeur));
            placeShape.setFillColor(place.dispo ? sf::Color(200, 200, 200) : sf::Color(100, 100, 100));
            placeShape.setOutlineColor(sf::Color::White);
            placeShape.setOutlineThickness(1);
            placeShape.setPosition(place.pos_place.get_pX() + 5, place.pos_place.get_pY() + 5);
            window.draw(placeShape);
        }

        for (auto& voiture : voitures) {
            sf::RectangleShape carShape;
            if (voiture.get_orientation() == HORIZONTAL) {
                carShape.setSize(sf::Vector2f(40.f, 20.f));
            } else { // VERTICAL
                carShape.setSize(sf::Vector2f(20.f, 40.f));
            }
            carShape.setFillColor(voiture.get_color());
            Position pos = voiture.get_position_voiture();
            carShape.setPosition(pos.get_pX(), pos.get_pY());
            window.draw(carShape);
        }

        window.display();
    }

    return 0;
}