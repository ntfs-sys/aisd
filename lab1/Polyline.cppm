export module Polyline;
import std;
import Point;
import Random;



export template<typename T>
class Polyline
{
    Point<T> *_points = nullptr;
    std::size_t _amount = 0;
public:
    // геттеры
    const std::size_t get_amount() const { return _amount;}

    // конструкторы задания
    // по точке
    Polyline(T x, T y) {
        _points = new Point<T> [1];
        _points[0] = {x,y};
        _amount = 1;
    }

    // по точкам
    Polyline(Point<T> *points, std::size_t amount):  
    _amount(amount) {
        _points = new Point<T>[amount];
        for (std::size_t i = 0; i < amount; i++)
        {
            _points[i] = {points[i].x, points[i].y};
        }
    }

    // по границам области и количеству точек
    Polyline(T x, T y, std::size_t amount) : _amount(amount) {
        _points = new Point<T>[amount];
        for (std::size_t i = 0; i < amount; i++)
        {
            _points[i] = {random_value<T>(-x, x),random_value<T>(-y, y)};
        }
    }

    // по количеству точек
    Polyline(std::size_t amount) : 
    Polyline(99999999,99999999,amount) {}

    // операторы
    template<typename Self>
    auto&& operator[](this Self&& self, std::size_t index) {
        if (index >= self.get_amount())
        {
            throw std::out_of_range("Out of range");
        }
        
    	return std::forward<Self>(self)._points[index];
    }


    // правило 5
    // оператор копирования
    Polyline& operator=(const Polyline& cp){
        if (this==&cp) return *this;
        _amount = cp.get_amount();
        delete[] _points;
        _points = new Point<T>[_amount];
        for (std::size_t i = 0; i < _amount; i++)
        {
            _points[i] = cp[i];
        }
        return *this;
    }

    // конструктор копирования
    Polyline(const Polyline<T>& cp){
        *this = cp;
    }

    // конструктор  перемещения
    Polyline (Polyline<T>&& mv) noexcept : 
    _points(mv._points), _amount(mv.get_amount()){
        mv._points = nullptr;
        mv._amount = 0;
    }

    // оператор перемещения
    Polyline& operator=(Polyline<T>&& mv) noexcept{
        if (this==&mv) return *this;
        delete[] _points;
        _points = mv._points;
        _amount = mv.get_amount();
        mv._points = nullptr;
        mv._amount = 0;
        return *this;
    }

    // деструктор
    ~Polyline(){
        _amount = 0;
        delete[] _points;
    }
};

//конкатенация
export template<typename T>
Polyline<T> operator+(const Polyline<T> & pol1, const Polyline<T> & pol2) {
    std::size_t f = pol1.get_amount();
    std::size_t s = pol2.get_amount();
    Point<T> *points = new Point<T>[f + s];
    for (std::size_t i = 0; i < f; i++)
    {
        points[i] = pol1[i];
    }
    for (std::size_t i = 0; i < s; i++)
    {
        points[i+f] = pol2[i];
    }
    Polyline<T> result(points, f+s);
    delete[] points;
    return result;
}

//кривая+точка
//(я такой умничка, что придумал такую замену кода, 
//тем более юзать свойчтва структуры, вообще гений)
export template<typename T>
Polyline<T> operator+(const Polyline<T> & pol, const Point<T>& pint) {
    return pol + Polyline<T>{pint.x, pint.y};
}

//точка+кривая
export template<typename T>
Polyline<T> operator+(const Point<T>& pint, const Polyline<T> & pol) {
    return Polyline<T>(pint.x, pint.y) + pol;
}



export template<typename T>
double length(Polyline<T> pol){
    double result = 0;
    for (std::size_t i = 0; i + 1 < pol.get_amount(); i++)
    {
        T dx = pol[i].x - pol[i+1].x;
        T dy = pol[i].y - pol[i+1].y;
        result += std::hypot(std::abs(dx), std::abs(dy));
    }
    return result;
}

export template<typename T>
bool operator==(const Polyline<T>& pol1, const Polyline<T>& pol2){
    std::size_t amount = pol1.get_amount();
    if (amount != pol2.get_amount())
    {
        throw std::invalid_argument("Different sized polylines");
    }
    for (std::size_t i = 0; i < amount; i++)
    {
        if (pol1[i] != pol2[i])
        {
            return false;
        } 
    }  
    return true;
}


export template<typename T>
bool operator!=(const Polyline<T>& pol1, const Polyline<T>& pol2){
    return !(pol1 == pol2);
}

export template<typename T>
std::ostream& operator<<(std::ostream& os, const Polyline<T>& pol){
    for (std::size_t i = 0; i < pol.get_amount(); i++)
    {
        os << i << " : " << pol[i] << "; ";
    }
    return os;
}