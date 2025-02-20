<<<<<<< HEAD
#ifendif _Position_H
#define _Position_H
=======
#ifndef _Position
#define _Position
>>>>>>> refs/remotes/origin/main
class Position{
    private:
    int pX,pY; //Position x et y 
    public:
    Position();
    ~Position();
    int get_pX();
    void set_pX(int x);
    int get_pY();
    void set_pY(int y);
};
#endif