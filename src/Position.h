#ifndef _POSITION
#define _POSITION
class Position {
    public:
        // Constructeur par défaut
        Position();
    
        // Constructeur avec paramètres pour initialiser px et py
        Position(int x, int y);
    
        ~Position();
    	bool operator!=(const Position& other) const ;
        int get_px() const ;
        void set_px(int x);
        int get_py() const ;
        void set_py(int y);
        void test_regression();
    
    private:
        int px, py;
    };
    
#endif
    
