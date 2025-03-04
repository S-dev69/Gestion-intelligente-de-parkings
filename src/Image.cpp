#include "Image.h"
#include "Pixel.h"
#include <iostream>
#include <cassert>
#include <fstream>
#include <string>
using namespace std;

/**
 * @brief Constructeur par défaut, initialise une image vide.
 */
Image::Image() {
    dimx = 0;
    dimy = 0;
    tab = nullptr;
}

/**
 * @brief Constructeur de l'image avec dimensions.
 * @param dimensionX Largeur de l'image.
 * @param dimensionY Hauteur de l'image.
 */
Image::Image(unsigned int dimensionX, unsigned int dimensionY) {
    dimx = dimensionX;
    dimy = dimensionY;
    tab = new Pixel[dimx * dimy];
}

/**
 * @brief Destructeur, libère la mémoire du tableau de pixels.
 */
Image::~Image() {
    dimx = 0;
    dimy = 0;
    if (tab != nullptr) {
    	delete [] tab ;
    }
    tab = nullptr ;
}

/**
 * @brief Récupère un pixel à une position donnée.
 * @param x Coordonnée en x.
 * @param y Coordonnée en y.
 * @return Le pixel aux coordonnées (x, y).
 */
Pixel& Image::getPix(unsigned int x,unsigned int y) {
    assert(x < dimx && y < dimy);
    return tab[y * dimx + x];
}

/**
 * @brief Récupère un pixel à une position donnée (version constante).
 * @param x Coordonnée en x.
 * @param y Coordonnée en y.
 * @return Le pixel aux coordonnées (x, y).
 */

 Pixel Image::getPix(unsigned int x, unsigned int y) const {
    assert(x < dimx && y < dimy);
    return tab[y * dimx + x];

}

/**
 * @brief Modifie un pixel à une position donnée.
 * @param x Coordonnée en x.
 * @param y Coordonnée en y.
 * @param P Nouveau pixel à placer.
 */
void Image::setPix(unsigned int x, unsigned int y, const Pixel& P) {
    assert(x < dimx && y < dimy);
    tab[y * dimx + x] = P;
}

/**
 * @brief Dessine un rectangle plein d'une couleur donnée.
 * @param Xmin Coin supérieur gauche en x.
 * @param Ymin Coin supérieur gauche en y.
 * @param Xmax Coin inférieur droit en x.
 * @param Ymax Coin inférieur droit en y.
 * @param P Couleur du rectangle.
 */
void Image::dessinerRectangle(unsigned int Xmin, unsigned int Ymin, unsigned int Xmax, unsigned int Ymax, const Pixel& P) {
    assert(Xmin <= Xmax && Ymin <= Ymax);
    for (unsigned int i = Xmin; i <= Xmax; i++) {
        for ( unsigned int j = Ymin; j <= Ymax; j++) {
            setPix(i, j, P);
        }
    }
}


/**
 * @brief Efface l'image en la remplissant d'une couleur donnée.
 * @param P Couleur de remplissage.
 */
void Image::effacer(const Pixel& P) {
    dessinerRectangle(0, 0, dimx - 1, dimy - 1, P);
}

/**
 * @brief Teste les fonctionnalités de la classe Image.
 * Cette fonction effectue une série de tests unitaires pour vérifier que les fonctionnalités 
 * de la classe Image fonctionnent correctement.
 */
void Image::testRegression() {
    cout<< "Début des tests de régression..." << endl;
    
    Image img;
    assert(img.dimx == 0);
    assert(img.dimy == 0);
    assert(img.tab == nullptr);
    cout<< "Test 1 passé: Image par défaut initialisée correctement." << endl;
    cout<< "dimx: " << img.dimx << ", dimy: " << img.dimy << ", tab: " << img.tab << endl;

    Image i(10, 20);
    assert(i.dimx == 10);
    assert(i.dimy == 20);
    cout << "Test 2 passé: Image avec dimensions correctes." << endl;
    cout << "dimx: " << i.dimx << ", dimy: " << i.dimy << endl;
    
    Pixel p(61, 14, 46);
    i.setPix(5, 10, p);
    assert(i.getPix(5, 10).r == i.tab[105].r && i.getPix(5, 10).g == i.tab[105].g && i.getPix(5, 10).b == i.tab[105].b);
    cout << "Test 3 passé: setPix et getPix fonctionnent correctement." <<endl;
    cout << "Pixel set at (5,10) - R: " << (int) i.getPix(5, 10).r << ", G: " <<(int) i.getPix(5, 10).g << ", B: " <<(int) i.getPix(5, 10).b << endl;
    
    Pixel p0(28, 102, 6);
    i.dessinerRectangle(6, 12, 9, 18, p0);
    for (unsigned int k = 6; k <= 9; k++) {
        for (unsigned int j = 12; j <= 18; j++) {
            assert(i.getPix(k, j).r == p0.r && i.getPix(k, j).g == p0.g && i.getPix(k, j).b == p0.b);
        }
    }
    cout << "Test 4 passé: dessinerRectangle fonctionne correctement." << endl;
    cout << "Rectangle dessiné avec couleur - R: " << (int)p0.r << ", G: " << +(int)p0.g << ", B: " << (int)p0.b << endl;
    
    Pixel pe(255, 255, 255);
    i.effacer(pe);
    for (unsigned int k = 0; k < i.dimx; k++) { 
        for (unsigned int j = 0; j < i.dimy; j++) {
            assert(i.getPix(k, j).r == pe.r && i.getPix(k, j).g == pe.g && i.getPix(k, j).b == pe.b);
        }
    }
    cout << "Test 5 passé: effacer fonctionne correctement." << endl;
    cout << "Image effacée avec couleur - R: " << (int) pe.r << ", G: " << (int)pe.g << ", B: " << (int)pe.b <<endl;
    
    cout << "Tous les tests de régression sont validés !" <<endl;
}

/**
 * @brief Obtient les dimensions de l'image.
 * Cette fonction récupère les dimensions de l'image et les stocke dans les paramètres fournis.
 * @param dimX Référence vers la largeur de l'image. La valeur est mise à jour avec la largeur de l'image.
 * @param dimY Référence vers la hauteur de l'image. La valeur est mise à jour avec la hauteur de l'image.
 */
void Image::getDim(unsigned int &dimX, unsigned int &dimY) const {
    dimX = this->dimx;  
    dimY = this->dimy;  
}

/**
 * @brief Obtient les données de l'image.
 * Cette fonction retourne un pointeur constant vers le tableau des pixels représentant l'image.
 * @return Pointeur constant vers les données de l'image sous forme de tableau de pixels.
 */
const Pixel *Image::getData() const {
    return tab;  
}

/**
 * @brief Sauvegarde l'image dans un fichier au format PPM (P3).
 * @param filename Nom du fichier dans lequel enregistrer l'image.
 * Cette fonction écrit l'image actuelle dans un fichier au format PPM en mode texte.
 * Si le fichier ne peut pas être ouvert, l'exécution est arrêtée via une assertion.
 */
void Image::sauver(const string &filename) const {
    ofstream fichier(filename.c_str());
    assert(fichier.is_open());
    fichier << "P3" << endl;
    fichier << dimx << " " << dimy << endl;
    fichier << "255" << endl;
    for (unsigned int y = 0; y < dimy; ++y)
        for (unsigned int x = 0; x < dimx; ++x)
        {
            const Pixel &pix = getPix(x++, y);
            fichier << +pix.r << " " << +pix.g << " " << +pix.b << " ";
        }
    cout << "Sauvegarde de l'image " << filename << " ... OK\n";
    fichier.close();
}

/**
 * @brief Ouvre une image à partir d'un fichier PPM (P3).
 *
 * @param filename Nom du fichier à ouvrir.
 * 
 * Cette fonction lit une image au format PPM (P3) et remplit la structure de l'image.
 * Si le fichier ne peut pas être ouvert, l'exécution est arrêtée via une assertion.
 * Si une image était déjà chargée, elle est supprimée avant de charger la nouvelle.
 */
void Image::ouvrir(const string &filename) {
    ifstream fichier(filename.c_str());
    assert(fichier.is_open());
    char r, g, b;
    string mot;
    dimx = dimy = 0;
    fichier >> mot >> dimx >> dimy >> mot;
    assert(dimx > 0 && dimy > 0);
    if (tab != nullptr)
        delete[] tab;
    tab = new Pixel[dimx * dimy];
    for (unsigned int y = 0; y < dimy; ++y)
        for (unsigned int x = 0; x < dimx; ++x)
        {
            fichier >> r >> b >> g;
            getPix(x, y).r = r;
            getPix(x, y).g = g;
            getPix(x, y).b = b;
        }
    fichier.close();
    cout << "Lecture de l'image " << filename << " ... OK\n";
}

/**
 * @brief Affiche l'image dans la console.
 * Cette fonction affiche les dimensions de l'image suivies des valeurs des pixels
 * en format texte (R G B). Utile pour le débogage.
 */
void Image::afficherConsole() const{
    cout << dimx << " " << dimy << endl;
    for (unsigned int y = 0; y < dimy; ++y)
    {
        for (unsigned int x = 0; x < dimx; ++x)
        {
            const Pixel &pix = getPix(x, y);
            cout << +pix.r << " " << +pix.g << " " << +pix.b << " ";
        }
        cout << endl;
    }
}
