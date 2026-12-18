export module LinkedList;
import Node;
import std;

export template <typename T>
class LinkedList {
public:
    LinkedList() noexcept : head_(nullptr), tail_(nullptr), size_(0) {}

    LinkedList(std::size_t count, const T& min_value, const T& max_value, unsigned int seed)
        : LinkedList() {
        if (min_value > max_value) {
            throw std::invalid_argument("min_value must not exceed max_value");
        }
        std::mt19937 generator(seed);
        for (std::size_t i = 0; i < count; ++i) {
            if constexpr (std::integral<T> && !std::same_as<T, bool>) {
                std::uniform_int_distribution<long long> dist(min_value, max_value);
                push_tail(static_cast<T>(dist(generator)));
            } else if constexpr (std::floating_point<T>) {
                std::uniform_real_distribution<double> dist(min_value, max_value);
                push_tail(static_cast<T>(dist(generator)));
            } else {
                push_tail(min_value);
            }
        }
    }

    LinkedList(const LinkedList& other) : LinkedList() {
        push_tail(other);
    }

    LinkedList& operator=(const LinkedList& other) {
        if (this != &other) {
            clear();
            push_tail(other);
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
        if (empty()) {
            init_first_node(value);
            return;
        }
        head_ = new Node<T>{value, head_};
        tail_->next = head_;
        ++size_;
    }

    void push_tail(const T& value) {
        if (empty()) {
            init_first_node(value);
            return;
        }
        tail_->next = new Node<T>{value, head_};
        tail_ = tail_->next;
        ++size_;
    }

    void push_head(const LinkedList& other) {
        if (other.empty()) {
            return;
        }
        LinkedList temp(other);
        if (empty()) {
            head_ = temp.head_;
            tail_ = temp.tail_;
        } else {
            temp.tail_->next = head_;
            head_ = temp.head_;
            tail_->next = head_;
        }
        size_ += temp.size_;
        temp.head_ = nullptr;
        temp.tail_ = nullptr;
        temp.size_ = 0;
    }

    void push_tail(const LinkedList& other) {
        const std::size_t count = other.size_;
        const Node<T>* current = other.head_;
        for (std::size_t i = 0; i < count; ++i) {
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
            pop_head();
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
        const std::size_t initial_size = size_;
        Node<T>* prev = tail_;
        Node<T>* current = head_;

        for (std::size_t i = 0; i < initial_size; ++i) {
            if (current->value == target) {
                if (size_ == 1) {
                    pop_head();
                    ++removed_count;
                    break;
                }
                Node<T>* to_delete = current;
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

    void bubble_sort_values(std::size_t& comparisons, std::size_t& copies) {
        if (size_ < 2) return;

        for (std::size_t i = 0; i + 1 < size_; ++i) {
            Node<T>* curr = head_;
            const std::size_t steps = size_ - 1 - i;
            for (std::size_t j = 0; j < steps; ++j) {
                ++comparisons;
                if (curr->value > curr->next->value) {
                    std::swap(curr->value, curr->next->value);
                    copies += 3;
                }
                curr = curr->next;
            }
        }
    }

    void copy_to(std::vector<T>& out, std::size_t& copies) const {
        out.resize(size_);
        const Node<T>* curr = head_;
        for (std::size_t i = 0; i < size_; ++i) {
            out[i] = curr->value;
            ++copies;
            curr = curr->next;
        }
    }

    T& operator[](long long index) {
        if (empty()) {
            throw std::out_of_range("Index access on an empty list");
        }

        const long long n = static_cast<long long>(size_);
        long long normalized = index % n;
        if (normalized < 0) {
            normalized += n;
        }

        Node<T>* current = head_;
        for (long long i = 0; i < normalized; ++i) {
            current = current->next;
        }

        return current->value;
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

private:
    Node<T>* head_;
    Node<T>* tail_;
    std::size_t size_;

    void init_first_node(const T& value) {
        head_ = tail_ = new Node<T>(value);
        head_->next = head_;
        size_ = 1;
    }
};
