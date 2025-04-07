#include <iostream>
#include <time.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <vector>
#include <cmath>
#include <fstream>
using namespace std;
#include "Voiture.h"
#include "Parking.h"
#include "Position.h"
#include "Route.h"
#include "Place.h"

void logNegociation(const Voiture& voiture, const Parking* parking, float prixInitial, float prixFinal, bool succes) {
    std::ofstream logFile("data/negociation_log.txt", std::ios::app);
    if (logFile.is_open()) {
        logFile << "Voiture: " << voiture.get_marque() << " " << voiture.get_modele() << "\n";
        logFile << "Conducteur: " << voiture.get_nom() << " " << voiture.get_prenom() << "\n";
        logFile << "Parking: (" << parking->get_Position().get_pX() << ", " << parking->get_Position().get_pY() << ")\n";
        logFile << "Prix initial: " << prixInitial << "\n";
        logFile << "Prix après négociation: " << prixFinal << "\n";
        logFile << "Négociation réussie: " << (succes ? "Oui" : "Non") << "\n";
        logFile << "------------------------\n";
        logFile.close();
    } else {
        std::cerr << "Erreur : Impossible d'ouvrir le fichier negociation_log.txt" << std::endl;
    }
}

bool Voiture::negocierAvecParking(Parking* parking, std::vector<Parking>& parkings, std::vector<Place>& places) {
    bool succes;
    float prixInitial = parking->get_Prix();
    float prixFinal = prixInitial;
    
    if (!parking) {
        succes = false;
    } else {
        float prixParking = parking->get_Prix();
        if (conducteur_voiture.prix_max_reservation >= prixParking) {
            cout << "Voiture accepte le prix de " << prixParking << " pour le parking." << endl;
            succes = true;
        } else {
            cout << "Voiture trouve le prix de " << prixParking << " trop élevé (max: " << conducteur_voiture.prix_max_reservation << ")." << endl;
            float nouveauPrix = prixParking * 0.9;
            if (conducteur_voiture.prix_max_reservation >= nouveauPrix) {
                parking->set_Prix(nouveauPrix);
                cout << "Négociation réussie ! Le parking réduit son prix à " << nouveauPrix << "." << endl;
                succes = true;
                prixFinal = nouveauPrix;
            } else {
                cout << "Négociation échouée. Recherche d'un autre parking..." << endl;
                Parking* nearestParking = nullptr;
                float minDistance = std::numeric_limits<float>::max();
                Position currentPos = get_position_voiture();
                for (auto& p : parkings) {
                    if (&p == parking) continue;
                    bool hasFreeSpot = false;
                    for (auto& place : places) {
                        if (place.dispo && 
                            place.pos_place.get_pX() >= p.get_Position().get_pX() &&
                            place.pos_place.get_pX() <= p.get_Position().get_pX() + p.get_dimX() &&
                            place.pos_place.get_pY() >= p.get_Position().get_pY() &&
                            place.pos_place.get_pY() <= p.get_Position().get_pY() + p.get_dimY()) {
                            hasFreeSpot = true;
                            break;
                        }
                    }
                    if (hasFreeSpot && p.get_Prix() <= conducteur_voiture.prix_max_reservation) {
                        float deltaX = p.get_entrance().get_pX() - currentPos.get_pX();
                        float deltaY = p.get_entrance().get_pY() - currentPos.get_pY();
                        float distance = std::sqrt(deltaX * deltaX + deltaY * deltaY);
                        if (distance < minDistance) {
                            minDistance = distance;
                            nearestParking = &p;
                        }
                    }
                }
                if (nearestParking) {
                    set_targetParking(nearestParking);
                    cout << "Voiture choisit un autre parking avec un prix de " << nearestParking->get_Prix() << "." << endl;
                    succes = true;
                    prixFinal = nearestParking->get_Prix();
                } else {
                    cout << "Aucun parking abordable trouvé. La voiture abandonne." << endl;
                    succes = false;
                }
            }
        }
    }
    
    logNegociation(*this, succes ? targetParking : parking, prixInitial, prixFinal, succes);
    return succes;
}

void Voiture::deplacerVoiture(const Route& route, std::vector<Parking>& parkings, std::vector<Place>& places) {
    srand((unsigned int)time(NULL));
    Position currentPos = get_position_voiture();

    if (get_state() == MOVING_TO_ROAD) {
        // Move to the main horizontal road (y = 350)
        if (currentPos.get_pY() != 350) {
            set_orientation(VERTICAL);
            if (currentPos.get_pY() < 350) {
                set_position_voiture(Position(currentPos.get_pX(), currentPos.get_pY() + 2));
            } else {
                set_position_voiture(Position(currentPos.get_pX(), currentPos.get_pY() - 2));
            }
            return;
        }
        set_orientation(HORIZONTAL);
        // Move along the horizontal road towards x = 450 (intersection)
        if (currentPos.get_pX() < 450) {
            set_position_voiture(Position(currentPos.get_pX() + 2, 350));
        } else if (currentPos.get_pX() > 450) {
            set_position_voiture(Position(currentPos.get_pX() - 2, 350));
        }

        // Check if the car has reached the intersection (x = 450, y = 350)
        if (std::abs(currentPos.get_pX() - 450) <= 2) { // Allow a small tolerance
            if (targetParking && targetParking->get_NbPlaceLibre() > 0) {
                if (negocierAvecParking(targetParking, parkings, places)) {
                    set_state(MOVING_TO_ENTRANCE);
                } else {
                    set_state(LEAVING);
                }
            } else {
                // If no parking is assigned or no spots are available, find a new parking
                Parking* nearestParking = nullptr;
                float minDistance = std::numeric_limits<float>::max();
                for (auto& parking : parkings) {
                    bool hasFreeSpot = false;
                    for (auto& place : places) {
                        if (place.dispo && 
                            place.pos_place.get_pX() >= parking.get_Position().get_pX() &&
                            place.pos_place.get_pX() <= parking.get_Position().get_pX() + parking.get_dimX() &&
                            place.pos_place.get_pY() >= parking.get_Position().get_pY() &&
                            place.pos_place.get_pY() <= parking.get_Position().get_pY() + parking.get_dimY()) {
                            hasFreeSpot = true;
                            break;
                        }
                    }
                    if (hasFreeSpot) {
                        float deltaX = parking.get_entrance().get_pX() - currentPos.get_pX();
                        float deltaY = parking.get_entrance().get_pY() - currentPos.get_pY();
                        float distance = std::sqrt(deltaX * deltaX + deltaY * deltaY);
                        if (distance < minDistance) {
                            minDistance = distance;
                            nearestParking = &parking;
                        }
                    }
                }
                if (nearestParking) {
                    set_targetParking(nearestParking);
                    if (negocierAvecParking(targetParking, parkings, places)) {
                        set_state(MOVING_TO_ENTRANCE);
                    } else {
                        set_state(LEAVING);
                    }
                } else {
                    set_state(LEAVING); // No available parking, leave immediately
                }
            }
        }
        return;
    }

    if (get_state() == MOVING_TO_ENTRANCE) {
        Position entrancePos = targetParking->get_entrance();
        float deltaX = entrancePos.get_pX() - currentPos.get_pX();
        float deltaY = entrancePos.get_pY() - currentPos.get_pY();
        float distance = std::sqrt(deltaX * deltaX + deltaY * deltaY);

        if (distance > 1) {
            float speed = 2.0f; // Increase speed for smoother movement
            float deplacement_x = (deltaX / distance) * speed;
            float deplacement_y = (deltaY / distance) * speed;
            if (std::abs(deltaX) > std::abs(deltaY)) {
                set_orientation(HORIZONTAL);
            } else {
                set_orientation(VERTICAL);
            }
            Position newPos(currentPos.get_pX() + deplacement_x, currentPos.get_pY() + deplacement_y);
            set_position_voiture(newPos);
        } else {
            set_position_voiture(entrancePos);
            if (conducteur_voiture.solde >= targetParking->get_Prix()) {
                payer(*targetParking);
                cout << "Voiture paye " << targetParking->get_Prix() << ". Solde restant: " << conducteur_voiture.solde << endl;
                set_state(MOVING_TO_SPOT);
            } else {
                cout << "Solde insuffisant. La voiture quitte." << endl;
                set_state(LEAVING);
            }
        }
        return;
    }

    if (get_state() == MOVING_TO_SPOT) {
        for (auto& place : places) {
            if (place.dispo &&
                place.pos_place.get_pX() >= targetParking->get_Position().get_pX() &&
                place.pos_place.get_pX() <= targetParking->get_Position().get_pX() + targetParking->get_dimX() &&
                place.pos_place.get_pY() >= targetParking->get_Position().get_pY() &&
                place.pos_place.get_pY() <= targetParking->get_Position().get_pY() + targetParking->get_dimY()) {
                set_targetPlace(&place);
                break;
            }
        }

        if (targetPlace) {
            float deltaX = targetPlace->pos_place.get_pX() - currentPos.get_pX();
            float deltaY = targetPlace->pos_place.get_pY() - currentPos.get_pY();
            float distance = std::sqrt(deltaX * deltaX + deltaY * deltaY);

            if (distance > 1) {
                float speed = 2.0f;
                float deplacement_x = (deltaX / distance) * speed;
                float deplacement_y = (deltaY / distance) * speed;
                if (std::abs(deltaX) > std::abs(deltaY)) {
                    set_orientation(HORIZONTAL);
                } else {
                    set_orientation(VERTICAL);
                }
                Position newPos(currentPos.get_pX() + deplacement_x, currentPos.get_pY() + deplacement_y);
                set_position_voiture(newPos);
            } else {
                set_position_voiture(targetPlace->pos_place);
                targetPlace->dispo = false;
                targetParking->set_NbPlaceLibre(targetParking->get_NbPlaceLibre() - 1);
                set_state(PARKED);
                reset_parkedTimer();
            }
        } else {
            // No available spot found, leave the parking
            set_state(LEAVING);
        }
        return;
    }

    if (get_state() == PARKED) {
        increment_parkedTimer();
        if (get_parkedTimer() >= rand() % 200001) {
            quitterParking(*targetParking, *targetPlace);
            set_state(LEAVING);
        }
        return;
    }

    if (get_state() == LEAVING) {
        Position exitPos;
        // Determine exit position based on initial spawn point or closest edge
        if (currentPos.get_pX() < 450) {
            exitPos = Position(0, 350); // Exit to the left
        } else {
            exitPos = Position(900, 350); // Exit to the right
        }

        float deltaX = exitPos.get_pX() - currentPos.get_pX();
        float deltaY = exitPos.get_pY() - currentPos.get_pY();
        float distance = std::sqrt(deltaX * deltaX + deltaY * deltaY);

        if (distance > 1) {
            float speed = 2.0f;
            float deplacement_x = (deltaX / distance) * speed;
            float deplacement_y = (deltaY / distance) * speed;
            if (std::abs(deltaX) > std::abs(deltaY)) {
                set_orientation(HORIZONTAL);
            } else {
                set_orientation(VERTICAL);
            }
            Position newPos(currentPos.get_pX() + deplacement_x, currentPos.get_pY() + deplacement_y);
            set_position_voiture(newPos);
        } else {
            set_position_voiture(exitPos);
            // The car will be removed in main.cpp when it reaches the exit
        }
        return;
    }
}

Voiture::Voiture() {
    // Liste de noms et prénoms pour simuler des conducteurs
    static const std::string noms[] = {"Martin", "Nguyen", "Smith", "Dubois", "Garcia", "Khan", "Tanaka", "Haddad", "Rossi", "Singh", "Müller", "Lopez", "Kim", "Ivanov", "Ahmed", "Lefevre", "Chen", "Silva", "Popescu", "Andersson", "Zhang", "Yilmaz", "Costa", "Morin", "Patel", "Gonzalez", "Schneider", "Osei", "Takahashi", "Hussein", "Williams", "Nakamura", "Cissé", "Fernandez", "Ali", "Leblanc", "Bianchi", "Nowak", "Diallo", "Jansen", "Rodriguez", "Meunier", "Bakr", "Öztürk", "Carvalho", "Santos", "Duarte", "Hamad", "Mohammed", "Dupont", "Lee", "Rahimi", "Morales", "Petrov", "Ait", "Gao", "Castro", "Mkandawire", "Kowalski", "Fischer", "Ribeiro", "Ndiaye", "Tan", "Berg"};
    static const std::string prenoms[] = {"Noah", "Olivia", "Ethan", "Ava", "Lucas", "Isabella", "Mia", "Sophia", "Amir", "Fatima", "Hugo", "Chloe", "Mohamed", "Lea", "Yuki", "Aya", "Aria", "Zoe", "Kenji", "Lina", "Tariq", "Sasha", "Inaya", "Mateo", "Giulia", "Ivan", "Aisha", "Ravi", "Sofia", "Nina", "Omar", "Naomi", "Leo", "Elsa", "Abel", "Sara", "Ibrahim", "Camila", "Amara", "Kai", "Yara", "Soren", "Anya", "Malik", "Maya", "Kilian", "Lucia", "Adil", "Jade", "Jin", "Noor", "Rania", "Alex", "Hana", "Milo", "Nour", "Owen", "Liya", "Rami", "Tao", "Amin", "Selma", "Elio", "Imane"};
    conducteur_voiture.nom = noms[rand() % 64];
    conducteur_voiture.prenom = prenoms[rand() % 64];
    conducteur_voiture.prix_max_reservation = rand() % 50 + 10; // Par exemple, entre 10 et 60
    conducteur_voiture.solde = 100.0f; // Solde initial
    vitesse = 0;
    static const std::string marques_voitures [] = {"Abarth", "Acura", "Alfa Romeo", "Alpine", "Aston Martin", "Audi", "Bentley", "BMW", "Bugatti", "Buick", "Cadillac", "Chevrolet", "Chrysler", "Citroën", "Cupra", "Dacia", "Daewoo", "Daihatsu", "Dodge", "DS Automobiles", "Ferrari", "Fiat", "Ford", "Genesis", "GMC", "Honda", "Hyundai", "Infiniti", "Isuzu", "Jaguar", "Jeep", "Kia", "Lamborghini", "Lancia", "Land Rover", "Lexus", "Lincoln", "Lotus", "Maserati", "Mazda", "McLaren", "Mercedes-Benz", "MG", "Mini", "Mitsubishi", "Nissan", "Opel", "Peugeot", "Polestar", "Porsche", "RAM", "Renault", "Rolls-Royce", "Saab", "Seat", "Škoda", "Smart", "SsangYong", "Subaru", "Suzuki", "Tesla", "Toyota", "Volkswagen", "Volvo"};

    marque = marques_voitures[rand() % 64];
    static const std::string modeles_voitures [] = {"1962", "1963", "1964", "1965", "1966", "1967", "1968", "1969", "1970", "1971", "1972", "1973", "1974", "1975", "1976", "1977", "1978", "1979", "1980", "1981", "1982", "1983", "1984", "1985", "1986", "1987", "1988", "1989", "1990", "1991", "1992", "1993", "1994", "1995", "1996", "1997", "1998", "1999", "2000", "2001", "2002", "2003", "2004", "2005", "2006", "2007", "2008", "2009", "2010", "2011", "2012", "2013", "2014", "2015", "2016", "2017", "2018", "2019", "2020", "2021", "2022", "2023", "2024", "2025"};
    modele = modeles_voitures[rand()% 64];
    state = MOVING_TO_ROAD;
    targetParking = nullptr;
    targetPlace = nullptr;
    parkedTimer = 0;
    static sf::Color colors[] = {sf::Color::Red, sf::Color::Blue, sf::Color::Yellow, sf::Color::Green};
    int colorIndex = rand() % 4;
    color = colors[colorIndex];
    orientation = HORIZONTAL; // Default to horizontal
}

Voiture::~Voiture() {
    conducteur_voiture.nom = "";
    conducteur_voiture.prenom = "";
    conducteur_voiture.prix_max_reservation = 0;
    conducteur_voiture.solde = 0.0;
    vitesse = 0;
    marque = "";
    modele = "";
}

void Voiture::payer(Parking &p) {
    if (conducteur_voiture.solde >= p.get_Prix()) {
        conducteur_voiture.solde -= p.get_Prix();
    }
}

string Voiture::get_marque() const {
    return marque;
}

void Voiture::set_marque(string m) {
    marque = m;
}

string Voiture::get_modele() const {
    return modele;
}

void Voiture::set_modele(string mdl) {
    modele = mdl;
}

Position Voiture::get_position_voiture() const {
    return position_voiture;
}

void Voiture::set_position_voiture(Position pv) {
    position_voiture.set_pX(pv.get_pX());
    position_voiture.set_pY(pv.get_pY());
}

unsigned int Voiture::get_vitesse() const {
    return vitesse;
}

void Voiture::set_vitesse(unsigned int v) {
    if (v >= 0) {
        vitesse = v;
    }
}

void Voiture::quitterParking(Parking &pi, Place &pli) {
    if (!pli.dispo) {
        pli.dispo = true;
        pi.set_NbPlaceLibre(pi.get_NbPlaceLibre() + 1);
        set_vitesse(50);
        cout << "Voiture quitte le parking." << endl;
    }
}

void Voiture::set_targetParking(Parking* p) {
    targetParking = p;
}

Parking* Voiture::get_targetParking() const {
    return targetParking;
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

void Voiture::set_targetPlace(Place* p) {
    targetPlace = p;
}

int Voiture::get_parkedTimer() const {
    return parkedTimer;
}

void Voiture::increment_parkedTimer() {
    parkedTimer++;
}

void Voiture::reset_parkedTimer() {
    parkedTimer = 0;
}

string Voiture::get_nom() const {
    return conducteur_voiture.nom;
}

string Voiture::get_prenom() const {
    return conducteur_voiture.prenom;
}

Orientation Voiture::get_orientation() const {
    return orientation;
}

void Voiture::set_orientation(Orientation o) {
    orientation = o;
}
