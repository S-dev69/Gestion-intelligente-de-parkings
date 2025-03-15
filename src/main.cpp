#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>  // Ajoute cette ligne pour sqrt

struct Car {
    sf::RectangleShape shape;
    sf::Vector2f target;
    bool moving = true;
};

int main() {
    sf::RenderWindow window(sf::VideoMode(900, 700), "Simulation Parking");

    // Création des routes
    sf::RectangleShape roadHorizontal(sf::Vector2f(900.f, 50.f));
    roadHorizontal.setFillColor(sf::Color(169, 169, 169));
    roadHorizontal.setPosition(0.f, 300.f);
    
    sf::RectangleShape roadVertical(sf::Vector2f(50.f, 700.f));
    roadVertical.setFillColor(sf::Color(169, 169, 169));
    roadVertical.setPosition(425.f, 0.f);

    // Création des parkings
    std::vector<sf::RectangleShape> parkings;
    sf::RectangleShape parking1(sf::Vector2f(300.f, 200.f));
    parking1.setFillColor(sf::Color::Blue);
    parking1.setPosition(50.f, 50.f);
    parkings.push_back(parking1);
    
    sf::RectangleShape parking2(sf::Vector2f(300.f, 200.f));
    parking2.setFillColor(sf::Color::Blue);
    parking2.setPosition(550.f, 50.f);
    parkings.push_back(parking2);
    
    sf::RectangleShape parking3(sf::Vector2f(800.f, 200.f));
    parking3.setFillColor(sf::Color::Blue);
    parking3.setPosition(50.f, 450.f);
    parkings.push_back(parking3);

    // Création des places de parking
    std::vector<sf::RectangleShape> places;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 4; ++j) {
            sf::RectangleShape place(sf::Vector2f(50.f, 50.f));
            place.setFillColor(sf::Color::Red);
            place.setPosition(parkings[i].getPosition().x + 10 + j * 60, parkings[i].getPosition().y + 10);
            places.push_back(place);
        }
    }
    
    // Création des voitures
    std::vector<Car> cars;
    for (int i = 0; i < 3; ++i) {
        Car car;
        car.shape.setSize(sf::Vector2f(40.f, 20.f));
        car.shape.setFillColor(sf::Color::Green);
        car.shape.setPosition(100.f + i * 150.f, 320.f);
        car.target = places[i].getPosition();
        cars.push_back(car);
    }
    
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed)
                window.close();
        }
        
        // Déplacement des voitures
        for (auto &car : cars) {
            if (car.moving) {
                sf::Vector2f direction = car.target - car.shape.getPosition();
                float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
                if (length > 1.f) {
                    direction /= length;
                    car.shape.move(direction * 2.f);
                } else {
                    car.moving = false;
                }
            }
        }

        // Rendu
        window.clear(sf::Color::Black);
        window.draw(roadHorizontal);
        window.draw(roadVertical);
        for (auto &p : parkings) window.draw(p);
        for (auto &pl : places) window.draw(pl);
        for (auto &car : cars) window.draw(car.shape);
        window.display();
    }
    
    return 0;
}
