#ifndef AFFICHAGE_H
#define AFFICHAGE_H

#include <SFML/Graphics.hpp>
#include <vector>
#include "Parking.h"
#include "Place.h"
#include "Route.h"
#include "Voiture.h"

/**
 * @class Affichage
 * @brief Gère l'affichage graphique de l'application, y compris la gestion des parkings, des places, des voitures et des routes.
 */
class Affichage {
private:
    sf::RenderWindow window; ///< Fenêtre de rendu SFML.
    std::vector<Parking> parkings; ///< Liste des parkings à afficher.
    std::vector<Place> places; ///< Liste des places de parking.
    std::vector<Voiture> voitures; ///< Liste des voitures à afficher.
    Route route1; ///< Route horizontale du parking.
    Route route2; ///< Route verticale du parking.
    int spawn_timer; ///< Minuteur pour le spawn des voitures.
    const int spawn_interval; ///< Intervalle de temps entre chaque apparition de voiture.

    /**
     * @brief Initialise le fichier de log pour l'application.
     */
    void initialize_log_file();

    /**
     * @brief Initialise les routes du parking.
     */
    void initialize_routes();

    /**
     * @brief Initialise les parkings à afficher.
     */
    void initialize_parkings();

    /**
     * @brief Initialise les places de parking.
     */
    void initialize_places();

    /**
     * @brief Gère les événements de la fenêtre (clavier, souris, etc.).
     */
    void handle_events();

    /**
     * @brief Gère l'apparition des voitures sur le parking.
     */
    void spawn_voiture();

    /**
     * @brief Met à jour l'état des voitures (mouvement, collisions, etc.).
     */
    void update_voitures();

    /**
     * @brief Effectue le rendu graphique des éléments à afficher.
     */
    void render();

public:
    /**
     * @brief Constructeur par défaut de la classe Affichage.
     * Initialise la fenêtre et les composants nécessaires.
     */
    Affichage();

    /**
     * @brief Destructeur de la classe Affichage.
     * Libère les ressources utilisées.
     */
    ~Affichage();

    /**
     * @brief Lance l'exécution de la boucle principale de l'application.
     * Cette méthode démarre la fenêtre, gère les événements et effectue le rendu.
     */
    void run();
};

#endif
