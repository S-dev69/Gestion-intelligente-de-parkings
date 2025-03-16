#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>
#include <unistd.h>  // Pour sleep
#include "Parking.h"
#include "Place.h"
#include "Position.h"
#include "Route.h"
#include "Voiture.h"

// Fonction pour déplacer une voiture avec une animation fluide sans utiliser la fonction distance
void deplacerVoiture(Voiture& voiture, const Route& route, std::vector<Parking>& parkings, std::vector<Place>& places) {
    Position currentPos = voiture.get_position_voiture();

    // Trouver une place de parking disponible
    Place* targetPlace = nullptr;
    for (auto& place : places) {
        if (place.dispo) {
            targetPlace = &place;
            break;  // Choisir la première place disponible
        }
    }

    // Si aucune place n'est disponible, la voiture continue de circuler
    if (!targetPlace) {
        std::cout << "Aucune place disponible pour la voiture." << std::endl;
        return;
    }

    Position targetPos = targetPlace->pos_place;  // Cible la place de parking disponible

    // Calcul de la distance entre les deux positions (sans utiliser la méthode distance)
    float deltaX = targetPos.get_pX() - currentPos.get_pX();
    float deltaY = targetPos.get_pY() - currentPos.get_pY();
    float distance = std::sqrt(deltaX * deltaX + deltaY * deltaY);  // Calcul de la distance euclidienne

    // Si la distance est suffisante, on déplace la voiture
    if (distance > 1) {
        // Calculer l'incrément du déplacement (animation fluide)
        float deplacement_x = deltaX / distance;
        float deplacement_y = deltaY / distance;

        // Mettre à jour la position de la voiture
        Position newPos(currentPos.get_pX() + deplacement_x, currentPos.get_pY() + deplacement_y);
        voiture.set_position_voiture(newPos);
    } else {
        // Si la voiture a atteint sa destination (parking), elle se gare
        voiture.set_position_voiture(targetPos);
        targetPlace->dispo = false;  // Marquer la place comme occupée
        std::cout << "Voiture garée à la place (" << targetPos.get_pX() << ", " << targetPos.get_pY() << ")" << std::endl;
    }
}

int main() {
    sf::RenderWindow window(sf::VideoMode(900, 700), "Simulation Parking");
    window.setFramerateLimit(60);  // Limite à 60 FPS pour une animation fluide

    // Création des routes
    Route route1(Position(0, 300), 900, 50, 'e');  // Route horizontale (est)
    Route route2(Position(425, 0), 50, 700, 's');  // Route verticale (sud)

    // Création des parkings
    std::vector<Parking> parkings;
    Parking parking1;
    parking1.set_Position(Position(50, 50));
    parking1.set_dimX(300);
    parking1.set_dimY(200);
    parking1.affecter_tableau(12);  // 12 places de parking
    parkings.push_back(parking1);

    Parking parking2;
    parking2.set_Position(Position(550, 50));
    parking2.set_dimX(300);
    parking2.set_dimY(200);
    parking2.affecter_tableau(12);
    parkings.push_back(parking2);

    Parking parking3;
    parking3.set_Position(Position(50, 450));
    parking3.set_dimX(800);
    parking3.set_dimY(200);
    parking3.affecter_tableau(12);
    parkings.push_back(parking3);

    // Création des places de parking
    std::vector<Place> places;
    for (auto& parking : parkings) {
        for (int i = 0; i < 12; ++i) {
            Place place(Position(parking.get_Position().get_pX() + 10 + (i % 4) * 60, parking.get_Position().get_pY() + 10 + (i / 4) * 60), 50, 50, true);
            places.push_back(place);
        }
    }

    // Création des voitures
    std::vector<Voiture> voitures;
    for (int i = 0; i < 3; ++i) {
        Voiture voiture;
        voiture.set_position_voiture(Position(100 + i * 150, 320));
        voiture.set_marque("Toyota");
        voiture.set_modele("Corolla");
        voitures.push_back(voiture);
    }

    // Boucle principale
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // Déplacement des voitures
        for (auto& voiture : voitures) {
            deplacerVoiture(voiture, route1, parkings, places);
        }

        // Rendu
        window.clear(sf::Color::Black);

        // Dessiner les routes
        sf::RectangleShape roadHorizontal(sf::Vector2f(route1.longueur, route1.largeur));
        roadHorizontal.setFillColor(sf::Color(169, 169, 169));
        roadHorizontal.setPosition(route1.route.get_pX(), route1.route.get_pY());
        window.draw(roadHorizontal);

        sf::RectangleShape roadVertical(sf::Vector2f(route2.longueur, route2.largeur));
        roadVertical.setFillColor(sf::Color(169, 169, 169));
        roadVertical.setPosition(route2.route.get_pX(), route2.route.get_pY());
        window.draw(roadVertical);

        // Dessiner les parkings
        for (auto& parking : parkings) {
            sf::RectangleShape parkingShape(sf::Vector2f(parking.get_dimX(), parking.get_dimY()));
            parkingShape.setFillColor(sf::Color::Blue);
            parkingShape.setPosition(parking.get_Position().get_pX(), parking.get_Position().get_pY());
            window.draw(parkingShape);
        }

        // Dessiner les places de parking
        for (auto& place : places) {
            sf::RectangleShape placeShape(sf::Vector2f(place.longueur, place.largeur));
            placeShape.setFillColor(place.dispo ? sf::Color::Red : sf::Color::Green);
            placeShape.setPosition(place.pos_place.get_pX(), place.pos_place.get_pY());
            window.draw(placeShape);
        }

        // Dessiner les voitures
        for (auto& voiture : voitures) {
            sf::RectangleShape carShape(sf::Vector2f(40.f, 20.f));
            carShape.setFillColor(sf::Color::Green);
            Position pos = voiture.get_position_voiture();
            carShape.setPosition(pos.get_pX(), pos.get_pY());
            window.draw(carShape);
        }

        window.display();
    }

    return 0;
}