#ifndef _IMAGE_H
#define _IMAGE_H
#include "Pixel.h"
#include <string>
using namespace std;

/**
 * @class Image
 * @brief Représente une image sous forme de tableau de pixels.
 */
class Image {
private:
    Pixel* tab; 
    unsigned int dimx, dimy; 

public:
    /**
     * @brief Constructeur par défaut, crée une image vide (0x0).
     */
    Image();

    /**
     * @brief Constructeur avec dimensions.
     * @param dimensionX Largeur de l'image.
     * @param dimensionY Hauteur de l'image.
     */
    Image(unsigned int dimensionX, unsigned int dimensionY);

    /**
     * @brief Destructeur, libère la mémoire allouée.
     */
    ~Image();

    /**
     * @brief Récupère un pixel aux coordonnées spécifiées.
     * @param x Coordonnée en x.
     * @param y Coordonnée en y.
     * @return Le pixel à la position (x, y).
     */
    Pixel& getPix(unsigned int x, unsigned int y);

    /**
     * @brief Récupère un pixel aux coordonnées spécifiées (version constante).
     * @param x Coordonnée en x.
     * @param y Coordonnée en y.
     * @return Le pixel à la position (x, y).
     */
    Pixel getPix(unsigned int x, unsigned int y) const;

    /**
     * @brief Modifie un pixel aux coordonnées spécifiées.
     * @param x Coordonnée en x.
     * @param y Coordonnée en y.
     * @param P Nouveau pixel.
     */
    void setPix(unsigned int x, unsigned int y, const Pixel& P);

    /**
     * @brief Dessine un rectangle plein d'une couleur donnée.
     * @param Xmin Coin supérieur gauche en x.
     * @param Ymin Coin supérieur gauche en y.
     * @param Xmax Coin inférieur droit en x.
     * @param Ymax Coin inférieur droit en y.
     * @param P Couleur du rectangle.
     */
    void dessinerRectangle(unsigned int Xmin, unsigned int Ymin, unsigned int Xmax, unsigned int Ymax, const Pixel& P);

    /**
     * @brief Efface l'image en la remplissant d'une couleur donnée.
     * @param P Couleur de remplissage.
     */
    void effacer(const Pixel& P);

    /**
     * @brief Effectue des tests de régression pour vérifier le bon fonctionnement de la classe.
     * Cette fonction statique permet de tester l'intégrité des méthodes de la classe Image 
    * en vérifiant que les fonctionnalités essentielles sont opérationnelles.
    */
    static void testRegression();
    /**
     * @brief Sauvegarde l'image dans un fichier PPM.
     * @param filename Nom du fichier où sauvegarder l'image.
     */
    void sauver(const string& filename) const ;

    /**
     * @brief Ouvre une image à partir d'un fichier PPM.
     * @param filename Nom du fichier à ouvrir.
     */
    void ouvrir(const string& filename) ;

    /**
    * @brief Affiche les pixels de l'image dans la console.
    */
     void afficherConsole()const;
    /**
    * @brief Permet de récupérer la largeur et la hauteur de l'image à travers les paramètres en mode donnée/résultat
    * @param dimx Récupère la largeur de l'image en pixel
    * @param dimy Récupère la hauteur de l'image en pixel
    */
    void getDim(unsigned int &dimX, unsigned int &dimY) const;


    /**
    * @brief Retourne un pointeur constant vers les données de l'image.
    * @return const Pixel* Pointeur vers les données de l'image.
    */
     const Pixel* getData() const;
};

#endif
