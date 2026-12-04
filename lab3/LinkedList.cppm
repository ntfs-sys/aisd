export module LinkedList;
import Node;
import std;

export template <typename T>
class LinkedList {
public:
    LinkedList() noexcept : head_(nullptr), tail_(nullptr), size_(0) {}

    LinkedList(std::size_t count, const T& min_value, const T& max_value, unsigned int seed)
        : head_(nullptr), tail_(nullptr), size_(0) {
        if (min_value > max_value) {
            throw std::invalid_argument("min_value must not exceed max_value");
        }
        std::mt19937 generator(seed);
        for (std::size_t i = 0; i < count; ++i) {
            if constexpr (std::integral<T> && !std::same_as<T, bool>) {
                std::uniform_int_distribution<long long> dist(
                    static_cast<long long>(min_value),
                    static_cast<long long>(max_value)
                );
                push_tail(static_cast<T>(dist(generator)));
            } else if constexpr (std::floating_point<T>) {
                std::uniform_real_distribution<double> dist(
                    static_cast<double>(min_value),
                    static_cast<double>(max_value)
                );
                push_tail(static_cast<T>(dist(generator)));
            } else {
                push_tail(min_value);
            }
        }
    }

    LinkedList(const LinkedList& other) : head_(nullptr), tail_(nullptr), size_(0) {
        copy_from(other);
    }

    LinkedList& operator=(const LinkedList& other) {
        if (this != &other) {
            clear();
            copy_from(other);
        }
        return *this;
    }

    ~LinkedList() {
        clear();
    }

    std::size_t size() const noexcept {
        return size_;
    }

    bool empty() const noexcept {
        return size_ == 0;
    }

    void clear() noexcept {
        while (size_ > 0) {
            pop_head();
        }
    }

    void push_head(const T& value) {
        auto* node = new Node<T>{value, nullptr};
        if (empty()) {
            node->next = node;
            head_ = node;
            tail_ = node;
        } else {
            node->next = head_;
            head_ = node;
            tail_->next = head_;
        }
        ++size_;
    }

    void push_tail(const T& value) {
        auto* node = new Node<T>{value, nullptr};
        if (empty()) {
            node->next = node;
            head_ = node;
            tail_ = node;
        } else {
            node->next = head_;
            tail_->next = node;
            tail_ = node;
        }
        ++size_;
    }

    void push_head(const LinkedList& other) {
        if (other.empty()) {
            return;
        }
        if (this == &other) {
            LinkedList copy(other);
            push_head(copy);
            return;
        }
        const Node<T>* current = other.head_;
        for (std::size_t i = 0; i < other.size_; ++i) {
            push_tail_before_insert(current->value);
            current = current->next;
        }
        // Переносим скопированные элементы в начало в исходном порядке
        LinkedList temp;
        current = other.head_;
        for (std::size_t i = 0; i < other.size_; ++i) {
            temp.push_tail(current->value);
            current = current->next;
        }
        for (std::size_t i = temp.size_; i > 0; --i) {
            push_head(temp[static_cast<long long>(i - 1)]);
        }
    }

    void push_tail(const LinkedList& other) {
        if (other.empty()) {
            return;
        }
        if (this == &other) {
            LinkedList copy(other);
            push_tail(copy);
            return;
        }
        const Node<T>* current = other.head_;
        for (std::size_t i = 0; i < other.size_; ++i) {
            push_tail(current->value);
            current = current->next;
        }
    }

    void pop_head() {
        if (empty()) {
            throw std::out_of_range("Cannot pop_head from an empty list");
        }
        Node<T>* old_head = head_;
        if (size_ == 1) {
            head_ = nullptr;
            tail_ = nullptr;
        } else {
            head_ = head_->next;
            tail_->next = head_;
        }
        delete old_head;
        --size_;
    }

    void pop_tail() {
        if (empty()) {
            throw std::out_of_range("Cannot pop_tail from an empty list");
        }
        if (size_ == 1) {
            delete tail_;
            head_ = nullptr;
            tail_ = nullptr;
            --size_;
            return;
        }
        Node<T>* current = head_;
        while (current->next != tail_) {
            current = current->next;
        }
        current->next = head_;
        delete tail_;
        tail_ = current;
        --size_;
    }

    std::size_t delete_node(const T& target) {
        if (empty()) {
            return 0;
        }
        std::size_t removed_count = 0;
        std::size_t initial_size = size_;
        Node<T>* prev = tail_;
        Node<T>* current = head_;

        for (std::size_t i = 0; i < initial_size; ++i) {
            if (current->value == target) {
                Node<T>* to_delete = current;
                if (size_ == 1) {
                    delete to_delete;
                    head_ = nullptr;
                    tail_ = nullptr;
                    --size_;
                    ++removed_count;
                    break;
                }
                prev->next = current->next;
                if (current == head_) {
                    head_ = current->next;
                }
                if (current == tail_) {
                    tail_ = prev;
                }
                current = current->next;
                delete to_delete;
                --size_;
                ++removed_count;
            } else {
                prev = current;
                current = current->next;
            }
        }
        return removed_count;
    }

    T& operator[](long long index) {
        return const_cast<T&>(std::as_const(*this)[index]);
    }

    const T& operator[](long long index) const {
        if (empty()) {
            throw std::out_of_range("Index access on an empty list");
        }
        const long long n = static_cast<long long>(size_);
        long long normalized = index % n;
        if (normalized < 0) {
            normalized += n;
        }
        const Node<T>* current = head_;
        for (long long i = 0; i < normalized; ++i) {
            current = current->next;
        }
        return current->value;
    }

    friend std::ostream& operator<<(std::ostream& os, const LinkedList<T>& list) {
        os << "[";
        if (!list.empty()) {
            const Node<T>* current = list.head_;
            for (std::size_t i = 0; i < list.size_; ++i) {
                if (i > 0) {
                    os << " -> ";
                }
                os << current->value;
                current = current->next;
            }
        }
        os << "]";
        return os;
    }

    void bubble_sort_values(std::size_t& comparisons, std::size_t& copies) {
    if (size_ < 2 || head_ == nullptr) {
        return;
    }
    for (std::size_t i = 0; i + 1 < size_; ++i) {
        bool swapped = false;
        Node<T>* current = head_;
        for (std::size_t j = 0; j + 1 < size_ - i; ++j) {
            ++comparisons;
            if (current->value > current->next->value) {
                const T temp = current->value;
                current->value = current->next->value;
                current->next->value = temp;
                copies += 3;
                swapped = true;
            }
            current = current->next;
        }
        if (!swapped) {
            break;
        }
    }
}
private:
    Node<T>* head_;
    Node<T>* tail_;
    std::size_t size_;

    void copy_from(const LinkedList& other) {
        if (other.empty()) {
            return;
        }
        const Node<T>* current = other.head_;
        for (std::size_t i = 0; i < other.size_; ++i) {
            push_tail(current->value);
            current = current->next;
        }
    }
};