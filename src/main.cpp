#include <SFML/Graphics.hpp>

int main() {
    sf::RenderWindow window(sf::VideoMode(800, 600), "Simulation Voiture");

    // Création de la route
    sf::RectangleShape roadShape(sf::Vector2f(500.f, 20.f));
    roadShape.setFillColor(sf::Color(169, 169, 169));
    roadShape.setPosition(100.f, 250.f);

    // Création du parking
    sf::RectangleShape parkingShape(sf::Vector2f(200.f, 100.f));
    parkingShape.setFillColor(sf::Color::Blue);
    parkingShape.setPosition(500.f, 200.f);

    // Création de la place de stationnement
    sf::RectangleShape placeShape(sf::Vector2f(50.f, 50.f));
    placeShape.setFillColor(sf::Color::Red);
    placeShape.setPosition(510.f, 210.f);

    // Création de la voiture
    sf::RectangleShape carShape(sf::Vector2f(50.f, 30.f));
    carShape.setFillColor(sf::Color::Green);
    sf::Vector2f carPosition(100.f, 235.f); // Aligné avec la route
    carShape.setPosition(carPosition);

    sf::Clock clock;
    float vitesseX = 2.f, vitesseY = 0.f;
    bool enRoute = true;

    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }

        // Déplacement de la voiture
        if (enRoute) {
            carPosition.x += vitesseX;
            if (carPosition.x >= 500) { // Arrivée au parking
                enRoute = false;
                vitesseX = 0;
                vitesseY = -2.f; // Tourne vers le parking
            }
        } else {
            carPosition.y += vitesseY;
            if (carPosition.y <= 210) { // Position alignée avec la place
                vitesseY = 0;
            }
        }
        carShape.setPosition(carPosition);

        // Rendu
        window.clear(sf::Color::Black);
        window.draw(roadShape);
        window.draw(parkingShape);
        window.draw(placeShape);
        window.draw(carShape);
        window.display();
    }

    return 0;
}
