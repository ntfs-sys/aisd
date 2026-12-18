import LinkedList;
import std;

struct Stats {
    std::size_t comparisons = 0;
    std::size_t copies = 0;
};

namespace {

void swap_vals(int& a, int& b, std::size_t& copies) {
    std::swap(a, b);
    copies += 3;
}

Stats bubble_sort(std::vector<int>& data) {
    Stats st;
    LinkedList<int> list;
    for (int v : data) {
        list.push_tail(v);
        ++st.copies;
    }

    list.bubble_sort_values(st.comparisons, st.copies);
    list.copy_to(data, st.copies);
    return st;
}


Stats shaker_sort(std::vector<int>& data) {
    Stats st;
    if (data.size() < 2) return st;

    std::size_t left = 0, right = data.size() - 1;
    while (left < right) {
        std::size_t last_swap = left;
        for (std::size_t i = left; i < right; ++i) {
            ++st.comparisons;
            if (data[i] > data[i + 1]) {
                swap_vals(data[i], data[i + 1], st.copies);
                last_swap = i;
            }
        }
        right = last_swap;

        for (std::size_t i = right; i > left; --i) {
            ++st.comparisons;
            if (data[i - 1] > data[i]) {
                swap_vals(data[i - 1], data[i], st.copies);
                last_swap = i;
            }
        }
        left = last_swap;
    }
    return st;
}

void quick_impl(std::vector<int>& data, long long low, long long high, Stats& st) {
    if (low >= high) return;

    int pivot = data[low + (high - low) / 2];
    ++st.copies;

    long long i = low, j = high;
    while (i <= j) {
        while (++st.comparisons, data[i] < pivot) ++i;
        while (++st.comparisons, data[j] > pivot) --j;
        if (i <= j) {
            swap_vals(data[i], data[j], st.copies);
            ++i;
            --j;
        }
    }

    quick_impl(data, low, j, st);
    quick_impl(data, i, high, st);
}

Stats quick_sort(std::vector<int>& data) {
    Stats st;
    if (!data.empty())
        quick_impl(data, 0, static_cast<long long>(data.size()) - 1, st);
    return st;
}

std::vector<int> make_sorted(std::size_t n) {
    std::vector<int> arr(n);
    std::iota(arr.begin(), arr.end(), 0);
    return arr;
}

std::vector<int> make_reversed(std::size_t n) {
    std::vector<int> arr(n);
    for (std::size_t i = 0; i < n; ++i)
        arr[i] = static_cast<int>(n - i);
    return arr;
}

std::vector<int> make_random(std::size_t n, std::mt19937& rng) {
    std::uniform_int_distribution<int> dist(-1000000, 1000000);
    std::vector<int> arr(n);
    for (auto& v : arr) v = dist(rng);
    return arr;
}

} // namespace

int main() {
    const std::vector<std::size_t> sizes = {1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 25000, 50000};
    constexpr unsigned seed = 20261203U;
    constexpr std::size_t trials = 100;

    std::cout << "algorithm,case,n,avg_comparisons,avg_copies\n";

    struct SortInfo {
        std::string name;
        Stats (*func)(std::vector<int>&);
    };

    const std::vector<SortInfo> sorts = {
        {"bubble", bubble_sort},
        {"shaker", shaker_sort},
        {"quick", quick_sort}
    };

    for (const auto& [name, sort_func] : sorts) {
        for (std::size_t n : sizes) {
            std::mt19937 rng(seed + static_cast<unsigned>(n));

            // Random case (averaged)
            long double sum_cmp = 0, sum_cpy = 0;
            for (std::size_t t = 0; t < trials; ++t) {
                auto sample = make_random(n, rng);
                auto st = sort_func(sample);
                sum_cmp += st.comparisons;
                sum_cpy += st.copies;
            }
            std::cout << name << ",random," << n << ","
                      << (sum_cmp / trials) << "," << (sum_cpy / trials) << "\n";

            // Sorted case
            {
                auto sample = make_sorted(n);
                auto st = sort_func(sample);
                std::cout << name << ",sorted," << n << ","
                          << st.comparisons << "," << st.copies << "\n";
            }

            // Reversed case
            {
                auto sample = make_reversed(n);
                auto st = sort_func(sample);
                std::cout << name << ",reversed," << n << ","
                          << st.comparisons << "," << st.copies << "\n";
            }
        }
    }
    return 0;
}
