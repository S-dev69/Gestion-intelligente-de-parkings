#include "Pixel.h"

/**
 * @brief Constructeur par défaut, initialise le pixel à noir.
 */
Pixel::Pixel() {
    r = 0;
    g = 0;
    b = 0;
}

/**
 * @brief Constructeur avec valeurs pour chaque composante couleur.
 * @param nr Rouge.
 * @param ng Vert.
 * @param nb Bleu.
 */
Pixel::Pixel(unsigned char nr, unsigned char ng, unsigned char nb) : r(nr), g(ng), b(nb) {}
