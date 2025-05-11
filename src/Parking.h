#ifndef PARKING_H
#define PARKING_H

#include "Place.h"
#include "Position.h"
#include "Route.h"
#include <vector>

/**
 * @class Parking
 * @brief Représente un parking, avec ses places, ses routes internes, ses entrées et sorties.
 */
class Parking {
private:
    int dimx, dimy; ///< Dimensions du parking (largeur et hauteur).
    float prix_park; ///< Prix du parking.
    int id_park; ///< Identifiant unique du parking.
    Place* tab; ///< Tableau de places de parking.
    bool est_plein; ///< Indicateur pour savoir si le parking est plein ou non.
    int nb_place_libre; ///< Nombre de places libres dans le parking.
    Route route_park; ///< Route principale du parking.
    Position position_originale; ///< Position d'origine du parking.
    std::vector<Route> internal_roads; ///< Routes internes du parking.
    Position entrance; ///< Position de l'entrée du parking.
    Position exit; ///< Position de la sortie du parking.

public:
    /**
     * @brief Constructeur par défaut du parking.
     */
    Parking();

    /**
     * @brief Destructeur du parking.
     */
    ~Parking();

    /**
     * @brief Constructeur de copie.
     * @param other Le parking à copier.
     */
    Parking(const Parking& other);

    /**
     * @brief Constructeur de déplacement.
     * @param other Le parking à déplacer.
     * @note Utilisé pour optimiser les performances lors du déplacement d'objets.
     */
    Parking(Parking&& other) noexcept;

    /**
     * @brief Opérateur d'affectation par copie.
     * @param other Le parking à copier.
     * @return Référence vers l'objet actuel.
     */
    Parking& operator=(const Parking& other);

    /**
     * @brief Opérateur d'affectation par déplacement.
     * @param other Le parking à déplacer.
     * @return Référence vers l'objet actuel.
     * @note Utilisé pour optimiser les performances lors du déplacement d'objets.
     */
    Parking& operator=(Parking&& other) noexcept;

    /**
     * @brief Affecte un tableau de places de parking à la classe.
     * @param taille La taille du tableau de places.
     */
    void affecter_tableau(int taille);

    /**
     * @brief Récupère les routes internes du parking.
     * @return Une référence constante vers le vecteur des routes internes.
     */
    const std::vector<Route>& get_internal_roads() const;

    /**
     * @brief Ajoute une route interne au parking.
     * @param road La route à ajouter.
     */
    void add_internal_road(const Route& road);

    /**
     * @brief Récupère la position de la sortie du parking.
     * @return La position de la sortie.
     */
    Position get_exit() const;

    /**
     * @brief Définit la position de la sortie du parking.
     * @param e La nouvelle position de la sortie.
     */
    void set_exit(Position e);

    /**
     * @brief Récupère la dimension en X (largeur) du parking.
     * @return La dimension en X du parking.
     */
    int get_dimx() const;

    /**
     * @brief Définit la dimension en X (largeur) du parking.
     * @param x La nouvelle dimension en X du parking.
     */
    void set_dimx(int x);

    /**
     * @brief Récupère la dimension en Y (hauteur) du parking.
     * @return La dimension en Y du parking.
     */
    int get_dimy() const;

    /**
     * @brief Définit la dimension en Y (hauteur) du parking.
     * @param y La nouvelle dimension en Y du parking.
     */
    void set_dimy(int y);

    /**
     * @brief Récupère la position du parking.
     * @return La position du parking.
     */
    Position get_position() const;

    /**
     * @brief Définit la position du parking.
     * @param p La nouvelle position du parking.
     */
    void set_position(Position p);

    /**
     * @brief Récupère le prix du parking.
     * @return Le prix du parking.
     */
    float get_prix() const;

    /**
     * @brief Définit le prix du parking.
     * @param prix_propose Le prix proposé pour le parking.
     */
    void set_prix(float prix_propose);

    /**
     * @brief Récupère l'identifiant du parking.
     * @return L'identifiant du parking.
     */
    int get_id_park() const;

    /**
     * @brief Définit l'identifiant du parking.
     * @param identif L'identifiant à affecter au parking.
     */
    void set_id_park(int identif);

    /**
     * @brief Récupère la place de parking à un indice donné.
     * @param x L'indice de la place dans le tableau.
     * @return La place de parking à cet indice.
     */
    Place get_Place(int x) const;

    /**
     * @brief Définit la place de parking à un indice donné.
     * @param x L'indice de la place.
     * @param p La nouvelle place à affecter.
     */
    void set_Place(int x, Place p);

    /**
     * @brief Vérifie si le parking est plein.
     * @return Vrai si le parking est plein, sinon faux.
     */
    bool get_est_plein() const;

    /**
     * @brief Définit si le parking est plein ou non.
     * @param libre Vrai si le parking est plein, sinon faux.
     */
    void set_est_plein(bool libre);

    /**
     * @brief Récupère le nombre de places libres dans le parking.
     * @return Le nombre de places libres.
     */
    int get_nb_place_libre() const;

    /**
     * @brief Définit le nombre de places libres dans le parking.
     * @param nb_place Le nombre de places libres.
     */
    void set_nb_place_libre(int nb_place);

    /**
     * @brief Récupère la route principale du parking.
     * @return La route principale du parking.
     */
    Route get_route_park() const;

    /**
     * @brief Définit la route principale du parking.
     * @param r La nouvelle route principale.
     */
    void set_route_park(Route r);

    /**
     * @brief Définit la position de l'entrée du parking.
     * @param e La nouvelle position de l'entrée.
     */
    void set_entrance(Position e);

    /**
     * @brief Récupère la position de l'entrée du parking.
     * @return La position de l'entrée du parking.
     */
    Position get_entrance() const;

    /**
     * @brief Méthode de test pour vérifier le bon fonctionnement du parking.
     */
    void test_regression();
};

#endif
