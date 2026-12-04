export module Node;
import std;

export template<typename T>
struct Node{
    T value;
    Node* next;
};