export module Node;
import std;

export template<typename T>
struct Node {
    T value;
    Node* next;

    Node(const T& val, Node* nxt = nullptr)
        : value(val), next(nxt) {}
};
