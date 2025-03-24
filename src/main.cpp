#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>
#include <unistd.h>  // Pour sleep
#include "Parking.h"
#include "Place.h"
#include "Position.h"
#include "Route.h"
#include "Voiture.h"

int main() {
    sf::RenderWindow window(sf::VideoMode(900, 700), "Simulation Parking");
    window.setFramerateLimit(60);

    int nextParkIndex = 0;

    Route route1(Position(0, 300), 900, 50, 'e');
    Route route2(Position(425, 0), 50, 700, 's');

    std::vector<Parking> parkings;
    Parking parking1;
    parking1.set_Position(Position(50, 50));
    parking1.set_dimX(300);
    parking1.set_dimY(200);
    parking1.affecter_tableau(12);
    parking1.set_entrance(Position(350, 150));
    parkings.push_back(parking1);

    Parking parking2;
    parking2.set_Position(Position(550, 50));
    parking2.set_dimX(300);
    parking2.set_dimY(200);
    parking2.affecter_tableau(12);
    parking2.set_entrance(Position(550, 150));
    parkings.push_back(parking2);

    Parking parking3;
    parking3.set_Position(Position(50, 450));
    parking3.set_dimX(800);
    parking3.set_dimY(200);
    parking3.affecter_tableau(12);
    parking3.set_entrance(Position(450, 450));
    parkings.push_back(parking3);

    std::vector<Place> places;
    for (auto& parking : parkings) {
        for (int i = 0; i < 12; ++i) {
            Place place(Position(parking.get_Position().get_pX() + 10 + (i % 4) * 60, parking.get_Position().get_pY() + 10 + (i / 4) * 60), 50, 50, true);
            places.push_back(place);
        }
    }

    std::vector<Voiture> voitures;
    int spawnTimer = 0;
    const int spawnInterval = 60;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        spawnTimer++;
        if (spawnTimer >= spawnInterval) {
            Voiture voiture;
            voiture.set_position_voiture(Position(0, 320));
            voiture.set_marque("Toyota");
            voiture.set_modele("Corolla");
            voiture.set_targetParking(&parkings[nextParkIndex]);
            nextParkIndex = (nextParkIndex + 1) % 3;
            voitures.push_back(voiture);
            spawnTimer = 0;
        }

        // Déplacement des voitures et suppression des voitures sortantes
        for (auto it = voitures.begin(); it != voitures.end();) {
            //it->deplacerVoiture(route1, parkings, places);
            it->deplacerVoiture(route2, parkings, places);
            if (it->get_state() == LEAVING && 
                it->get_position_voiture().get_pX() == it->get_targetParking()->get_entrance().get_pX() &&
                it->get_position_voiture().get_pY() == it->get_targetParking()->get_entrance().get_pY()) {
                it = voitures.erase(it);  
            } else {
                ++it;
            }
        }

        window.clear(sf::Color::Black);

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
            parkingShape.setFillColor(sf::Color::Blue);
            parkingShape.setPosition(parking.get_Position().get_pX(), parking.get_Position().get_pY());
            window.draw(parkingShape);

            sf::RectangleShape entranceShape(sf::Vector2f(20, 20));
            entranceShape.setFillColor(sf::Color::Yellow);
            Position entrance = parking.get_entrance();
            entranceShape.setPosition(entrance.get_pX(), entrance.get_pY());
            window.draw(entranceShape);
        }

        for (auto& place : places) {
            sf::RectangleShape placeShape(sf::Vector2f(place.longueur, place.largeur));
            placeShape.setFillColor(place.dispo ? sf::Color::Red : sf::Color::Green);
            placeShape.setPosition(place.pos_place.get_pX(), place.pos_place.get_pY());
            window.draw(placeShape);
        }

        for (auto& voiture : voitures) {
            sf::RectangleShape carShape(sf::Vector2f(20.f, 20.f));
            carShape.setFillColor(voiture.get_color());
            Position pos = voiture.get_position_voiture();
            carShape.setPosition(pos.get_pX(), pos.get_pY());
            window.draw(carShape);
        }

        window.display();
    }

    return 0;
}