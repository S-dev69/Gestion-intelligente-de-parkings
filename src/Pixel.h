#ifndef _PIXEL_H
#define _PIXEL_H

/**
 * @struct Pixel
 * @brief Représente un pixel avec ses composantes couleur (RVB).
 */
struct Pixel {
    unsigned char r; 
    unsigned char g; 
    unsigned char b; 
    /**
     * @brief Constructeur par défaut, initialise un pixel noir (0,0,0).
     */
    Pixel();

    /**
     * @brief Constructeur avec valeurs pour chaque couleur.
     * @param nr Valeur de la composante rouge.
     * @param ng Valeur de la composante verte.
     * @param nb Valeur de la composante bleue.
     */
    Pixel(unsigned char nr, unsigned char ng, unsigned char nb);
};

#endif
