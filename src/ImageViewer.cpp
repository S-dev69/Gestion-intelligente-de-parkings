#include "ImageViewer.h"
#include <stdexcept>

/**
 * @brief Constructeur de la classe ImageViewer.
 * Ce constructeur initialise la bibliothèque SDL2 et crée une fenêtre et un renderer.
 * En cas d'échec de l'une des étapes d'initialisation, une exception std::runtime_error est lancée.
 */
ImageViewer::ImageViewer()
{

    if( SDL_Init(SDL_INIT_VIDEO) != 0 ) {
        throw std::runtime_error("ERREUR: Impossible d'initialiser la bibliothèque graphique SDL2");
    }

    
    if( SDL_Init(SDL_INIT_TIMER) != 0 ) {
        SDL_Quit();
        throw std::runtime_error("ERREUR: Impossible d'initialiser le timer de la bibliothèque graphique SDL2");
    }

    
    window = SDL_CreateWindow(
        "Voici l'image présentée par ImageViewer.cpp",
        SDL_WINDOWPOS_CENTERED,
        SDL_WINDOWPOS_CENTERED,
        800,  
        600,  
       	0
    );
    if( window == nullptr ) {
        SDL_Quit();
        throw std::runtime_error("ERREUR: Impossible de créer une fenêtre SDL2");
    }

    
    renderer = SDL_CreateRenderer(
        window,
        -1,
        SDL_RENDERER_ACCELERATED
    );
    if( renderer == nullptr ) {
        SDL_DestroyWindow(window); 
        SDL_Quit();
        throw std::runtime_error("ERREUR: Impossible de créer un renderer SDL2");
    }

    
    SDL_SetRenderDrawColor(renderer, 192, 192, 192, 255);
}

/**
 * @brief Destructeur de la classe ImageViewer.
 * Libère les ressources allouées : détruit le renderer et la fenêtre, puis quitte SDL.
 */
ImageViewer::~ImageViewer() {
    if( renderer != nullptr ) SDL_DestroyRenderer(renderer);  
    if(  window  != nullptr ) SDL_DestroyWindow(window);      

    SDL_Quit();  
}

/**
 * @brief Affiche une image dans la fenêtre SDL avec un zoom dynamique.
 * Cette fonction crée une surface SDL à partir des données de l'image, puis la transforme en texture SDL.
 * La texture est ensuite affichée à l'écran. Les touches "t" et "g" permettent de zoomer et dézoomer.
 * @param im L'image à afficher.
 * @throws std::runtime_error Si la création de la surface ou de la texture échoue.
 */
void ImageViewer::afficher(const Image &im) {

    unsigned int dimx, dimy;
    im.getDim(dimx, dimy);  

    
    SDL_Surface *image_surface = SDL_CreateRGBSurfaceWithFormatFrom(
        (void*)im.getData(),
        dimx, dimy,            // Taille correcte
        24,                    // Profondeur couleur en bits (24 pour RGB24)
        dimx * 3,              // Pitch (3 octets par pixel)
        SDL_PIXELFORMAT_RGB24  
    );    
    if( image_surface == nullptr )
        throw std::runtime_error("ERREUR: Impossible de créer une Surface SDL");

    
    SDL_Texture *image = SDL_CreateTextureFromSurface(renderer, image_surface);
    SDL_FreeSurface(image_surface);  
    if( image == nullptr )
        throw std::runtime_error("ERREUR: Impossible de créer une Texture SDL");

    
    float zoomx = (dimx < dimy) ? dimx / (float)dimy : 1;
    float zoomy = (dimy < dimx) ? dimy / (float)dimx : 1;

    bool t_key = false, g_key = false;  

    SDL_Event event;
    while( true ) {

        while( SDL_PollEvent(&event) ) {
            switch( event.type ) {
            case SDL_QUIT:
                goto end;  

            case SDL_KEYDOWN:
                switch( event.key.keysym.sym ) {
                    case SDLK_ESCAPE:
                        goto end;  
                    case SDLK_t:
                        t_key = true;  
                        break;
                    case SDLK_g:
                        g_key = true;  
                        break;
                }
                break;

            case SDL_KEYUP:
                switch( event.key.keysym.sym ) {
                    case SDLK_t:
                        t_key = false;  
                        break;
                    case SDLK_g:
                        g_key = false;  
                        break;
                }
                break;

            }
        }

        
        SDL_Rect dest = {
            (int)((zoomx < 1) ? 200. * (1. - zoomx) / 2. : 0  ),
            (int)((zoomy < 1) ? 200. * (1. - zoomy) / 2. : 0  ),
            (int)((zoomx < 1) ? 200. * zoomx             : 200),
            (int)((zoomy < 1) ? 200. * zoomy             : 200)
        };
        
        
        SDL_Rect source = {
            (int)((zoomx > 1) ? dimx * (1. - 1./zoomx) / 2. : 0   ),
            (int)((zoomy > 1) ? dimy * (1. - 1./zoomy) / 2. : 0   ),
            (int)((zoomx > 1) ? dimx / zoomx                : dimx),
            (int)((zoomy > 1) ? dimy / zoomy                : dimy)
        };

        
        if( t_key && !g_key ) { zoomx *= 1.05; zoomy *= 1.05; }
        if( g_key && !t_key ) { zoomx *= 0.95; zoomy *= 0.95; }

        
        SDL_RenderClear(renderer);  
        SDL_RenderCopy(renderer, image, &source, &dest);  
        SDL_RenderPresent(renderer);  

        SDL_Delay(100);  
    }

end:
    SDL_DestroyTexture(image);  
}
