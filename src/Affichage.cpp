#include "Affichage.h"
#include <fstream>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cmath>
using namespace std;

Affichage::Affichage() 
    : window(sf::VideoMode(900, 700), "Simulation Parking"), 
      spawnTimer(0), spawnInterval(240) {
    window.setFramerateLimit(60);
    srand(time(0));
    initializeLogFile();
    initializeRoutes();
    initializeParkings();
    initializePlaces();
}

Affichage::~Affichage() {}

void Affichage::initializeLogFile() {
    ofstream logFile("data/negociation_log.txt", ios::trunc);
    if (logFile.is_open()) {
        logFile << "Journal des négociations\n";
        logFile << "=======================\n";
        logFile.close();
    } else {
        cerr << "Erreur : Impossible de créer ou vider le fichier data/negociation_log.txt" << endl;
    }
}

void Affichage::initializeRoutes() {
    route1 = Route(Position(0, 330), 900, 40, 'e'); // Route horizontale
    route2 = Route(Position(430, 0), 40, 700, 's'); // Route verticale
}

void Affichage::initializeParkings() {
    // Parking 1 (haut gauche)
    Parking parking1;
    parking1.set_Position(Position(0, 0));
    parking1.set_dimX(430);
    parking1.set_dimY(330);
    parking1.affecter_tableau(24);
    parking1.set_entrance(Position(430, 165));
    parking1.set_exit(Position(430, 165));
    parking1.set_Prix(30.0f);
    parking1.add_internalRoad(Route(Position(0, 60), 430, 40, 'e'));
    parking1.add_internalRoad(Route(Position(0, 142), 430, 40, 'e'));
    parking1.add_internalRoad(Route(Position(0, 222), 430, 40, 'e'));
    parking1.add_internalRoad(Route(Position(0, 305), 430, 40, 'e'));
    parkings.push_back(parking1);

    // Parking 2 (haut droite)
    Parking parking2;
    parking2.set_Position(Position(470, 0));
    parking2.set_dimX(430);
    parking2.set_dimY(330);
    parking2.affecter_tableau(24);
    parking2.set_entrance(Position(470, 165));
    parking2.set_exit(Position(470, 165));
    parking2.set_Prix(40.0f);
    parking2.add_internalRoad(Route(Position(470, 60), 430, 40, 'e'));
    parking2.add_internalRoad(Route(Position(470, 142), 430, 40, 'e'));
    parking2.add_internalRoad(Route(Position(470, 222), 430, 40, 'e'));
    parking2.add_internalRoad(Route(Position(470, 305), 430, 40, 'e'));
    parkings.push_back(parking2);

    // Parking 3 (bas gauche)
    Parking parking3;
    parking3.set_Position(Position(0, 370));
    parking3.set_dimX(430);
    parking3.set_dimY(330);
    parking3.affecter_tableau(24);
    parking3.set_entrance(Position(430, 535));
    parking3.set_exit(Position(430, 535));
    parking3.set_Prix(25.0f);
    parking3.add_internalRoad(Route(Position(0, 370 + 60), 430, 40, 'e'));
    parking3.add_internalRoad(Route(Position(0, 370 + 142), 430, 40, 'e'));
    parking3.add_internalRoad(Route(Position(0, 370 + 222), 430, 40, 'e'));
    parking3.add_internalRoad(Route(Position(0, 370 + 305), 430, 40, 'e'));
    parkings.push_back(parking3);

    // Parking 4 (bas droite)
    Parking parking4;
    parking4.set_Position(Position(470, 370));
    parking4.set_dimX(430);
    parking4.set_dimY(330);
    parking4.affecter_tableau(24);
    parking4.set_entrance(Position(470, 535));
    parking4.set_exit(Position(470, 535));
    parking4.set_Prix(35.0f);
    parking4.add_internalRoad(Route(Position(470, 370 + 60), 430, 40, 'e'));
    parking4.add_internalRoad(Route(Position(470, 370 + 142), 430, 40, 'e'));
    parking4.add_internalRoad(Route(Position(470, 370 + 222), 430, 40, 'e'));
    parking4.add_internalRoad(Route(Position(470, 370 + 305), 430, 40, 'e'));
    parkings.push_back(parking4);
}

void Affichage::initializePlaces() {
    for (auto& parking : parkings) {
        float baseX = parking.get_Position().get_pX() + 70;
        float baseY = parking.get_Position().get_pY();
        for (int i = 0; i < 24; ++i) {
            float x = baseX + (i % 6) * 50;
            float y;
            if (i < 6) y = baseY + 30 - 10;
            else if (i < 12) y = baseY + 121 - 10;
            else if (i < 18) y = baseY + 202 - 10;
            else y = baseY + 283.5 - 10;
            Place place(Position(x, y), 40, 20, true);
            places.push_back(place);
        }
    }
}

void Affichage::handleEvents() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        }
    }
}

void Affichage::spawnVoiture() {
    spawnTimer++;
    if (spawnTimer >= spawnInterval) {
        Voiture voiture;
        int spawnPoint = rand() % 4;
        switch (spawnPoint) {
            case 0: voiture.set_position_voiture(Position(0, 350)); voiture.set_initialDirection('E'); break;
            case 1: voiture.set_position_voiture(Position(900 - 30, 350)); voiture.set_initialDirection('W'); break;
            case 2: voiture.set_position_voiture(Position(450, 0)); voiture.set_initialDirection('S'); break;
            case 3: voiture.set_position_voiture(Position(450, 700 - 15)); voiture.set_initialDirection('N'); break;
        }
        bool parkingAssigned = false;
        int attempts = 0;
        while (!parkingAssigned && attempts < 4) {
            int parkIndex = rand() % parkings.size();
            if (parkings[parkIndex].get_NbPlaceLibre() > 0) {
                voiture.set_targetParking(&parkings[parkIndex]);
                voitures.push_back(voiture);
                parkingAssigned = true;
            }
            attempts++;
        }
        spawnTimer = 0;
    }
}

void Affichage::updateVoitures() {
    for (auto it = voitures.begin(); it != voitures.end();) {
        it->deplacerVoiture(route1, parkings, places, voitures);
        Position pos = it->get_position_voiture();
        bool shouldRemove = false;

        if (it->get_state() == LEAVING) {
            if (it->get_targetParking()) {
                Position exit = it->get_targetParking()->get_exit();
                if (std::abs(pos.get_pX() - exit.get_pX()) < 2 && 
                    std::abs(pos.get_pY() - exit.get_pY()) < 2) {
                    shouldRemove = true;
                }
            }
            if (std::abs(pos.get_pX() - 0) < 2 && pos.get_pY() == 350 ||
                std::abs(pos.get_pX() - 900) < 2 && pos.get_pY() == 350 ||
                std::abs(pos.get_pY() - 0) < 2 && pos.get_pX() == 450 ||
                std::abs(pos.get_pY() - 700) < 2 && pos.get_pX() == 450) {
                shouldRemove = true;
            }
        }

        if (shouldRemove) {
            it = voitures.erase(it);
        } else {
            ++it;
        }
    }
}

void Affichage::render() {
    window.clear(sf::Color::Black);

    // Dessiner les parkings
    for (auto& parking : parkings) {
        sf::RectangleShape parkingShape(sf::Vector2f(parking.get_dimX(), parking.get_dimY()));
        parkingShape.setFillColor(sf::Color(50, 50, 50));
        parkingShape.setPosition(parking.get_Position().get_pX(), parking.get_Position().get_pY());
        window.draw(parkingShape);

        for (const auto& road : parking.get_internalRoads()) {
            sf::RectangleShape roadShape(sf::Vector2f(road.longueur, road.largeur));
            roadShape.setFillColor(sf::Color(100, 100, 100));
            roadShape.setPosition(road.route.get_pX(), road.route.get_pY());
            window.draw(roadShape);
        }
    }

    // Dessiner les routes principales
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

    // Dessiner le rond-point
    sf::CircleShape roundabout(40);
    roundabout.setFillColor(sf::Color(169, 169, 169));
    roundabout.setPosition(450 - 40, 350 - 40);
    window.draw(roundabout);

    sf::CircleShape greenSpace(15);
    greenSpace.setFillColor(sf::Color(0, 128, 0));
    greenSpace.setPosition(450 - 15, 350 - 15);
    window.draw(greenSpace);

    // Dessiner les places
    for (auto& place : places) {
        sf::RectangleShape placeShape(sf::Vector2f(place.longueur, place.largeur));
        placeShape.setFillColor(place.dispo ? sf::Color(200, 200, 200) : sf::Color(100, 100, 100));
        placeShape.setOutlineColor(sf::Color::White);
        placeShape.setOutlineThickness(1);
        placeShape.setPosition(place.pos_place.get_pX(), place.pos_place.get_pY());
        window.draw(placeShape);
    }

    // Dessiner les voitures
    for (auto& voiture : voitures) {
        sf::RectangleShape carShape;
        float angle = voiture.get_angle();
        Position pos = voiture.get_position_voiture();

        // Forcer l'orientation horizontale sur la route verticale (x ≈ 450)
        if (std::abs(pos.get_pX() - 450) < 5 || 
            (voiture.get_state() == MOVING_TO_ROAD && (voiture.get_initialDirection() == 'N' || voiture.get_initialDirection() == 'S'))) {
            carShape.setSize(sf::Vector2f(30.f, 15.f));
            voiture.set_orientation(HORIZONTAL);
            // Ajuster l'angle selon la direction (N ou S)
            if (voiture.get_initialDirection() == 'N') {
                voiture.set_angle(M_PI); // Vers le haut (180°)
            } else if (voiture.get_initialDirection() == 'S') {
                voiture.set_angle(0); // Vers le bas (0°)
            }
        } else if (voiture.get_state() == MOVING_TO_ENTRANCE && 
                   (voiture.get_targetParking()->get_entrance().get_pY() < 350 || 
                    voiture.get_targetParking()->get_entrance().get_pY() > 350)) {
            carShape.setSize(sf::Vector2f(30.f, 15.f));
            voiture.set_orientation(HORIZONTAL);
        } else if (voiture.get_state() == LEAVING && 
                   (voiture.get_initialDirection() == 'N' || voiture.get_initialDirection() == 'S')) {
            carShape.setSize(sf::Vector2f(30.f, 15.f));
            voiture.set_orientation(HORIZONTAL);
            // Ajuster l'angle selon la direction de sortie
            if (voiture.get_initialDirection() == 'N') {
                voiture.set_angle(M_PI); // Vers le haut
            } else {
                voiture.set_angle(0); // Vers le bas
            }
        } else if (voiture.get_orientation() == HORIZONTAL) {
            carShape.setSize(sf::Vector2f(30.f, 15.f));
        } else {
            carShape.setSize(sf::Vector2f(15.f, 30.f));
        }

        carShape.setFillColor(voiture.get_color());
        carShape.setPosition(pos.get_pX(), pos.get_pY());
        carShape.setRotation(angle * 180 / M_PI);
        window.draw(carShape);
    }

    window.display();
}

void Affichage::run() {
    while (window.isOpen()) {
        handleEvents();
        spawnVoiture();
        updateVoitures();
        render();
    }
}