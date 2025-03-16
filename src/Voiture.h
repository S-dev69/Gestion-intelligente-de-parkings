#ifndef _VOITURE
#define _VOITURE

#include <string.h>
using namespace std;
#include "Date.h"
#include "Position.h"
#include "Parking.h"
#include "Route.h"
#include "Place.h"

/**
 * @struct Conducteur
 * @brief Représente un conducteur de voiture.
 */
struct Conducteur {
public:
    string nom;                  /**< Nom du conducteur */
    string prenom;               /**< Prénom du conducteur */
    Date date_naissance;         /**< Date de naissance du conducteur */
    float prix_max_reservation;  /**< Prix maximum que le conducteur est prêt à payer pour une réservation */
    float solde;                 /**< Solde disponible du conducteur */
};

/**
 * @class Voiture
 * @brief Classe représentant une voiture.
 */
class Voiture {
public:
    /**
     * @brief Constructeur par défaut de la voiture.
     */
    Voiture();

    /**
     * @brief Destructeur de la voiture.
     */
    ~Voiture();

    /**
     * @brief Déplace la voiture en fonction de la route et du parking.
     * @param r La route sur laquelle la voiture se déplace.
     * @param pi Le parking où la voiture peut se garer.
     * @param pli La place où la voiture peut s'arrêter.
     * @note La voiture se déplacera dynamiquement jusqu'à trouver une place libre.
     */
    void deplacer(const Route &r, Parking &pi, Place &pli, Position p, float deplacement_x, float deplacement_y, int & nb_tours);

    /**
     * @brief Effectue le paiement du stationnement.
     * @param p Le parking où la voiture s'est garée.
     * @note Le paiement est effectué en fonction du solde du conducteur.
     */
    void payer(Parking &p);

    /**
     * @brief Obtient la marque de la voiture.
     * @return La marque de la voiture.
     */
    string get_marque() const;

    /**
     * @brief Définit la marque de la voiture.
     * @param marque La marque à attribuer à la voiture.
     */
    void set_marque(string marque);

    /**
     * @brief Obtient le modèle de la voiture.
     * @return Le modèle de la voiture.
     */
    string get_modele() const;

    /**
     * @brief Définit le modèle de la voiture.
     * @param modele Le modèle à attribuer à la voiture.
     */
    void set_modele(string modele);

    /**
     * @brief Obtient la position actuelle de la voiture.
     * @return La position de la voiture sous forme d'objet Position.
     */
    Position get_position_voiture() const;

    /**
     * @brief Définit la position actuelle de la voiture.
     * @param position_voiture La position à attribuer à la voiture.
     */
    void set_position_voiture(Position position_voiture);

    /**
     * @brief Obtient la vitesse actuelle de la voiture.
     * @return La vitesse de la voiture (en unités arbitraires).
     */
    unsigned int get_vitesse() const;

    /**
     * @brief Définit la vitesse actuelle de la voiture.
     * @param vitesse La vitesse à attribuer à la voiture.
     */
    void set_vitesse(unsigned int vitesse);
    void quitterParking(Parking &pi, Place &pli);

private:
    Conducteur conducteur_voiture; /**< Le conducteur de la voiture */
    string marque;                 /**< Marque de la voiture */
    string modele;                 /**< Modèle de la voiture */
    Position position_voiture;      /**< Position actuelle de la voiture */
    unsigned int vitesse;           /**< Vitesse actuelle de la voiture */
};

#endif

