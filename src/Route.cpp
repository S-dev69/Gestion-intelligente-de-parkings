#include "Route.h"
#include "Position.h"
#include <cassert>
using namespace std;

Route::Route() {
    // Constructeur par défaut : initialise la route avec des coordonnées (0, 190),
    // une longueur de 500, une largeur de 20, et un sens par défaut 'e' (est).
    route.set_px(0);
    route.set_py(190);
    longueur = 500;
    largeur = 20;
    sens = 'e';
}

Route::Route(Position r, int lo, int la, char s) {
    // Constructeur avec paramètres : initialise la route avec une position donnée (r),
    // une longueur (lo), une largeur (la), et un sens (s).
    // Assure que le sens est valide ('o' = ouest, 'e' = est, 's' = sud, 'n' = nord).
    assert(s == 'o' || s == 'e' || s == 's' || s == 'n');  // Vérification que le sens est valide.
    route.set_px(r.get_px());
    route.set_py(r.get_py());
    longueur = lo;
    largeur = la;
    sens = s;
}

Route::~Route() {
    // Destructeur : réinitialise les coordonnées de la route, ses dimensions, et son sens.
    route.set_px(0);
    route.set_py(0);
    longueur = 0;
    largeur = 0;
    sens = 's';  // 's' par défaut pour marquer une route supprimée.
}
