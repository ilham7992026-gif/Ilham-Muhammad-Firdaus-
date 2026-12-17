#include "linked_list.hpp"

#include <iomanip>

LinkedList::LinkedList() : head_(nullptr) {}

LinkedList::~LinkedList() {
    clear();
}

Node* LinkedList::getHead() const {
    return head_;
}

Node*& LinkedList::headRef() {
    return head_;
}

bool LinkedList::isEmpty() const {
    return head_ == nullptr;
}

std::size_t LinkedList::count() const {
    std::size_t n = 0;
    Node* cur = head_;
    while (cur != nullptr) {
        ++n;
        cur = cur->next;
    }
    return n;
}

Node* LinkedList::findById(int id) const {
    Node* cur = head_;
    while (cur != nullptr) {
        if (cur->data.id == id) {
            return cur;
        }
        cur = cur->next;
    }
    return nullptr;
}

bool LinkedList::containsId(int id) const {
    return findById(id) != nullptr;
}

bool LinkedList::insertBack(const Candidate& c) {
    if (containsId(c.id)) {
        return false;
    }
    Node* node = new Node(c);
    if (head_ == nullptr) {
        head_ = node;
        return true;
    }
    Node* cur = head_;
    while (cur->next != nullptr) {
        cur = cur->next;
    }
    cur->next = node;
    return true;
}

bool LinkedList::insertFront(const Candidate& c) {
    if (containsId(c.id)) {
        return false;
    }
    Node* node = new Node(c);
    node->next = head_;
    head_ = node;
    return true;
}

bool LinkedList::updateById(int id, const Candidate& updated) {
    Node* node = findById(id);
    if (node == nullptr) {
        return false;
    }
    if (updated.id != id && containsId(updated.id)) {
        return false;
    }
    node->data = updated;
    return true;
}

bool LinkedList::deleteById(int id) {
    Node* cur = head_;
    Node* prev = nullptr;
    while (cur != nullptr && cur->data.id != id) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == nullptr) {
        return false;
    }
    if (prev == nullptr) {
        head_ = cur->next;
    } else {
        prev->next = cur->next;
    }
    delete cur;
    cur = nullptr;
    return true;
}

void LinkedList::clear() {
    Node* cur = head_;
    while (cur != nullptr) {
        Node* nextNode = cur->next;
        delete cur;
        cur = nextNode;
    }
    head_ = nullptr;
}

void printCandidate(std::ostream& os, const Candidate& c) {
    os << "id=" << c.id
       << " | nama=" << c.namaPelapor
       << " | kategori=" << c.kategori
       << " | unit=" << c.kodeUnit
       << " | kesesuaian=" << std::fixed << std::setprecision(2) << c.kesesuaianPersen
       << " | parah=" << c.tingkatKeparahan
       << " | dampak=" << c.dampakMasyarakat
       << " | urgensi=" << c.urgensiPenanganan
       << " | status=" << c.statusData;
}

void LinkedList::display(std::ostream& os) const {
    if (head_ == nullptr) {
        os << "(list kosong)\n";
        return;
    }
    const Node* cur = head_;
    while (cur != nullptr) {
        printCandidate(os, cur->data);
        os << '\n';
        cur = cur->next;
    }
}
