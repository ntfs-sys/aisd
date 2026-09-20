export module Random;
import std;

namespace detail {

template <typename> struct is_complex : std::false_type {};
template <typename R> struct is_complex<std::complex<R>> : std::true_type {};

template <typename T>
inline constexpr bool is_complex_v = is_complex<T>::value;

} // namespace detail

// 1. целые
export template<typename T>
std::enable_if_t<std::is_integral_v<T>, T> random_value(T min, T max) {
    static std::mt19937_64 gen(std::random_device{}());
    std::uniform_int_distribution<T> dist(min, max);
    return dist(gen);
}

// 2. вещественные
export template<typename T>
std::enable_if_t<std::is_floating_point_v<T>, T> random_value(T min, T max) {
    static std::mt19937_64 gen(std::random_device{}());
    std::uniform_real_distribution<T> dist(min, max);
    return dist(gen);
}

// 3. комплексные
export template<typename T>
    requires detail::is_complex_v<T>
T random_value(T min, T max) {
    using R = typename T::value_type;
    static std::mt19937_64 gen(std::random_device{}());
    std::uniform_real_distribution<R> re(min.real(), max.real());
    std::uniform_real_distribution<R> im(min.imag(), max.imag());
    return T{ re(gen), im(gen) };
}