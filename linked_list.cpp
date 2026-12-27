#include <cassert>
#include <iostream>
#include <vector>

struct Node {
    int value;
    Node* next;
    explicit Node(int v, Node* n = nullptr) : value(v), next(n) {}
};

class SinglyLinkedList {
private:
    Node* head_ = nullptr;
    std::size_t size_ = 0;

public:
    ~SinglyLinkedList() {
        while (head_ != nullptr) {
            Node* tmp = head_;
            head_ = head_->next;
            delete tmp;
        }
    }

    SinglyLinkedList() = default;
    SinglyLinkedList(const SinglyLinkedList&) = delete;
    SinglyLinkedList& operator=(const SinglyLinkedList&) = delete;

    void push_front(int value) {
        head_ = new Node(value, head_);
        ++size_;
    }

    void push_back(int value) {
        auto* node = new Node(value);
        if (head_ == nullptr) {
            head_ = node;
        } else {
            Node* cur = head_;
            while (cur->next != nullptr) cur = cur->next;
            cur->next = node;
        }
        ++size_;
    }

    bool remove_value(int value) {
        Node* prev = nullptr;
        Node* cur = head_;
        while (cur != nullptr) {
            if (cur->value == value) {
                if (prev == nullptr) head_ = cur->next;
                else prev->next = cur->next;
                delete cur;
                --size_;
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    void reverse() {
        Node* prev = nullptr;
        Node* cur = head_;
        while (cur != nullptr) {
            Node* nxt = cur->next;
            cur->next = prev;
            prev = cur;
            cur = nxt;
        }
        head_ = prev;
    }

    std::size_t size() const { return size_; }

    std::vector<int> to_vector() const {
        std::vector<int> out;
        out.reserve(size_);
        for (Node* cur = head_; cur != nullptr; cur = cur->next) {
            out.push_back(cur->value);
        }
        return out;
    }
};

int main() {
    SinglyLinkedList list;
    list.push_back(20);
    list.push_front(10);
    list.push_back(30);
    assert((list.to_vector() == std::vector<int>{10, 20, 30}));
    assert(list.size() == 3);

    assert(list.remove_value(20) == true);
    assert(list.remove_value(99) == false);
    assert((list.to_vector() == std::vector<int>{10, 30}));

    list.reverse();
    assert((list.to_vector() == std::vector<int>{30, 10}));

    std::cout << "linked_list tests passed (size=" << list.size() << ")\n";
    return 0;
}
