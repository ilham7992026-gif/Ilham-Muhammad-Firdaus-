#include "stack.hpp"

#include <iostream>

ActionStack::ActionStack() : top_(nullptr), size_(0) {}

ActionStack::~ActionStack() {
    clear();
}

void ActionStack::push(const std::string& aksi) {
    StackNode* node = new StackNode(aksi);
    node->next = top_;
    top_ = node;
    ++size_;
}

bool ActionStack::pop(std::string& out) {
    if (top_ == nullptr) return false;
    StackNode* node = top_;
    out = node->aksi;
    top_ = node->next;
    delete node;
    --size_;
    return true;
}

bool ActionStack::isEmpty() const {
    return top_ == nullptr;
}

int ActionStack::size() const {
    return size_;
}

void ActionStack::clear() {
    while (top_ != nullptr) {
        StackNode* nextNode = top_->next;
        delete top_;
        top_ = nextNode;
    }
    size_ = 0;
}

void ActionStack::display(std::ostream& os) const {
    if (top_ == nullptr) {
        os << "(riwayat kosong)\n";
        return;
    }
    const StackNode* cur = top_;
    int i = 1;
    while (cur != nullptr) {
        os << i << ". " << cur->aksi << "\n";
        cur = cur->next;
        ++i;
    }
}
