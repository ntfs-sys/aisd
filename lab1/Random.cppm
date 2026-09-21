export module Random;
import std;

namespace detail {

template <typename> struct is_complex : std::false_type {};
template <typename R> struct is_complex<std::complex<R>> : std::true_type {};

template <typename T>
inline constexpr bool is_complex_v = is_complex<T>::value;

} // namespace detail

export template<typename T>
T random_value(T min, T max) {
    static std::mt19937_64 gen(std::random_device{}());

    if constexpr (detail::is_complex_v<T>) {
        using R = typename T::value_type;
        std::uniform_real_distribution<R> re(min.real(), max.real());
        std::uniform_real_distribution<R> im(min.imag(), max.imag());
        return T{ re(gen), im(gen) };
    } else if constexpr (std::is_integral_v<T>) {
        return std::uniform_int_distribution<T>(min, max)(gen);
    } else {
        return std::uniform_real_distribution<T>(min, max)(gen);
    }
}