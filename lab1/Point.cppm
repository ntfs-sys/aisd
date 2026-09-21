export module Point;
import std;

static constexpr double eps = 1e-9;

export template<typename T>
struct Point
{
    T x,y;


};

export template<typename T>
bool almost_equal(T one, T two){
    if constexpr (std::is_integral_v<T>)
    {
        return one==two;
    }
    return std::abs(one - two) < eps;
}

export template<typename T>
bool operator==(const Point<T>& pint1, const Point<T>& pint2){
    if (!almost_equal(pint1.x, pint2.x))
    {
        return false;
    }
    if (!almost_equal(pint1.y, pint2.y))
    {
        return false;
    }
    return true;
}

export template<typename T>
bool operator!=(const Point<T>& pint1, const Point<T>& pint2){
    return ! (pint1 == pint2);
}

export template<typename T>
std::ostream& operator<<(std::ostream& os, const Point<T>& pint){
    
    os << '[' << pint.x << ','<< pint.y << ']';
    
    return os;
}