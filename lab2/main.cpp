import LinkedList;
import std;

int sum_of_digit_squares(int number) {
    int sum = 0;
    while (number > 0) {
        const int digit = number % 10;
        sum += digit * digit;
        number /= 10;
    }
    return sum;
}

bool is_happy_number(int number) {
    if (number <= 0) {
        return false;
    }
    int slow = number;
    int fast = number;
    do {
        slow = sum_of_digit_squares(slow);
        fast = sum_of_digit_squares(sum_of_digit_squares(fast));
    } while (slow != fast);

    return slow == 1;
}

LinkedList<int> build_range_list(int limit) {
    if (limit < 1) {
        throw std::invalid_argument("N must be greater than or equal to 1");
    }
    LinkedList<int> list;
    for (int value = 1; value <= limit; ++value) {
        list.push_tail(value);
    }
    return list;
}

LinkedList<int> filter_unhappy_numbers(const LinkedList<int>& source) {
    LinkedList<int> unhappy_list;
    for (std::size_t i = 0; i < source.size(); ++i) {
        const int value = source[static_cast<long long>(i)];
        if (!is_happy_number(value)) {
            unhappy_list.push_tail(value);
        }
    }
    return unhappy_list;
}

LinkedList<int> extract_happy_numbers(const LinkedList<int>& source) {
    LinkedList<int> happy_list;
    for (std::size_t i = 0; i < source.size(); ++i) {
        const int value = source[static_cast<long long>(i)];
        if (is_happy_number(value)) {
            happy_list.push_tail(value);
        }
    }
    return happy_list;
}

int main() {
    try {
        std::cout << "Enter N (N >= 1): ";
        int n = 0;
        if (!(std::cin >> n)) {
            throw std::invalid_argument("Invalid integer input");
        }

        const LinkedList<int> ordered_numbers = build_range_list(n);
        const LinkedList<int> happy_numbers = extract_happy_numbers(ordered_numbers);
        const LinkedList<int> unhappy_numbers = filter_unhappy_numbers(ordered_numbers);

        std::cout << "Ordered list [1; " << n << "]: " << ordered_numbers << '\n';
        std::cout << "Happy numbers: " << happy_numbers << '\n';
        std::cout << "Unhappy numbers: " << unhappy_numbers << '\n';
    } catch (const std::exception& ex) {
        std::cout << "Error: " << ex.what() << '\n';
        return 1;
    }

    return 0;
}