
#include <SFML/Graphics.hpp>
#include "Voiture.h"
#include "Route.h"
#include "Parking.h"
#include "Place.h"
#include "Position.h"

int main() {
    // Créer une fenêtre SFML
    sf::RenderWindow window(sf::VideoMode(800, 600), "Simulation Voiture");

    // Créer une route (représentée par un rectangle)
    sf::RectangleShape roadShape(sf::Vector2f(500.f, 20.f));  // Route de longueur 500px et largeur 20px
    roadShape.setFillColor(sf::Color(169, 169, 169));  // Couleur grise pour la route (utilisation du RGB)
    roadShape.setPosition(100.f, 250.f);  // Position de la route

    // Créer un parking (représenté par un rectangle bleu)
    sf::RectangleShape parkingShape(sf::Vector2f(200.f, 100.f)); // Taille du parking
    parkingShape.setFillColor(sf::Color::Blue);  // Couleur du parking
    parkingShape.setPosition(500.f, 200.f); // Position du parking

    // Créer une place dans le parking (petit rectangle rouge)
    sf::RectangleShape placeShape(sf::Vector2f(50.f, 50.f));  // Taille de la place
    placeShape.setFillColor(sf::Color::Red);  // Couleur de la place
    placeShape.setPosition(510.f, 210.f);  // Position de la place dans le parking

    // Créer un objet voiture
    Voiture voiture;
    Position positionVoiture(100, 100); // Position initiale
    voiture.set_position_voiture(positionVoiture);

    // Créer un objet rectangle pour représenter la voiture
    sf::RectangleShape carShape(sf::Vector2f(50.f, 30.f));  // Taille de la voiture
    carShape.setFillColor(sf::Color::Green);  // Couleur de la voiture
    carShape.setPosition(positionVoiture.get_pX(), positionVoiture.get_pY());

    // Créer une horloge pour l'animation
    sf::Clock clock;

    // Variables de mouvement automatique
    float vitesseX = 2.f;  // Vitesse de déplacement de la voiture sur l'axe X
    float vitesseY = 0.f;  // Vitesse de déplacement de la voiture sur l'axe Y (déplace la voiture uniquement en horizontal ici)

    // Boucle de gestion de l'affichage et de l'animation
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // Logique de déplacement automatique de la voiture
        positionVoiture.set_pX(positionVoiture.get_pX() + vitesseX); // Déplacer la voiture automatiquement sur l'axe X
        positionVoiture.set_pY(positionVoiture.get_pY() + vitesseY); // Déplacer la voiture automatiquement sur l'axe Y

        // Si la voiture atteint la fin de la route, on la fait revenir au début (animation circulaire)
        if (positionVoiture.get_pX() > 600) {  // Limite la position de la voiture pour simuler un mouvement de retour
            positionVoiture.set_pX(100);  // Réinitialiser la position X de la voiture
        }

        // Mettre à jour la position de la voiture dans l'affichage
        carShape.setPosition(positionVoiture.get_pX(), positionVoiture.get_pY());

        // Effacer l'écran (mettre le fond en noir)
        window.clear(sf::Color::Black);

        // Dessiner la route
        window.draw(roadShape);

        // Dessiner le parking
        window.draw(parkingShape);

        // Dessiner la place dans le parking
        window.draw(placeShape);

        // Dessiner la voiture
        window.draw(carShape);

        // Afficher ce qui a été dessiné
        window.display();

        // Pour contrôler la vitesse de l'animation
        sf::Time elapsed = clock.getElapsedTime();
        if (elapsed.asSeconds() > 0.01f) {  // Tous les 10ms
            clock.restart();
        }
    }

    return 0;
}
