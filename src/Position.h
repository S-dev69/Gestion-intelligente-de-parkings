#ifndef _POSITION
#define _POSITION
class Position {
    public:
        // Constructeur par défaut
        Position();
    
        // Constructeur avec paramètres pour initialiser pX et pY
        Position(int x, int y);
    
        ~Position();
    	bool operator!=(const Position& other) const ;
        int get_pX() const ;
        void set_pX(int x);
        int get_pY() const ;
        void set_pY(int y);
    
    private:
        int pX, pY;
    };
    
#endif
    
