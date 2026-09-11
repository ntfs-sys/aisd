export module Polyline;
import std;
import Point;

template<typename T>
class Polyline
{
    Point<T> *_points;
    std::size_t _amount;
public:
    Polyline(T x, T y) {
        _points = new Point<T> [1];
        _points[0] = {x,y};
        _amount = 1;
    }
    Polyline(std::size_t amount) {
        _points = new Point<T>[amount];
        for (std::size_t i = 0; i < amount; i++)
        {
            _points[i] = {0,0};
        }
        _amount = amount;
    }
    Polyline(T x, T y, std::size_t amount){
        _points = new Point<T>[amount];
        for (std::size_t i = 0; i < amount; i++)
        {
            _points[i] = {x,y};
        }
        _amount = amount;
    }
    ~Polyline(){
        delete[] _points;
    };
};