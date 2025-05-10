#include <SFML/Graphics.hpp>
#include <fstream>
#include <string>
#include <vector>
#include <iostream>
#include <cmath>

// Fonction pour dessiner une ligne épaisse entre deux points
void drawThickLine(sf::RenderWindow& window, sf::Vector2f p1, sf::Vector2f p2, float thickness, sf::Color color) {
    sf::Vector2f direction = p2 - p1;
    float length = std::sqrt(direction.x * direction.x + direction.y * direction.y);
    if (length == 0) return;

    sf::Vector2f unitDirection = direction / length;
    sf::Vector2f unitPerpendicular(-unitDirection.y, unitDirection.x);

    sf::Vector2f offset = (thickness / 2.0f) * unitPerpendicular;

    sf::Vertex quad[] = {
        sf::Vertex(p1 - offset, color),
        sf::Vertex(p1 + offset, color),
        sf::Vertex(p2 + offset, color),
        sf::Vertex(p2 - offset, color)
    };

    window.draw(quad, 4, sf::Quads);
}

int main() {
    // Lire les données de negociation_log.txt
    std::ifstream file("data/negociation_log.txt");
    if (!file.is_open()) {
        std::cerr << "Erreur : impossible d'ouvrir negociation_log.txt" << std::endl;
        return 1;
    }

    std::vector<float> initial_prices;
    std::vector<float> negotiated_prices;
    std::string line;
    while (std::getline(file, line)) {
        if (line.find("Prix initial:") != std::string::npos) {
            float price = std::stof(line.substr(line.find(":") + 2));
            initial_prices.push_back(price);
        }
        if (line.find("Prix après négociation:") != std::string::npos) {
            float price = std::stof(line.substr(line.find(":") + 2));
            negotiated_prices.push_back(price);
        }
    }
    file.close();

    if (initial_prices.size() != negotiated_prices.size()) {
        std::cerr << "Erreur : nombre de prix initiaux et négociés incohérent" << std::endl;
        return 1;
    }
    int num_entries = initial_prices.size();

    // Créer une fenêtre SFML sans synchronisation verticale
    sf::RenderWindow window(sf::VideoMode(900, 500), "Negotiation Price Trends");
    window.setVerticalSyncEnabled(false);

    // Charger une police depuis data/
    sf::Font font;
    if (!font.loadFromFile("data/arial.ttf")) {
        std::cout << "Avertissement : police data/arial.ttf non trouvée, texte désactivé" << std::endl;
    }

    // Titre
    sf::Text title("Evolution des Prix Initiaux et Apres Negociation", font, 20);
    title.setPosition(200, 10);
    title.setFillColor(sf::Color::Black);

    // Légende
    sf::RectangleShape legendInitial(sf::Vector2f(20, 20));
    legendInitial.setPosition(650, 50);
    legendInitial.setFillColor(sf::Color(0, 102, 204)); // Bleu foncé
    sf::Text legendInitialText("Prix Initial", font, 15);
    legendInitialText.setPosition(680, 50);
    legendInitialText.setFillColor(sf::Color::Black);

    sf::RectangleShape legendNegotiated(sf::Vector2f(20, 20));
    legendNegotiated.setPosition(650, 80);
    legendNegotiated.setFillColor(sf::Color::Red);
    sf::Text legendNegotiatedText("Prix Apres Negociation", font, 15);
    legendNegotiatedText.setPosition(680, 80);
    legendNegotiatedText.setFillColor(sf::Color::Black);

    // Définir les échelles pour la courbe
    float max_price = 45.0f;
    float min_price = 20.0f;
    float x_scale = 700.0f / (num_entries - 1);
    float y_scale = 350.0f / (max_price - min_price);
    float offset = 5.0f; // Décalage vertical pour éviter la superposition

    // Créer les courbes (avec décalage)
    std::vector<sf::Vector2f> initial_points;
    std::vector<sf::Vector2f> negotiated_points;
    for (int i = 0; i < num_entries; ++i) {
        float x = 100.0f + i * x_scale;
        float y_initial = 450.0f - (initial_prices[i] - min_price) * y_scale;
        float y_negotiated = 450.0f - (negotiated_prices[i] - min_price) * y_scale + offset; // Décalage vers le bas
        initial_points.push_back(sf::Vector2f(x, y_initial));
        negotiated_points.push_back(sf::Vector2f(x, y_negotiated));
    }

    // Axes
    sf::VertexArray x_axis(sf::Lines, 2);
    x_axis[0].position = sf::Vector2f(100, 450);
    x_axis[1].position = sf::Vector2f(800, 450);
    x_axis[0].color = x_axis[1].color = sf::Color::Black;

    sf::VertexArray y_axis(sf::Lines, 2);
    y_axis[0].position = sf::Vector2f(100, 100);
    y_axis[1].position = sf::Vector2f(100, 450);
    y_axis[0].color = y_axis[1].color = sf::Color::Black;

    // Étiquettes des axes
    sf::Text x_label("Negociation (Index)", font, 15);
    x_label.setPosition(400, 470);
    x_label.setFillColor(sf::Color::Black);

    sf::Text y_label("Prix", font, 15);
    y_label.setPosition(40, 100);
    y_label.setRotation(-90);
    y_label.setFillColor(sf::Color::Black);

    // Graduations sur l'axe Y (Prix)
    std::vector<sf::Text> y_marks;
    for (int price = 20; price <= 45; price += 5) {
        float y = 450.0f - (price - min_price) * y_scale;
        sf::Text mark(std::to_string(price), font, 12);
        mark.setPosition(60, y - 10);
        mark.setFillColor(sf::Color::Black);
        y_marks.push_back(mark);
    }

    // Graduations sur l'axe X (Index)
    std::vector<sf::Text> x_marks;
    for (int idx = 1; idx <= 45; idx += 5) {
        float x = 100.0f + (idx - 1) * x_scale;
        sf::Text mark(std::to_string(idx), font, 12);
        mark.setPosition(x - 5, 455);
        mark.setFillColor(sf::Color::Black);
        x_marks.push_back(mark);
    }

    // Boucle principale
    while (window.isOpen()) {
        sf::Event event;
        while (window.pollEvent(event)) {
            if (event.type == sf::Event::Closed) window.close();
        }

        window.clear(sf::Color::White);
        if (font.getInfo().family == "Arial") {
            window.draw(title);
            window.draw(legendInitial);
            window.draw(legendInitialText);
            window.draw(legendNegotiated);
            window.draw(legendNegotiatedText);
            window.draw(x_label);
            window.draw(y_label);
            for (const auto& mark : y_marks) {
                window.draw(mark);
            }
            for (const auto& mark : x_marks) {
                window.draw(mark);
            }
        }
        window.draw(x_axis);
        window.draw(y_axis);

        // Dessiner les courbes avec des lignes épaisses
        for (size_t i = 0; i < initial_points.size() - 1; ++i) {
            drawThickLine(window, initial_points[i], initial_points[i + 1], 3.0f, sf::Color(0, 102, 204));
        }
        for (size_t i = 0; i < negotiated_points.size() - 1; ++i) {
            drawThickLine(window, negotiated_points[i], negotiated_points[i + 1], 3.0f, sf::Color::Red);
        }

        window.display();
    }

    return 0;
}