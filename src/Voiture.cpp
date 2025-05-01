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
                cout << "Négociation échouée. La voiture continuera à chercher un parking." << endl;
                succes = false;
            }
        }
    }
    
    logNegociation(*this, parking, prixInitial, prixFinal, succes);
    return succes;
}

float Voiture::findNearestRoadY(float placeY, Parking* parking) {
    float minDistance = std::numeric_limits<float>::max();
    float nearestY = parking->get_internalRoads()[0].route.get_pY() + parking->get_internalRoads()[0].largeur / 2;
    for (const auto& road : parking->get_internalRoads()) {
        float roadY = road.route.get_pY() + road.largeur / 2;
        float distance = std::abs(placeY - roadY);
        if (distance < minDistance) {
            minDistance = distance;
            nearestY = roadY;
        }
    }
    return nearestY;
}

void Voiture::deplacerVoiture(const Route& route, std::vector<Parking>& parkings, std::vector<Place>& places, std::vector<Voiture>& voitures) {
    srand((unsigned int)time(NULL));
    Position currentPos = get_position_voiture();
    const float centerX = 450;
    const float centerY = 350;
    const float radius = 40;
    const float approachDistance = 60;

    // Traffic Rule: Priority to the right in the roundabout
    // Cars in the roundabout have priority; approaching cars must yield
    bool canEnterRoundabout = true;
    for (auto& otherCar : voitures) {
        if (&otherCar != this && otherCar.get_state() == CIRCULATING_IN_ROUNDABOUT) {
            float otherAngle = otherCar.get_roundaboutAngle();
            float angleDiff = fmod(otherAngle - roundaboutAngle + 2 * M_PI, 2 * M_PI);
            if (angleDiff < M_PI / 2 && angleDiff > 0) { // Car approaching from the right
                canEnterRoundabout = false;
                break;
            }
        }
    }

    if (get_state() == MOVING_TO_ROAD) {
        float distanceToCenter = sqrt(pow(currentPos.get_pX() - centerX, 2) + pow(currentPos.get_pY() - centerY, 2));
        if (distanceToCenter <= approachDistance) {
            if (canEnterRoundabout) {
                set_state(APPROACHING_ROUNDABOUT);
                switch (initialDirection) {
                    case 'E': roundaboutAngle = M_PI; break;
                    case 'W': roundaboutAngle = 0; break;
                    case 'S': roundaboutAngle = 3 * M_PI / 2; break;
                    case 'N': roundaboutAngle = M_PI / 2; break;
                }
            } else {
                // Yield: Slow down
                set_vitesse(get_vitesse() * 0.5);
            }
        } else {
            float speed = 1.0f;
            if (initialDirection == 'N' || initialDirection == 'S') {
                set_orientation(VERTICAL);
                if (initialDirection == 'N') {
                    set_position_voiture(Position(currentPos.get_pX(), currentPos.get_pY() - speed));
                    set_angle(3 * M_PI / 2);
                } else {
                    set_position_voiture(Position(currentPos.get_pX(), currentPos.get_pY() + speed));
                    set_angle(M_PI / 2);
                }
            } else {
                set_orientation(HORIZONTAL);
                if (initialDirection == 'E') {
                    set_position_voiture(Position(currentPos.get_pX() + speed, 350));
                    set_angle(0);
                } else {
                    set_position_voiture(Position(currentPos.get_pX() - speed, 350));
                    set_angle(M_PI);
                }
            }
        }
        return;
    }

    if (get_state() == APPROACHING_ROUNDABOUT) {
        float distanceToCenter = sqrt(pow(currentPos.get_pX() - centerX, 2) + pow(currentPos.get_pY() - centerY, 2));
        if (distanceToCenter <= radius + 2) {
            set_state(CIRCULATING_IN_ROUNDABOUT);
        } else {
            float targetX = centerX + radius * cos(roundaboutAngle);
            float targetY = centerY + radius * sin(roundaboutAngle);
            float deltaX = targetX - currentPos.get_pX();
            float deltaY = targetY - currentPos.get_pY();
            float distance = sqrt(deltaX * deltaX + deltaY * deltaY);
            float speed = 1.0f;
            float deplacement_x = (deltaX / distance) * speed;
            float deplacement_y = (deltaY / distance) * speed;
            set_position_voiture(Position(currentPos.get_pX() + deplacement_x, currentPos.get_pY() + deplacement_y));
            set_angle(atan2(deltaY, deltaX));
        }
        return;
    }

    if (get_state() == CIRCULATING_IN_ROUNDABOUT) {
        const float angularSpeed = 0.02f;

        roundaboutAngle -= angularSpeed; // Clockwise
        if (roundaboutAngle < 0) roundaboutAngle += 2 * M_PI;

        float x = centerX + radius * cos(roundaboutAngle);
        float y = centerY + radius * sin(roundaboutAngle);
        set_position_voiture(Position(x, y));
        set_angle(roundaboutAngle + M_PI / 2);

        if (targetParking) {
            Position entrance = targetParking->get_entrance();
            if (entrance.get_pY() < 350) {
                exitAngle = 3 * M_PI / 2; // Exit to top
            } else {
                exitAngle = M_PI / 2; // Exit to bottom
            }
        } else {
            exitAngle = initialDirection == 'E' ? 0 : (initialDirection == 'W' ? M_PI : (initialDirection == 'S' ? M_PI / 2 : 3 * M_PI / 2));
        }

        if (std::abs(roundaboutAngle - exitAngle) < angularSpeed) {
            if (targetParking && targetParking->get_NbPlaceLibre() > 0) {
                if (negocierAvecParking(targetParking, parkings, places)) {
                    set_state(MOVING_TO_ENTRANCE);
                    float exitX = centerX + radius * cos(exitAngle);
                    float exitY = centerY + radius * sin(exitAngle);
                    set_position_voiture(Position(exitX, exitY));
                    if (exitAngle == 3 * M_PI / 2 || exitAngle == M_PI / 2) {
                        set_orientation(VERTICAL);
                        set_angle(exitAngle == 3 * M_PI / 2 ? 3 * M_PI / 2 : M_PI / 2);
                    } else {
                        set_orientation(HORIZONTAL);
                        set_angle(exitAngle == 0 ? 0 : M_PI);
                    }
                } else {
                    // Negotiation failed, continue circling
                    set_targetParking(nullptr); // Clear target to keep circling
                }
            } else {
                set_state(LEAVING);
                float exitX = centerX + radius * cos(exitAngle);
                float exitY = centerY + radius * sin(exitAngle);
                set_position_voiture(Position(exitX, exitY));
                if (exitAngle == 3 * M_PI / 2 || exitAngle == M_PI / 2) {
                    set_orientation(VERTICAL);
                    set_angle(exitAngle == 3 * M_PI / 2 ? 3 * M_PI / 2 : M_PI / 2);
                } else {
                    set_orientation(HORIZONTAL);
                    set_angle(exitAngle == 0 ? 0 : M_PI);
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
            float speed = 1.0f;
            float deplacement_x = (deltaX / distance) * speed;
            float deplacement_y = (deltaY / distance) * speed;
            if (std::abs(deltaX) > std::abs(deltaY)) {
                set_orientation(HORIZONTAL);
            } else {
                set_orientation(VERTICAL);
            }
            set_position_voiture(Position(currentPos.get_pX() + deplacement_x, currentPos.get_pY() + deplacement_y));
            set_angle(atan2(deltaY, deltaX));
        } else {
            set_position_voiture(entrancePos);
            if (conducteur_voiture.solde >= targetParking->get_Prix()) {
                payer(*targetParking);
                cout << "Voiture paye " << targetParking->get_Prix() << ". Solde restant: " << conducteur_voiture.solde << endl;
                set_state(MOVING_TO_SPOT);
                movementStep = 0;
            } else {
                cout << "Solde insuffisant. La voiture quitte." << endl;
                set_state(LEAVING);
            }
        }
        return;
    }

    if (get_state() == MOVING_TO_SPOT) {
        if (!targetPlace) {
            std::vector<Place*> availablePlaces;
            for (auto& place : places) {
                if (place.dispo &&
                    place.pos_place.get_pX() >= targetParking->get_Position().get_pX() &&
                    place.pos_place.get_pX() <= targetParking->get_Position().get_pX() + targetParking->get_dimX() &&
                    place.pos_place.get_pY() >= targetParking->get_Position().get_pY() &&
                    place.pos_place.get_pY() <= targetParking->get_Position().get_pY() + targetParking->get_dimY()) {
                    availablePlaces.push_back(&place);
                }
            }
            if (!availablePlaces.empty()) {
                int randomIndex = rand() % availablePlaces.size();
                set_targetPlace(availablePlaces[randomIndex]);
            } else {
                set_state(LEAVING);
            }
        }

        if (targetPlace) {
            if (movementStep == 0) {
                float targetY = findNearestRoadY(targetPlace->pos_place.get_pY(), targetParking);
                if (std::abs(currentPos.get_pY() - targetY) > 1) {
                    set_orientation(VERTICAL);
                    float deltaY = targetY - currentPos.get_pY();
                    float deplacement_y = (deltaY > 0 ? 1 : -1) * 1.0f;
                    set_position_voiture(Position(currentPos.get_pX(), currentPos.get_pY() + deplacement_y));
                    set_angle(deltaY > 0 ? M_PI / 2 : 3 * M_PI / 2);
                } else {
                    movementStep = 1;
                }
            } else if (movementStep == 1) {
                float targetX = targetPlace->pos_place.get_pX();
                if (std::abs(currentPos.get_pX() - targetX) > 1) {
                    set_orientation(HORIZONTAL);
                    float deltaX = targetX - currentPos.get_pX();
                    float deplacement_x = (deltaX > 0 ? 1 : -1) * 1.0f;
                    set_position_voiture(Position(currentPos.get_pX() + deplacement_x, currentPos.get_pY()));
                    set_angle(deltaX > 0 ? 0 : M_PI);
                } else {
                    movementStep = 2;
                }
            } else if (movementStep == 2) {
                float targetY = targetPlace->pos_place.get_pY();
                if (std::abs(currentPos.get_pY() - targetY) > 1) {
                    set_orientation(VERTICAL);
                    float deltaY = targetY - currentPos.get_pY();
                    float deplacement_y = (deltaY > 0 ? 1 : -1) * 1.0f;
                    set_position_voiture(Position(currentPos.get_pX(), currentPos.get_pY() + deplacement_y));
                    set_angle(deltaY > 0 ? M_PI / 2 : 3 * M_PI / 2);
                } else {
                    if (targetPlace->dispo) {
                        set_position_voiture(targetPlace->pos_place);
                        targetPlace->dispo = false;
                        targetParking->set_NbPlaceLibre(targetParking->get_NbPlaceLibre() - 1);
                        set_state(PARKED);
                        set_orientation(HORIZONTAL);
                        set_angle(0);
                        reset_parkedTimer();
                    } else {
                        targetPlace = nullptr;
                        bool foundNewPlace = false;
                        for (auto& place : places) {
                            if (place.dispo &&
                                place.pos_place.get_pX() >= targetParking->get_Position().get_pX() &&
                                place.pos_place.get_pX() <= targetParking->get_Position().get_pX() + targetParking->get_dimX() &&
                                place.pos_place.get_pY() >= targetParking->get_Position().get_pY() &&
                                place.pos_place.get_pY() <= targetParking->get_Position().get_pY() + targetParking->get_dimY()) {
                                set_targetPlace(&place);
                                movementStep = 0;
                                foundNewPlace = true;
                                break;
                            }
                        }
                        if (!foundNewPlace) {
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

    if (get_state() == PARKED) {
        increment_parkedTimer();
        if (get_parkedTimer() >= rand() % 200001) {
            quitterParking(*targetParking, *targetPlace);
            set_state(LEAVING);
        }
        return;
    }

    if (get_state() == LEAVING) {
        Position targetPos;
        if (targetParking) {
            targetPos = targetParking->get_exit();
            float deltaX = targetPos.get_pX() - currentPos.get_pX();
            float deltaY = targetPos.get_pY() - currentPos.get_pY();
            float distance = std::sqrt(deltaX * deltaX + deltaY * deltaY);

            if (distance > 1) {
                float speed = 1.0f;
                float deplacement_x = (deltaX / distance) * speed;
                float deplacement_y = (deltaY / distance) * speed;
                if (std::abs(deltaX) > std::abs(deltaY)) {
                    set_orientation(HORIZONTAL);
                } else {
                    set_orientation(VERTICAL);
                }
                set_position_voiture(Position(currentPos.get_pX() + deplacement_x, currentPos.get_pY() + deplacement_y));
                set_angle(atan2(deltaY, deltaX));
                return;
            } else {
                set_position_voiture(targetPos);
                targetParking = nullptr; // Clear targetParking to move to the next phase
            }
        }

        // After exiting parking, move to the edge of the simulation
        switch (initialDirection) {
            case 'E': targetPos = Position(900, 350); break;
            case 'W': targetPos = Position(0, 350); break;
            case 'S': targetPos = Position(450, 700); break;
            case 'N': targetPos = Position(450, 0); break;
            default: targetPos = Position(900, 350); break;
        }

        float deltaX = targetPos.get_pX() - currentPos.get_pX();
        float deltaY = targetPos.get_pY() - currentPos.get_pY();
        float distance = std::sqrt(deltaX * deltaX + deltaY * deltaY);

        if (distance > 1) {
            float speed = 1.0f;
            float deplacement_x = (deltaX / distance) * speed;
            float deplacement_y = (deltaY / distance) * speed;
            if (std::abs(deltaX) > std::abs(deltaY)) {
                set_orientation(HORIZONTAL);
            } else {
                set_orientation(VERTICAL);
            }
            set_position_voiture(Position(currentPos.get_pX() + deplacement_x, currentPos.get_pY() + deplacement_y));
            set_angle(atan2(deltaY, deltaX));
        } else {
            set_position_voiture(targetPos);
            // After reaching the edge, try to find another parking
            Parking* newParking = nullptr;
            for (auto& p : parkings) {
                if (p.get_NbPlaceLibre() > 0) {
                    newParking = &p;
                    break;
                }
            }
            if (newParking && negocierAvecParking(newParking, parkings, places)) {
                set_targetParking(newParking);
                set_state(MOVING_TO_ROAD);
            }
        }
        return;
    }
}

Voiture::Voiture() {
    static const std::string noms[] = {"Martin", "Nguyen", "Smith", "Dubois", "Garcia", "Khan", "Tanaka", "Haddad", "Rossi", "Singh", "Müller", "Lopez", "Kim", "Ivanov", "Ahmed", "Lefevre", "Chen", "Silva", "Popescu", "Andersson", "Zhang", "Yilmaz", "Costa", "Morin", "Patel", "Gonzalez", "Schneider", "Osei", "Takahashi", "Hussein", "Williams", "Nakamura", "Cissé", "Fernandez", "Ali", "Leblanc", "Bianchi", "Nowak", "Diallo", "Jansen", "Rodriguez", "Meunier", "Bakr", "Öztürk", "Carvalho", "Santos", "Duarte", "Hamad", "Mohammed", "Dupont", "Lee", "Rahimi", "Morales", "Petrov", "Ait", "Gao", "Castro", "Mkandawire", "Kowalski", "Fischer", "Ribeiro", "Ndiaye", "Tan", "Berg"};
    static const std::string prenoms[] = {"Noah", "Olivia", "Ethan", "Ava", "Lucas", "Isabella", "Mia", "Sophia", "Amir", "Fatima", "Hugo", "Chloe", "Mohamed", "Lea", "Yuki", "Aya", "Aria", "Zoe", "Kenji", "Lina", "Tariq", "Sasha", "Inaya", "Mateo", "Giulia", "Ivan", "Aisha", "Ravi", "Sofia", "Nina", "Omar", "Naomi", "Leo", "Elsa", "Abel", "Sara", "Ibrahim", "Camila", "Amara", "Kai", "Yara", "Soren", "Anya", "Malik", "Maya", "Kilian", "Lucia", "Adil", "Jade", "Jin", "Noor", "Rania", "Alex", "Hana", "Milo", "Nour", "Owen", "Liya", "Rami", "Tao", "Amin", "Selma", "Elio", "Imane"};
    conducteur_voiture.nom = noms[rand() % 64];
    conducteur_voiture.prenom = prenoms[rand() % 64];
    conducteur_voiture.prix_max_reservation = rand() % 50 + 10;
    conducteur_voiture.solde = 100.0f;
    vitesse = 0;
    static const std::string marques_voitures[] = {"Abarth", "Acura", "Alfa Romeo", "Alpine", "Aston Martin", "Audi", "Bentley", "BMW", "Bugatti", "Buick", "Cadillac", "Chevrolet", "Chrysler", "Citroën", "Cupra", "Dacia", "Daewoo", "Daihatsu", "Dodge", "DS Automobiles", "Ferrari", "Fiat", "Ford", "Genesis", "GMC", "Honda", "Hyundai", "Infiniti", "Isuzu", "Jaguar", "Jeep", "Kia", "Lamborghini", "Lancia", "Land Rover", "Lexus", "Lincoln", "Lotus", "Maserati", "Mazda", "McLaren", "Mercedes-Benz", "MG", "Mini", "Mitsubishi", "Nissan", "Opel", "Peugeot", "Polestar", "Porsche", "RAM", "Renault", "Rolls-Royce", "Saab", "Seat", "Škoda", "Smart", "SsangYong", "Subaru", "Suzuki", "Tesla", "Toyota", "Volkswagen", "Volvo"};
    marque = marques_voitures[rand() % 64];
    static const std::string modeles_voitures[] = {"1962", "1963", "1964", "1965", "1966", "1967", "1968", "1969", "1970", "1971", "1972", "1973", "1974", "1975", "1976", "1977", "1978", "1979", "1980", "1981", "1982", "1983", "1984", "1985", "1986", "1987", "1988", "1989", "1990", "1991", "1992", "1993", "1994", "1995", "1996", "1997", "1998", "1999", "2000", "2001", "2002", "2003", "2004", "2005", "2006", "2007", "2008", "2009", "2010", "2011", "2012", "2013", "2014", "2015", "2016", "2017", "2018", "2019", "2020", "2021", "2022", "2023", "2024", "2025"};
    modele = modeles_voitures[rand() % 64];
    state = MOVING_TO_ROAD;
    targetParking = nullptr;
    targetPlace = nullptr;
    parkedTimer = 0;
    static sf::Color colors[] = {sf::Color::Red, sf::Color::Blue, sf::Color::Yellow, sf::Color::Green};
    int colorIndex = rand() % 4;
    color = colors[colorIndex];
    orientation = HORIZONTAL;
    roundaboutAngle = 0;
    exitAngle = 0;
    movementStep = 0;
    initialDirection = 'E';
    angle = 0;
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

string Voiture::get_marque() const { return marque; }
void Voiture::set_marque(string m) { marque = m; }
string Voiture::get_modele() const { return modele; }
void Voiture::set_modele(string mdl) { modele = mdl; }
Position Voiture::get_position_voiture() const { return position_voiture; }
void Voiture::set_position_voiture(Position pv) {
    position_voiture.set_pX(pv.get_pX());
    position_voiture.set_pY(pv.get_pY());
}
unsigned int Voiture::get_vitesse() const { return vitesse; }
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
void Voiture::set_targetParking(Parking* p) { targetParking = p; }
Parking* Voiture::get_targetParking() const { return targetParking; }
sf::Color Voiture::get_color() const { return color; }
VoitureState Voiture::get_state() const { return state; }
void Voiture::set_state(VoitureState s) { state = s; }
void Voiture::set_targetPlace(Place* p) { targetPlace = p; }
int Voiture::get_parkedTimer() const { return parkedTimer; }
void Voiture::increment_parkedTimer() { parkedTimer++; }
void Voiture::reset_parkedTimer() { parkedTimer = 0; }
string Voiture::get_nom() const { return conducteur_voiture.nom; }
string Voiture::get_prenom() const { return conducteur_voiture.prenom; }
Orientation Voiture::get_orientation() const { return orientation; }
void Voiture::set_orientation(Orientation o) { orientation = o; }
void Voiture::set_initialDirection(char dir) { initialDirection = dir; }
char Voiture::get_initialDirection() const { return initialDirection; }
float Voiture::get_angle() const { return angle; }
void Voiture::set_angle(float a) { angle = a; }
float Voiture::get_roundaboutAngle() const { return roundaboutAngle; }