#ifndef _IMAGEVIEWER_H
#define _IMAGEVIEWER_H

#include "Image.h"
#include <SDL2/SDL.h>


/**
* @class ImageViewer
* @brief Classe ImageViewer composée de 2 membres (window, renderer) pour la fenêtre contenant l'image et la gestion de son contenu
*/

class ImageViewer
{
    private:
        SDL_Window * window; 
        SDL_Renderer * renderer; 
    
    public:
        /**
        * @brief Constructeur de la classe : initialise tout SDL2 et crée la fenêtre et le renderer
        */
        ImageViewer();

        /**
        * @brief Destructeur de la classe : Détruit et ferme SDL2
        */
        ~ImageViewer();

        /**
        * @brief Affiche l’image passée en paramètre et permet le (dé)zoom
        * @param im Image à afficher (de type Image)
        */
        void afficher(const Image &im);
};

#endif