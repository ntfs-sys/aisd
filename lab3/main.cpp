import LinkedList;
import std;

struct stats {
    std::size_t comparison_count = 0;
    std::size_t copy_count = 0;
};

namespace {

void swap_ints(int& lhs, int& rhs, std::size_t& copies) {
    const int temp = lhs;
    lhs = rhs;
    rhs = temp;
    copies += 3;
}

stats bubble_sort(std::vector<int>& data) {
    stats result;
    LinkedList<int> list;
    for (std::size_t i = 0; i < data.size(); ++i) {
        list.push_tail(data[i]);
        ++result.copy_count;
    }

    list.bubble_sort_values(result.comparison_count, result.copy_count);

    for (std::size_t i = 0; i < data.size(); ++i) {
        data[i] = list[static_cast<long long>(i)];
        ++result.copy_count;
    }
    return result;
}

stats cocktail_shaker_sort(std::vector<int>& data) {
    stats result;
    if (data.size() < 2) {
        return result;
    }

    std::size_t left = 0;
    std::size_t right = data.size() - 1;
    bool swapped = true;

    while (left < right && swapped) {
        swapped = false;
        for (std::size_t i = left; i < right; ++i) {
            ++result.comparison_count;
            if (data[i] > data[i + 1]) {
                swap_ints(data[i], data[i + 1], result.copy_count);
                swapped = true;
            }
        }
        --right;

        if (!swapped) {
            break;
        }

        swapped = false;
        for (std::size_t i = right; i > left; --i) {
            ++result.comparison_count;
            if (data[i - 1] > data[i]) {
                swap_ints(data[i - 1], data[i], result.copy_count);
                swapped = true;
            }
        }
        ++left;
    }

    return result;
}

std::size_t partition_hoare(std::vector<int>& data, std::size_t low, std::size_t high, stats& result) {
    const std::size_t mid = low + (high - low) / 2;
    const int pivot = data[mid];
    ++result.copy_count;

    std::size_t i = low;
    std::size_t j = high;

    while (true) {
        while (true) {
            ++result.comparison_count;
            if (data[i] < pivot) {
                ++i;
            } else {
                break;
            }
        }
        while (true) {
            ++result.comparison_count;
            if (data[j] > pivot) {
                --j;
            } else {
                break;
            }
        }
        if (i >= j) {
            return j;
        }
        swap_ints(data[i], data[j], result.copy_count);
        ++i;
        --j;
    }
}

void quick_sort_impl(std::vector<int>& data, std::size_t low, std::size_t high, stats& result) {
    if (low >= high) {
        return;
    }
    const std::size_t split = partition_hoare(data, low, high, result);
    quick_sort_impl(data, low, split, result);
    quick_sort_impl(data, split + 1, high, result);
}

stats quick_sort(std::vector<int>& data) {
    stats result;
    if (data.size() < 2) {
        return result;
    }
    quick_sort_impl(data, 0, data.size() - 1, result);
    return result;
}

std::vector<int> make_sorted(std::size_t n) {
    std::vector<int> arr(n);
    for (std::size_t i = 0; i < n; ++i) {
        arr[i] = static_cast<int>(i);
    }
    return arr;
}

std::vector<int> make_reversed(std::size_t n) {
    std::vector<int> arr(n);
    for (std::size_t i = 0; i < n; ++i) {
        arr[i] = static_cast<int>(n - i);
    }
    return arr;
}

std::vector<int> make_random(std::size_t n, std::mt19937& rng) {
    std::uniform_int_distribution<int> dist(-1000000, 1000000);
    std::vector<int> arr(n);
    for (std::size_t i = 0; i < n; ++i) {
        arr[i] = dist(rng);
    }
    return arr;
}

} // namespace

int main() {
    const std::vector<std::size_t> sizes = {
        1000, 2000, 3000, 4000, 5000, 6000, 7000, 8000, 9000, 10000, 25000, 50000
    };
    constexpr unsigned int seed = 20261203U;
    constexpr std::size_t trials = 100;

    std::cout << "algorithm,case,n,avg_comparisons,avg_copies\n";

    const std::vector<std::string> names = {"bubble", "shaker", "quick"};
    using SortFn = stats(*)(std::vector<int>&);
    const std::vector<SortFn> sorts = {bubble_sort, cocktail_shaker_sort, quick_sort};

    for (std::size_t s = 0; s < sorts.size(); ++s) {
        for (std::size_t idx = 0; idx < sizes.size(); ++idx) {
            const std::size_t n = sizes[idx];

            std::mt19937 rng(seed + static_cast<unsigned int>(n));
            long double sum_cmp = 0.0L;
            long double sum_cpy = 0.0L;
            for (std::size_t t = 0; t < trials; ++t) {
                std::vector<int> sample = make_random(n, rng);
                const stats st = sorts[s](sample);
                sum_cmp += static_cast<long double>(st.comparison_count);
                sum_cpy += static_cast<long double>(st.copy_count);
            }
            std::cout << names[s] << ",random," << n << ","
                      << (sum_cmp / static_cast<long double>(trials)) << ","
                      << (sum_cpy / static_cast<long double>(trials)) << "\n";

            {
                std::vector<int> sample = make_sorted(n);
                const stats st = sorts[s](sample);
                std::cout << names[s] << ",sorted," << n << ","
                          << st.comparison_count << "," << st.copy_count << "\n";
            }

            {
                std::vector<int> sample = make_reversed(n);
                const stats st = sorts[s](sample);
                std::cout << names[s] << ",reversed," << n << ","
                          << st.comparison_count << "," << st.copy_count << "\n";
            }
        }
    }

    return 0;
}