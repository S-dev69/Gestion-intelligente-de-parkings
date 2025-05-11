#include <iostream>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <vector>
#include <cassert>
#include <cmath>
#include <fstream>
#include <chrono>
#include <iomanip>
#include <string>
using namespace std;
#include "Voiture.h"
#include "Parking.h"
#include "Position.h"
#include "Route.h"
#include "Place.h"

// Fonction pour enregistrer les détails d'une négociation dans un fichier log
void log_negociation(const Voiture& voiture, const Parking* parking, float prix_initial, float prix_final, bool succes, const std::string& entry_time = "") {
    std::ofstream log_file("data/negociation_log.txt", std::ios::app);
    if (log_file.is_open()) {
        log_file << "Voiture: " << voiture.get_marque() << " " << voiture.get_modele() << "\n";
        log_file << "Conducteur: " << voiture.get_nom() << " " << voiture.get_prenom() << "\n";
        log_file << "Parking ID: " << parking->get_id_park() << "\n";
        log_file << "Prix initial: " << prix_initial << "\n";
        log_file << "Prix après négociation: " << prix_final << "\n";
        log_file << "Négociation réussie: " << (succes ? "Oui" : "Non") << "\n";
        if (succes && !entry_time.empty()) {
            log_file << "Heure d'entrée: " << entry_time << "\n";
        }
        log_file << "------------------------\n";
        log_file.close();
    } else {
        std::cerr << "Erreur : Impossible d'ouvrir le fichier negociation_log.txt" << std::endl;
    }
}

// Constructeur par défaut de la classe Voiture
Voiture::Voiture() {
    // Initialisation des noms et prénoms aléatoires pour le conducteur
    static const std::string noms[] = {"Martin", "Nguyen", "Smith", "Dubois", "Garcia", "Khan", "Tanaka", "Haddad", "Rossi", "Singh", "Müller", "Lopez", "Kim", "Ivanov", "Ahmed", "Lefevre", "Chen", "Silva", "Popescu", "Andersson", "Zhang", "Yilmaz", "Costa", "Morin", "Patel", "Gonzalez", "Schneider", "Osei", "Takahashi", "Hussein", "Williams", "Nakamura", "Cissé", "Fernandez", "Ali", "Leblanc", "Bianchi", "Nowak", "Diallo", "Jansen", "Rodriguez", "Meunier", "Bakr", "Öztürk", "Carvalho", "Santos", "Duarte", "Hamad", "Mohammed", "Dupont", "Lee", "Rahimi", "Morales", "Petrov", "Ait", "Gao", "Castro", "Mkandawire", "Kowalski", "Fischer", "Ribeiro", "Ndiaye", "Tan", "Berg"};
    static const std::string prenoms[] = {"Noah", "Olivia", "Ethan", "Ava", "Lucas", "Isabella", "Mia", "Sophia", "Amir", "Fatima", "Hugo", "Chloe", "Mohamed", "Lea", "Yuki", "Aya", "Aria", "Zoe", "Kenji", "Lina", "Tariq", "Sasha", "Inaya", "Mateo", "Giulia", "Ivan", "Aisha", "Ravi", "Sofia", "Nina", "Omar", "Naomi", "Leo", "Elsa", "Abel", "Sara", "Ibrahim", "Camila", "Amara", "Kai", "Yara", "Soren", "Anya", "Malik", "Maya", "Kilian", "Lucia", "Adil", "Jade", "Jin", "Noor", "Rania", "Alex", "Hana", "Milo", "Nour", "Owen", "Liya", "Rami", "Tao", "Amin", "Selma", "Elio", "Imane"};
    conducteur_voiture.nom = noms[rand() % 64];
    conducteur_voiture.prenom = prenoms[rand() % 64];
    conducteur_voiture.prix_max_reservation = rand() % 50 + 10;
    conducteur_voiture.solde = 100.0f;
    vitesse = 0;
    // Initialisation des marques et modèles de voitures
    static const std::string marques_voitures[] = {
        "Abarth", "Acura", "Alfa Romeo", "Alpine", "Aston Martin", "Audi", "Bentley", "BMW", "Bugatti", "Buick",
        "Cadillac", "Chevrolet", "Chrysler", "Citroën", "Cupra", "Dacia", "Daewoo", "Daihatsu", "Dodge", "DS Automobiles",
        "Ferrari", "Fiat", "Ford", "Genesis", "GMC", "Honda", "Hyundai", "Infiniti", "Isuzu", "Jaguar",
        "Jeep", "Kia", "Lamborghini", "Lancia", "Land Rover", "Lexus", "Lincoln", "Lotus", "Maserati", "Mazda",
        "McLaren", "Mercedes-Benz", "MG", "Mini", "Mitsubishi", "Nissan", "Opel", "Peugeot", "Polestar", "Porsche",
        "RAM", "Renault", "Rolls-Royce", "Saab", "Seat", "Škoda", "Smart", "SsangYong", "Subaru", "Suzuki",
        "Tesla", "Toyota", "Volkswagen", "Volvo"
    };
    marque = marques_voitures[rand() % 64];
    static const std::string modeles_voitures[] = {
        "1962", "1963", "1964", "1965", "1966", "1967", "1968", "1969", "1970", "1971",
        "1972", "1973", "1974", "1975", "1976", "1977", "1978", "1979", "1980", "1981",
        "1982", "1983", "1984", "1985", "1986", "1987", "1988", "1989", "1990", "1991",
        "1992", "1993", "1994", "1995", "1996", "1997", "1998", "1999", "2000", "2001",
        "2002", "2003", "2004", "2005", "2006", "2007", "2008", "2009", "2010", "2011",
        "2012", "2013", "2014", "2015", "2016", "2017", "2018", "2019", "2020", "2021",
        "2022", "2023", "2024", "2025"
    };
    modele = modeles_voitures[rand() % 64];
    state = MOVING_TO_ROAD;
    target_parking = nullptr;
    target_place = nullptr;
    parked_timer = 0;
    // Initialisation de la couleur de la voiture
    static sf::Color colors[] = {sf::Color::Red, sf::Color::Blue, sf::Color::Yellow, sf::Color::Green};
    int color_index = rand() % 4;
    color = colors[color_index];
    orientation = HORIZONTAL;
    round_about_angle = 0;
    exit_angle = 0;
    movement_step = 0;
    initial_direction = 'E';
    angle = 0;
}

// Destructeur de la classe Voiture
Voiture::~Voiture() {
    // Réinitialisation des attributs du conducteur et de la voiture
    conducteur_voiture.nom = "";
    conducteur_voiture.prenom = "";
    conducteur_voiture.prix_max_reservation = 0;
    conducteur_voiture.solde = 0.0;
    vitesse = 0;
    marque = "";
    modele = "";
}

// Fonction pour négocier le prix avec un parking
bool Voiture::negocier_avec_parking(Parking* parking, std::vector<Parking>& parkings, std::vector<Place>& places) {
    bool succes;
    float prix_initial = parking->get_prix();
    float prix_final = prix_initial;
    std::string entry_time = "";
    
    // Vérification si le parking existe
    if (!parking) {
        succes = false;
    } else {
        float prix_parking = parking->get_prix();
        // Vérification si le prix est acceptable pour le conducteur
        if (conducteur_voiture.prix_max_reservation >= prix_parking) {
            cout << "Voiture accepte le prix de " << prix_parking << " pour le parking." << endl;
            succes = true;
            // Capture de l'heure actuelle
            auto now = std::chrono::system_clock::now();
            auto now_time_t = std::chrono::system_clock::to_time_t(now);
            std::stringstream ss;
            ss << std::put_time(std::localtime(&now_time_t), "%Y-%m-%d %H:%M:%S");
            entry_time = ss.str();
        } else {
            cout << "Voiture trouve le prix de " << prix_parking << " trop élevé (max: " << conducteur_voiture.prix_max_reservation << ")." << endl;
            // Proposition d'un prix réduit
            float nouveau_prix = prix_parking * 0.9;
            if (conducteur_voiture.prix_max_reservation >= nouveau_prix) {
                parking->set_prix(nouveau_prix);
                cout << "Négociation réussie ! Le parking réduit son prix à " << nouveau_prix << "." << endl;
                succes = true;
                prix_final = nouveau_prix;
                // Capture de l'heure actuelle
                auto now = std::chrono::system_clock::now();
                auto now_time_t = std::chrono::system_clock::to_time_t(now);
                std::stringstream ss;
                ss << std::put_time(std::localtime(&now_time_t), "%Y-%m-%d %H:%M:%S");
                entry_time = ss.str();
            } else {
                cout << "Négociation échouée. La voiture continuera à chercher un parking." << endl;
                succes = false;
            }
        }
    }
    
    // Enregistrement des détails de la négociation
    log_negociation(*this, parking, prix_initial, prix_final, succes, entry_time);
    return succes;
}

// Fonction pour trouver la route interne la plus proche d'une place dans un parking
float Voiture::find_nearest_roady(float placey, Parking* parking) {
    float min_distance = std::numeric_limits<float>::max();
    float nearesty = parking->get_internal_roads()[0].route.get_py() + parking->get_internal_roads()[0].largeur / 2;
    for (const auto& road : parking->get_internal_roads()) {
        float roady = road.route.get_py() + road.largeur / 2;
        float distance = std::abs(placey - roady);
        if (distance < min_distance) {
            min_distance = distance;
            nearesty = roady;
        }
    }
    return nearesty;
}

// Fonction principale pour gérer le déplacement de la voiture
void Voiture::deplacer_voiture(const Route& route, std::vector<Parking>& parkings, std::vector<Place>& places, std::vector<Voiture>& voitures) {
    // Initialisation du générateur de nombres aléatoires
    srand((unsigned int)time(NULL));
    Position current_pos = get_position_voiture();
    const float centerx = 450;
    const float centery = 350;
    const float radius = 40;
    const float approach_distance = 60;

    // Vérification si la voiture peut entrer dans le rond-point
    bool can_enter_roundabout = true;
    for (auto& other_car : voitures) {
        if (&other_car != this && other_car.get_state() == CIRCULATING_IN_ROUNDABOUT) {
            float other_angle = other_car.get_round_about_angle();
            float angle_diff = fmod(other_angle - round_about_angle + 2 * M_PI, 2 * M_PI);
            if (angle_diff < M_PI / 2 && angle_diff > 0) { 
                can_enter_roundabout = false;
                break;
            }
        }
    }

    // État : déplacement vers la route
    if (get_state() == MOVING_TO_ROAD) {
        float distance_to_center = sqrt(pow(current_pos.get_px() - centerx, 2) + pow(current_pos.get_py() - centery, 2));
        if (distance_to_center <= approach_distance) {
            if (can_enter_roundabout) {
                set_state(APPROACHING_ROUNDABOUT);
                // Définition de l'angle initial dans le rond-point selon la direction
                switch (initial_direction) {
                    case 'E': round_about_angle = M_PI; break;
                    case 'W': round_about_angle = 0; break;
                    case 'S': round_about_angle = 3 * M_PI / 2; break;
                    case 'N': round_about_angle = M_PI / 2; break;
                }
            } else {
                set_vitesse(get_vitesse() * 0.5);
            }
        } else {
            float speed = 1.0f;
            if (initial_direction == 'N' || initial_direction == 'S') {
                set_orientation(VERTICAL);
                if (initial_direction == 'N') {
                    set_position_voiture(Position(current_pos.get_px(), current_pos.get_py() - speed));
                    set_angle(3 * M_PI / 2);
                } else {
                    set_position_voiture(Position(current_pos.get_px(), current_pos.get_py() + speed));
                    set_angle(M_PI / 2);
                }
            } else {
                set_orientation(HORIZONTAL);
                if (initial_direction == 'E') {
                    set_position_voiture(Position(current_pos.get_px() + speed, 350));
                    set_angle(0);
                } else {
                    set_position_voiture(Position(current_pos.get_px() - speed, 350));
                    set_angle(M_PI);
                }
            }
        }
        return;
    }

    // État : approche du rond-point
    if (get_state() == APPROACHING_ROUNDABOUT) {
        float distance_to_center = sqrt(pow(current_pos.get_px() - centerx, 2) + pow(current_pos.get_py() - centery, 2));
        if (distance_to_center <= radius + 2) {
            set_state(CIRCULATING_IN_ROUNDABOUT);
        } else {
            float targetx = centerx + radius * cos(round_about_angle);
            float targety = centery + radius * sin(round_about_angle);
            float deltax = targetx - current_pos.get_px();
            float deltay = targety - current_pos.get_py();
            float distance = sqrt(deltax * deltax + deltay * deltay);
            float speed = 1.0f;
            float deplacementx = (deltax / distance) * speed;
            float deplacementy = (deltay / distance) * speed;
            set_position_voiture(Position(current_pos.get_px() + deplacementx, current_pos.get_py() + deplacementy));
            set_angle(atan2(deltay, deltax));
        }
        return;
    }

    // État : circulation dans le rond-point
    if (get_state() == CIRCULATING_IN_ROUNDABOUT) {
        const float angular_speed = 0.02f;

        // Mise à jour de la position dans le rond-point
        round_about_angle -= angular_speed; 
        if (round_about_angle < 0) round_about_angle += 2 * M_PI;

        float x = centerx + radius * cos(round_about_angle);
        float y = centery + radius * sin(round_about_angle);
        set_position_voiture(Position(x, y));
        set_angle(round_about_angle + M_PI / 2);

        // Si aucun parking cible n'est défini, en choisir un nouveau
        if (!target_parking) {
            for (auto& p : parkings) {
                if (p.get_nb_place_libre() > 0) {
                    set_target_parking(&p);
                    break;
                }
            }
        }

        // Définition de l'angle de sortie selon la destination
        if (target_parking) {
            Position entrance = target_parking->get_entrance();
            if (entrance.get_py() < 350) {
                exit_angle = 3 * M_PI / 2; 
            } else {
                exit_angle = M_PI / 2; 
            }
        } else {
            exit_angle = initial_direction == 'E' ? 0 : (initial_direction == 'W' ? M_PI : (initial_direction == 'S' ? M_PI / 2 : 3 * M_PI / 2));
        }

        // Vérification si la voiture doit tenter une négociation
        if (target_parking && std::abs(round_about_angle - exit_angle) < angular_speed) {
            if (target_parking->get_nb_place_libre() > 0) {
                if (negocier_avec_parking(target_parking, parkings, places)) {
                    // Négociation réussie : aller vers l'entrée du parking
                    set_state(MOVING_TO_ENTRANCE);
                    float exitx = centerx + radius * cos(exit_angle);
                    float exity = centery + radius * sin(exit_angle);
                    set_position_voiture(Position(exitx, exity));
                    if (exit_angle == 3 * M_PI / 2 || exit_angle == M_PI / 2) {
                        set_orientation(VERTICAL);
                        set_angle(exit_angle == 3 * M_PI / 2 ? 3 * M_PI / 2 : M_PI / 2);
                    } else {
                        set_orientation(HORIZONTAL);
                        set_angle(exit_angle == 0 ? 0 : M_PI);
                    }
                } else {
                    // Négociation échouée : choisir un nouveau parking et continuer à rouler
                    Parking* previous_parking = target_parking;
                    set_target_parking(nullptr);
                    for (auto& p : parkings) {
                        if (p.get_nb_place_libre() > 0 && &p != previous_parking) {
                            set_target_parking(&p);
                            break;
                        }
                    }
                    // Si aucun parking n'est disponible, quitter
                    if (!target_parking) {
                        set_state(LEAVING);
                        float exitx = centerx + radius * cos(exit_angle);
                        float exity = centery + radius * sin(exit_angle);
                        set_position_voiture(Position(exitx, exity));
                        if (exit_angle == 3 * M_PI / 2 || exit_angle == M_PI / 2) {
                            set_orientation(VERTICAL);
                            set_angle(exit_angle == 3 * M_PI / 2 ? 3 * M_PI / 2 : M_PI / 2);
                        } else {
                            set_orientation(HORIZONTAL);
                            set_angle(exit_angle == 0 ? 0 : M_PI);
                        }
                    }
                    // Rester dans CIRCULATING_IN_ROUNDABOUT si un nouveau parking est trouvé
                }
            } else {
                // Aucun place libre dans le parking cible : choisir un nouveau parking
                Parking* previous_parking = target_parking;
                set_target_parking(nullptr);
                for (auto& p : parkings) {
                    if (p.get_nb_place_libre() > 0 && &p != previous_parking) {
                        set_target_parking(&p);
                        break;
                    }
                }
                // Si aucun parking n'est disponible, quitter
                if (!target_parking) {
                    set_state(LEAVING);
                    float exitx = centerx + radius * cos(exit_angle);
                    float exity = centery + radius * sin(exit_angle);
                    set_position_voiture(Position(exitx, exity));
                    if (exit_angle == 3 * M_PI / 2 || exit_angle == M_PI / 2) {
                        set_orientation(VERTICAL);
                        set_angle(exit_angle == 3 * M_PI / 2 ? 3 * M_PI / 2 : M_PI / 2);
                    } else {
                        set_orientation(HORIZONTAL);
                        set_angle(exit_angle == 0 ? 0 : M_PI);
                    }
                }
            }
        }
        return;
    }

    // État : déplacement vers l'entrée du parking
    if (get_state() == MOVING_TO_ENTRANCE) {
        Position entrance_pos = target_parking->get_entrance();
        float deltax = entrance_pos.get_px() - current_pos.get_px();
        float deltay = entrance_pos.get_py() - current_pos.get_py();
        float distance = std::sqrt(deltax * deltax + deltay * deltay);

        if (distance > 1) {
            float speed = 1.0f;
            float deplacementx = (deltax / distance) * speed;
            float deplacementy = (deltay / distance) * speed;
            if (std::abs(deltax) > std::abs(deltay)) {
                set_orientation(HORIZONTAL);
            } else {
                set_orientation(VERTICAL);
            }
            set_position_voiture(Position(current_pos.get_px() + deplacementx, current_pos.get_py() + deplacementy));
            set_angle(atan2(deltay, deltax));
        } else {
            set_position_voiture(entrance_pos);
            // Vérification du solde pour payer le parking
            if (conducteur_voiture.solde >= target_parking->get_prix()) {
                payer(*target_parking);
                cout << "Voiture paye " << target_parking->get_prix() << ". Solde restant: " << conducteur_voiture.solde << endl;
                set_state(MOVING_TO_SPOT);
                movement_step = 0;
            } else {
                cout << "Solde insuffisant. La voiture quitte." << endl;
                set_state(LEAVING);
            }
        }
        return;
    }

    // État : déplacement vers une place de parking
    if (get_state() == MOVING_TO_SPOT) {
        if (!target_place) {
            // Recherche d'une place disponible dans le parking
            std::vector<Place*> available_places;
            for (auto& place : places) {
                if (place.dispo &&
                    place.pos_place.get_px() >= target_parking->get_position().get_px() &&
                    place.pos_place.get_px() <= target_parking->get_position().get_px() + target_parking->get_dimx() &&
                    place.pos_place.get_py() >= target_parking->get_position().get_py() &&
                    place.pos_place.get_py() <= target_parking->get_position().get_py() + target_parking->get_dimy()) {
                    available_places.push_back(&place);
                }
            }
            if (!available_places.empty()) {
                int random_index = rand() % available_places.size();
                set_target_place(available_places[random_index]);
            } else {
                set_state(LEAVING);
            }
        }

        if (target_place) {
            // Étape 0 : déplacement vertical vers la route interne la plus proche
            if (movement_step == 0) {
                float targety = find_nearest_roady(target_place->pos_place.get_py(), target_parking);
                if (std::abs(current_pos.get_py() - targety) > 1) {
                    set_orientation(VERTICAL);
                    float deltay = targety - current_pos.get_py();
                    float deplacementy = (deltay > 0 ? 1 : -1) * 1.0f;
                    set_position_voiture(Position(current_pos.get_px(), current_pos.get_py() + deplacementy));
                    set_angle(deltay > 0 ? M_PI / 2 : 3 * M_PI / 2);
                } else {
                    movement_step = 1;
                }
            // Étape 1 : déplacement horizontal vers la position x de la place
            } else if (movement_step == 1) {
                float targetx = target_place->pos_place.get_px();
                if (std::abs(current_pos.get_px() - targetx) > 1) {
                    set_orientation(HORIZONTAL);
                    float deltax = targetx - current_pos.get_px();
                    float deplacementx = (deltax > 0 ? 1 : -1) * 1.0f;
                    set_position_voiture(Position(current_pos.get_px() + deplacementx, current_pos.get_py()));
                    set_angle(deltax > 0 ? 0 : M_PI);
                } else {
                    movement_step = 2;
                }
            // Étape 2 : déplacement vertical vers la position y de la place
            } else if (movement_step == 2) {
                float targety = target_place->pos_place.get_py();
                if (std::abs(current_pos.get_py() - targety) > 1) {
                    set_orientation(VERTICAL);
                    float deltay = targety - current_pos.get_py();
                    float deplacementy = (deltay > 0 ? 1 : -1) * 1.0f;
                    set_position_voiture(Position(current_pos.get_px(), current_pos.get_py() + deplacementy));
                    set_angle(deltay > 0 ? M_PI / 2 : 3 * M_PI / 2);
                } else {
                    if (target_place->dispo) {
                        // Stationnement sur la place
                        set_position_voiture(target_place->pos_place);
                        target_place->dispo = false;
                        target_parking->set_nb_place_libre(target_parking->get_nb_place_libre() - 1);
                        set_state(PARKED);
                        set_orientation(HORIZONTAL);
                        set_angle(0);
                        reset_parked_timer();
                    } else {
                        // Recherche d'une nouvelle place si la place cible est occupée
                        target_place = nullptr;
                        bool found_new_place = false;
                        for (auto& place : places) {
                            if (place.dispo &&
                                place.pos_place.get_px() >= target_parking->get_position().get_px() &&
                                place.pos_place.get_px() <= target_parking->get_position().get_px() + target_parking->get_dimx() &&
                                place.pos_place.get_py() >= target_parking->get_position().get_py() &&
                                place.pos_place.get_py() <= target_parking->get_position().get_py() + target_parking->get_dimy()) {
                                set_target_place(&place);
                                movement_step = 0;
                                found_new_place = true;
                                break;
                            }
                        }
                        if (!found_new_place) {
                            set_state(LEAVING);
                        }
                    }
                }
            }
        } else {
            set_state(LEAVING);
        }
        return;
    }

    // État : voiture garée
    if (get_state() == PARKED) {
        increment_parked_timer();
        // Vérification si la voiture doit quitter le parking
        if (get_parked_timer() >= rand() % 200001) {
            quitter_parking(*target_parking, *target_place);
            set_state(LEAVING);
        }
        return;
    }

    // État : départ du parking ou de la simulation
    if (get_state() == LEAVING) {
        Position target_pos;
        if (target_parking) {
            // Déplacement vers la sortie du parking
            target_pos = target_parking->get_exit();
            float deltax = target_pos.get_px() - current_pos.get_px();
            float deltay = target_pos.get_py() - current_pos.get_py();
            float distance = std::sqrt(deltax * deltax + deltay * deltay);

            if (distance > 1) {
                float speed = 1.0f;
                float deplacementx = (deltax / distance) * speed;
                float deplacementy = (deltay / distance) * speed;
                if (std::abs(deltax) > std::abs(deltay)) {
                    set_orientation(HORIZONTAL);
                } else {
                    set_orientation(VERTICAL);
                }
                set_position_voiture(Position(current_pos.get_px() + deplacementx, current_pos.get_py() + deplacementy));
                set_angle(atan2(deltay, deltax));
                return;
            } else {
                set_position_voiture(target_pos);
                target_parking = nullptr; 
            }
        }

        // Définition de la position cible selon la direction initiale
        switch (initial_direction) {
            case 'E': target_pos = Position(900, 350); break;
            case 'W': target_pos = Position(0, 350); break;
            case 'S': target_pos = Position(450, 700); break;
            case 'N': target_pos = Position(450, 0); break;
            default: target_pos = Position(900, 350); break;
        }

        float deltax = target_pos.get_px() - current_pos.get_px();
        float deltay = target_pos.get_py() - current_pos.get_py();
        float distance = std::sqrt(deltax * deltax + deltay * deltay);

        if (distance > 1) {
            float speed = 1.0f;
            float deplacementx = (deltax / distance) * speed;
            float deplacementy = (deltay / distance) * speed;
            if (std::abs(deltax) > std::abs(deltay)) {
                set_orientation(HORIZONTAL);
            } else {
                set_orientation(VERTICAL);
            }
            set_position_voiture(Position(current_pos.get_px() + deplacementx, current_pos.get_py() + deplacementy));
            set_angle(atan2(deltay, deltax));
        } else {
            set_position_voiture(target_pos);
            // Recherche d'un nouveau parking disponible
            Parking* new_parking = nullptr;
            for (auto& p : parkings) {
                if (p.get_nb_place_libre() > 0) {
                    new_parking = &p;
                    break;
                }
            }
            if (new_parking && negocier_avec_parking(new_parking, parkings, places)) {
                set_target_parking(new_parking);
                set_state(MOVING_TO_ROAD);
            }
        }
        return;
    }
}

// Fonction pour effectuer le paiement du parking
void Voiture::payer(Parking &p) {
    if (conducteur_voiture.solde >= p.get_prix()) {
        conducteur_voiture.solde -= p.get_prix();
    }
}

// Getters et setters pour les attributs de la voiture
std::string Voiture::get_marque() const { 
    return marque; 
}
void Voiture::set_marque(std::string m) { 
    marque = m; 
}
std::string Voiture::get_modele() const { 
    return modele; 
}
void Voiture::set_modele(std::string mdl) { 
    modele = mdl; 
}
Position Voiture::get_position_voiture() const { 
    return position_voiture; 
}
void Voiture::set_position_voiture(Position pv) {
    position_voiture.set_px(pv.get_px());
    position_voiture.set_py(pv.get_py());
}
unsigned int Voiture::get_vitesse() const { 
    return vitesse; 
}
void Voiture::set_vitesse(unsigned int v) {
    if (v >= 0) {
        vitesse = v;
    }
}
void Voiture::quitter_parking(Parking &pi, Place &pli) {
    // Libération de la place de parking
    if (!pli.dispo) {
        pli.dispo = true;
        pi.set_nb_place_libre(pi.get_nb_place_libre() + 1);
        set_vitesse(50);
        cout << "Voiture quitte le parking." << endl;
    }
}
void Voiture::set_target_parking(Parking* p) { 
    target_parking = p; 
}
Parking* Voiture::get_target_parking() const { 
    return target_parking; 
}
sf::Color Voiture::get_color() const {
    return color; 
}
VoitureState Voiture::get_state() const { 
    return state;
}
void Voiture::set_state(VoitureState s) { 
    state = s;
}
void Voiture::set_target_place(Place* p) { 
    target_place = p; 
}
int Voiture::get_parked_timer() const {
    return parked_timer; 
}
void Voiture::increment_parked_timer() { 
    parked_timer++; 
}
void Voiture::reset_parked_timer() { 
    parked_timer = 0; 
}
std::string Voiture::get_nom() const { 
    return conducteur_voiture.nom; 
}
std::string Voiture::get_prenom() const { 
    return conducteur_voiture.prenom; 
}
Orientation Voiture::get_orientation() const { 
    return orientation; 
}
void Voiture::set_orientation(Orientation o) {
    orientation = o; 
}
void Voiture::set_initial_direction(char dir) { 
    initial_direction = dir; 
}
char Voiture::get_initial_direction() const { 
    return initial_direction; 
}
float Voiture::get_angle() const { 
    return angle; 
}
void Voiture::set_angle(float a) { 
    angle = a; 
}
float Voiture::get_round_about_angle() const { 
    return round_about_angle; 
}
void Voiture::test_regression() {
    // Test du constructeur par défaut
    Voiture v1;
    assert(v1.get_marque() != "");
    assert(v1.get_modele() != "");
    assert(v1.get_nom() != "");
    assert(v1.get_prenom() != "");
    assert(v1.get_position_voiture().get_px() == 0);
    assert(v1.get_position_voiture().get_py() == 0);
    assert(v1.get_vitesse() == 0);
    assert(v1.get_state() == MOVING_TO_ROAD);
    assert(v1.get_target_parking() == nullptr);
    assert(v1.get_parked_timer() == 0);

    // Test des setters et getters
    v1.set_marque("Toyota");
    v1.set_modele("Corolla");
    v1.set_vitesse(60);
    v1.set_position_voiture(Position(100, 200));
    v1.set_state(PARKED);
    v1.set_initial_direction('N');
    v1.set_angle(1.57f);

    assert(v1.get_marque() == "Toyota");
    assert(v1.get_modele() == "Corolla");
    assert(v1.get_vitesse() == 60);
    assert(v1.get_position_voiture().get_px() == 100);
    assert(v1.get_position_voiture().get_py() == 200);
    assert(v1.get_state() == PARKED);
    assert(v1.get_initial_direction() == 'N');
    assert(v1.get_angle() == 1.57f);
}