#include "Affichage.h"
#include <fstream>
#include <iostream>
#include <cstdlib>
#include <ctime>
#include <cmath>
using namespace std;

// Constructeur par défaut de la classe Affichage
Affichage::Affichage() 
    : window(sf::VideoMode(900, 700), "Simulation Parking"), 
      spawn_timer(0), spawn_interval(240) {
    // Configuration de la limite de fréquence d'images
    window.setFramerateLimit(60);
    // Initialisation du générateur de nombres aléatoires
    srand(time(0));
    // Initialisation du fichier de log
    initialize_log_file();
    // Initialisation des routes principales
    initialize_routes();
    // Initialisation des parkings
    initialize_parkings();
    // Initialisation des places de parking
    initialize_places();
    // Log pour déboguer la configuration des parkings
    for (auto& p : parkings) {
        Position entrance = p.get_entrance();
        std::cout << "Parking ID: " << p.get_id_park() << ", Entrée: (" << entrance.get_px() << ", " << entrance.get_py() 
                  << "), Places libres: " << p.get_nb_place_libre() << ", Prix: " << p.get_prix() << std::endl;
    }
}

// Destructeur de la classe Affichage
Affichage::~Affichage() {}

// Fonction pour initialiser le fichier de log des négociations
void Affichage::initialize_log_file() {
    ofstream log_file("data/negociation_log.txt", ios::trunc);
    if (log_file.is_open()) {
        log_file << "Journal des négociations\n";
        log_file << "=======================\n";
        log_file.close();
    } else {
        cerr << "Erreur : Impossible de créer ou vider le fichier data/negociation_log.txt" << endl;
    }
}

// Fonction pour initialiser les routes principales
void Affichage::initialize_routes() {
    // Route horizontale
    route1 = Route(Position(0, 330), 900, 40, 'e');
    // Route verticale
    route2 = Route(Position(430, 0), 40, 700, 's');
}

// Fonction pour initialiser les parkings
void Affichage::initialize_parkings() {
    // Parking 1 (haut gauche)
    Parking parking1;
    parking1.set_position(Position(0, 0));
    parking1.set_dimx(430);
    parking1.set_dimy(330);
    parking1.affecter_tableau(24);
    parking1.set_entrance(Position(430, 165));
    parking1.set_exit(Position(430, 165));
    parking1.set_prix(30.0f);
    parking1.set_id_park(1); 
    parking1.add_internal_road(Route(Position(0, 60), 430, 40, 'e'));
    parking1.add_internal_road(Route(Position(0, 142), 430, 40, 'e'));
    parking1.add_internal_road(Route(Position(0, 222), 430, 40, 'e'));
    parking1.add_internal_road(Route(Position(0, 305), 430, 40, 'e'));
    parkings.push_back(parking1);

    // Parking 2 (haut droite)
    Parking parking2;
    parking2.set_position(Position(470, 0));
    parking2.set_dimx(430);
    parking2.set_dimy(330);
    parking2.affecter_tableau(24);
    parking2.set_entrance(Position(470, 165));
    parking2.set_exit(Position(470, 165));
    parking2.set_prix(40.0f);
    parking2.set_id_park(2); 
    parking2.add_internal_road(Route(Position(470, 60), 430, 40, 'e'));
    parking2.add_internal_road(Route(Position(470, 142), 430, 40, 'e'));
    parking2.add_internal_road(Route(Position(470, 222), 430, 40, 'e'));
    parking2.add_internal_road(Route(Position(470, 305), 430, 40, 'e'));
    parkings.push_back(parking2);

    // Parking 3 (bas gauche)
    Parking parking3;
    parking3.set_position(Position(0, 370));
    parking3.set_dimx(430);
    parking3.set_dimy(330);
    parking3.affecter_tableau(24);
    parking3.set_entrance(Position(430, 535));
    parking3.set_exit(Position(430, 535));
    parking3.set_prix(25.0f);
    parking3.set_id_park(3); 
    parking3.add_internal_road(Route(Position(0, 370 + 60), 430, 40, 'e'));
    parking3.add_internal_road(Route(Position(0, 370 + 142), 430, 40, 'e'));
    parking3.add_internal_road(Route(Position(0, 370 + 222), 430, 40, 'e'));
    parking3.add_internal_road(Route(Position(0, 370 + 305), 430, 40, 'e'));
    parkings.push_back(parking3);

    // Parking 4 (bas droite)
    Parking parking4;
    parking4.set_position(Position(470, 370));
    parking4.set_dimx(430);
    parking4.set_dimy(330);
    parking4.affecter_tableau(24);
    parking4.set_entrance(Position(470, 535));
    parking4.set_exit(Position(470, 535));
    parking4.set_prix(35.0f);
    parking4.set_id_park(4); 
    parking4.add_internal_road(Route(Position(470, 370 + 60), 430, 40, 'e'));
    parking4.add_internal_road(Route(Position(470, 370 + 142), 430, 40, 'e'));
    parking4.add_internal_road(Route(Position(470, 370 + 222), 430, 40, 'e'));
    parking4.add_internal_road(Route(Position(470, 370 + 305), 430, 40, 'e'));
    parkings.push_back(parking4);
}

// Fonction pour initialiser les places de parking
void Affichage::initialize_places() {
    for (auto& parking : parkings) {
        float basex = parking.get_position().get_px() + 70;
        float basey = parking.get_position().get_py();
        for (int i = 0; i < 24; ++i) {
            float x = basex + (i % 6) * 50;
            float y;
            if (i < 6) y = basey + 30 - 10;
            else if (i < 12) y = basey + 121 - 10;
            else if (i < 18) y = basey + 202 - 10;
            else y = basey + 283.5 - 10;
            Place place(Position(x, y), 40, 20, true);
            places.push_back(place);
        }
    }
}

// Fonction pour gérer les événements de la fenêtre
void Affichage::handle_events() {
    sf::Event event;
    while (window.pollEvent(event)) {
        if (event.type == sf::Event::Closed) {
            window.close();
        }
    }
}

// Fonction pour générer une nouvelle voiture
void Affichage::spawn_voiture() {
    spawn_timer++;
    if (spawn_timer >= spawn_interval) {
        Voiture voiture;
        // Sélection aléatoire d'un point d'apparition
        int spawn_point = rand() % 4;
        switch (spawn_point) {
            case 0: voiture.set_position_voiture(Position(0, 350)); voiture.set_initial_direction('E'); break;
            case 1: voiture.set_position_voiture(Position(900 - 30, 350)); voiture.set_initial_direction('W'); break;
            case 2: voiture.set_position_voiture(Position(450, 0)); voiture.set_initial_direction('S'); break;
            case 3: voiture.set_position_voiture(Position(450, 700 - 15)); voiture.set_initial_direction('N'); break;
        }
        bool parking_assigned = false;
        int attempts = 0;
        // Tentative d'assignation d'un parking avec des places libres
        while (!parking_assigned && attempts < 4) {
            int park_index = rand() % parkings.size();
            if (parkings[park_index].get_nb_place_libre() > 0) {
                voiture.set_target_parking(&parkings[park_index]);
                voitures.push_back(voiture);
                parking_assigned = true;
            }
            attempts++;
        }
        spawn_timer = 0;
    }
}

// Fonction pour mettre à jour la position des voitures
void Affichage::update_voitures() {
    for (auto it = voitures.begin(); it != voitures.end();) {
        it->deplacer_voiture(route1, parkings, places, voitures);
        Position pos = it->get_position_voiture();
        bool should_remove = false;

        // Vérification si la voiture doit être supprimée
        if (it->get_state() == LEAVING) {
            if (it->get_target_parking()) {
                Position exit = it->get_target_parking()->get_exit();
                if (std::abs(pos.get_px() - exit.get_px()) < 2 && 
                    std::abs(pos.get_py() - exit.get_py()) < 2) {
                    should_remove = true;
                }
            }
            if ((std::abs(pos.get_px() - 0) < 2 && pos.get_py() == 350) ||
                (std::abs(pos.get_px() - 900) < 2 && pos.get_py() == 350) ||
                (std::abs(pos.get_py() - 0) < 2 && pos.get_px() == 450) ||
                (std::abs(pos.get_py() - 700) < 2 && pos.get_px() == 450)) {
                should_remove = true;
            }
        }

        if (should_remove) {
            it = voitures.erase(it);
        } else {
            ++it;
        }
    }
}

// Fonction pour rendre les éléments graphiques
void Affichage::render() {
    window.clear(sf::Color::Black);

    // Dessiner les parkings
    for (auto& parking : parkings) {
        sf::RectangleShape parking_shape(sf::Vector2f(parking.get_dimx(), parking.get_dimy()));
        parking_shape.setFillColor(sf::Color(50, 50, 50));
        parking_shape.setPosition(parking.get_position().get_px(), parking.get_position().get_py());
        window.draw(parking_shape);

        for (const auto& road : parking.get_internal_roads()) {
            sf::RectangleShape road_shape(sf::Vector2f(road.longueur, road.largeur));
            road_shape.setFillColor(sf::Color(100, 100, 100));
            road_shape.setPosition(road.route.get_px(), road.route.get_py());
            window.draw(road_shape);
        }
    }

    // Dessiner les routes principales
    sf::RectangleShape road_horizontal(sf::Vector2f(route1.longueur, route1.largeur));
    road_horizontal.setFillColor(sf::Color(169, 169, 169));
    road_horizontal.setPosition(route1.route.get_px(), route1.route.get_py());
    window.draw(road_horizontal);

    sf::RectangleShape line_horizontal(sf::Vector2f(route1.longueur, 2));
    line_horizontal.setFillColor(sf::Color::White);
    line_horizontal.setPosition(route1.route.get_px(), route1.route.get_py() + route1.largeur / 2 - 1);
    window.draw(line_horizontal);

    sf::RectangleShape road_vertical(sf::Vector2f(route2.longueur, route2.largeur));
    road_vertical.setFillColor(sf::Color(169, 169, 169));
    road_vertical.setPosition(route2.route.get_px(), route2.route.get_py());
    window.draw(road_vertical);

    sf::RectangleShape line_vertical(sf::Vector2f(2, route2.largeur));
    line_vertical.setFillColor(sf::Color::White);
    line_vertical.setPosition(route2.route.get_px() + route2.longueur / 2 - 1, route2.route.get_py());
    window.draw(line_vertical);

    // Dessiner le rond-point
    sf::CircleShape roundabout(40);
    roundabout.setFillColor(sf::Color(169, 169, 169));
    roundabout.setPosition(450 - 40, 350 - 40);
    window.draw(roundabout);

    sf::CircleShape green_space(15);
    green_space.setFillColor(sf::Color(0, 128, 0));
    green_space.setPosition(450 - 15, 350 - 15);
    window.draw(green_space);

    // Dessiner les places
    for (auto& place : places) {
        sf::RectangleShape place_shape(sf::Vector2f(place.longueur, place.largeur));
        place_shape.setFillColor(place.dispo ? sf::Color(200, 200, 200) : sf::Color(100, 100, 100));
        place_shape.setOutlineColor(sf::Color::White);
        place_shape.setOutlineThickness(1);
        place_shape.setPosition(place.pos_place.get_px(), place.pos_place.get_py());
        window.draw(place_shape);
    }

    // Dessiner les voitures
    for (auto& voiture : voitures) {
        sf::RectangleShape car_shape;
        float angle = voiture.get_angle();
        Position pos = voiture.get_position_voiture();

        // Forcer les voitures garées à être droites (rotation = 0)
        if (voiture.get_state() == PARKED) {
            car_shape.setSize(sf::Vector2f(40.f, 20.f)); // Taille correspondant aux places
            car_shape.setRotation(0); // Forcer la rotation à 0 pour garer droit
            voiture.set_orientation(HORIZONTAL); // Assurer une orientation horizontale
        }
        // Forcer l'orientation horizontale sur la route verticale (x ≈ 450)
        else if (std::abs(pos.get_px() - 450) < 5 || 
                 (voiture.get_state() == MOVING_TO_ROAD && (voiture.get_initial_direction() == 'N' || voiture.get_initial_direction() == 'S'))) {
            car_shape.setSize(sf::Vector2f(30.f, 15.f));
            voiture.set_orientation(HORIZONTAL);
            // Ajuster l'angle selon la direction (N ou S)
            if (voiture.get_initial_direction() == 'N') {
                voiture.set_angle(M_PI); // Vers le haut (180°)
            } else if (voiture.get_initial_direction() == 'S') {
                voiture.set_angle(0); // Vers le bas (0°)
            }
        } else if (voiture.get_state() == MOVING_TO_ENTRANCE && 
                   (voiture.get_target_parking()->get_entrance().get_py() < 350 || 
                    voiture.get_target_parking()->get_entrance().get_py() > 350)) {
            car_shape.setSize(sf::Vector2f(30.f, 15.f));
            voiture.set_orientation(HORIZONTAL);
        } else if (voiture.get_state() == LEAVING && 
                   (voiture.get_initial_direction() == 'N' || voiture.get_initial_direction() == 'S')) {
            car_shape.setSize(sf::Vector2f(30.f, 15.f));
            voiture.set_orientation(HORIZONTAL);
            // Ajuster l'angle selon la direction de sortie
            if (voiture.get_initial_direction() == 'N') {
                voiture.set_angle(M_PI); // Vers le haut
            } else {
                voiture.set_angle(0); // Vers le bas
            }
        } else if (voiture.get_orientation() == HORIZONTAL) {
            car_shape.setSize(sf::Vector2f(30.f, 15.f));
        } else {
            car_shape.setSize(sf::Vector2f(15.f, 30.f));
        }

        car_shape.setFillColor(voiture.get_color());
        car_shape.setPosition(pos.get_px(), pos.get_py());
        if (voiture.get_state() != PARKED) {
            car_shape.setRotation(angle * 180 / M_PI); // Appliquer la rotation sauf pour PARKED
        }
        window.draw(car_shape);
    }

    window.display();
}

// Fonction principale pour exécuter la simulation
void Affichage::run() {
    while (window.isOpen()) {
        handle_events();
        spawn_voiture();
        update_voitures();
        render();
    }
}