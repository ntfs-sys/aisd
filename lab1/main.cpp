import std;
import Point;
import Polyline;

template<typename T>
Polyline<T> trapezoid(const Point<T>& start, T a, T b, T h) {
    Point<T> pts[5] = {
        {start.x,     start.y},
        {start.x,     start.y + h},
        {start.x + a, start.y + h},
        {start.x + b, start.y},
        {start.x,     start.y}
    };
    return Polyline<T>(pts, 5);
}

int main() {
    using T = double;

    // --- Конструкторы ---
    Polyline<T> a(10.0, 10.0, 5);              // по границам и количеству
    std::cout << "a (bounds+amount): " << a << '\n';

    Polyline<T> c(1.0, 1.0);                   // по точке
    std::cout << "c (single point):  " << c << '\n';

    Point<T> raw[3] = {{0.0, 0.0}, {1.0, 1.0}, {2.0, 0.0}};
    Polyline<T> d(raw, 3);                     // по точкам
    std::cout << "d (by points):     " << d << '\n';

    // --- operator[] чтение и запись ---
    std::cout << "a[0] read: " << a[0] << '\n';
    a[0] = {42.0, 42.0};
    std::cout << "a[0] after write: " << a[0] << '\n';

    // --- исключение при неверном индексе ---
    try {
        std::cout << a[1000] << '\n';
    } catch (const std::out_of_range& e) {
        std::cout << "caught: " << e.what() << '\n';
    }

    // --- operator+ (конкатенация) ---
    Polyline<T> ab = a + c;
    std::cout << "a + c (concat):  " << ab << '\n';

    // --- operator+ (ломаная + точка) ---
    Polyline<T> ap = a + Point<T>{7.0, 7.0};
    std::cout << "a + point:       " << ap << '\n';

    // --- operator+ (точка + ломаная) ---
    Polyline<T> pa = Point<T>{7.0, 7.0} + a;
    std::cout << "point + a:       " << pa << '\n';

    // --- длина ---
    std::cout << "length(a) = " << length(a) << '\n';
    std::cout << "length(d) = " << length(d) << '\n';

    // --- сравнение ---
    Polyline<T> a_copy(a);
    std::cout << "a == a_copy: " << (a == a_copy) << '\n';
    try {
        std::cout << "a != c: " << (a != c) << '\n';
    } catch (const std::invalid_argument& e) {
        std::cout << "caught on compare: " << e.what() << '\n';
    }

    // --- копирующее присваивание ---
    Polyline<T> a_assigned(0.0, 0.0);
    a_assigned = a;
    std::cout << "copy-assigned: " << a_assigned << '\n';

    // --- перемещение ---
    Polyline<T> a_moved(std::move(a_copy));
    std::cout << "moved-from amount: " << a_copy.get_amount() << '\n';
    std::cout << "moved-to: " << a_moved << '\n';

    // --- complex ---
    using C = std::complex<double>;
    Polyline<C> pc(C{1.0, 2.0}, C{3.0, 4.0});
    Polyline<C> pc2(C{5.0, 6.0}, C{7.0, 8.0});
    Polyline<C> pcc = pc + pc2;
    std::cout << "complex concat: " << pcc << '\n';
    std::cout << "complex length: " << length(pcc) << '\n';

    // --- задача №2 ---
    Point<T> start{0.0, 0.0};
    Polyline<T> trapez = trapezoid(start, 5.0, 3.0, 2.0);
    std::cout << "trapezoid:        " << trapez << '\n';
    std::cout << "trapezoid length: " << length(trapez) << '\n';

    return 0;
}