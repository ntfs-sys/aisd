export module Random;
import std;

// 1. Перегрузка для целочисленных типов
export template<typename T>
std::enable_if_t<std::is_integral_v<T>, T> random_value(T min, T max) {
    static std::mt19937 gen(std::random_device{}());
    std::uniform_int_distribution<T> dist(min, max);
    return dist(gen);
}

// 2. Перегрузка для вещественных типов (float, double)
export template<typename T>
std::enable_if_t<std::is_floating_point_v<T>, T> random_value(T min, T max) {
    static std::mt19937 gen(std::random_device{}());
    std::uniform_real_distribution<T> dist(min, max);
    return dist(gen);
}

// 3. Перегрузка для std::complex
export template<typename T>
T random_value(T min, T max) {
    using U = typename T::value_type;
    static std::mt19937 gen(std::random_device{}());
    std::uniform_real_distribution<U> dist(min.real(), max.real());
    return T{dist(gen), dist(gen)};
}
