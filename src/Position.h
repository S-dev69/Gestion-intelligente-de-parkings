#ifendif _Position
#define _Position
class Position{
    private:
    int pX,PY;
    public:
    Position();
    ~Position();
    int get_pX();
    void set_pX(int x);
    int get_pY();
    void set_pY(int y);
}
#endif