#include "stack.hpp"

#include <iostream>

ActionStack::ActionStack(int capacity) : top_(nullptr), size_(0), capacity_(capacity) {
    if (capacity_ < 0) capacity_ = 0;
}

ActionStack::~ActionStack() {
    clear();
}

bool ActionStack::push(const ActionItem& aksi) {
    if (capacity_ > 0 && size_ >= capacity_) {
        return false; // overflow: kapasitas penuh
    }
    StackNode* node = new StackNode(aksi);
    node->next = top_;
    top_ = node;
    ++size_;
    return true;
}

bool ActionStack::pop(ActionItem& out) {
    if (top_ == nullptr) return false; // underflow/kosong
    StackNode* node = top_;
    out = node->aksi;
    top_ = node->next;
    delete node;
    --size_;
    return true;
}

bool ActionStack::peek(ActionItem& out) const {
    if (top_ == nullptr) return false;
    out = top_->aksi;
    return true;
}

bool ActionStack::isEmpty() const {
    return top_ == nullptr;
}

bool ActionStack::isFull() const {
    return capacity_ > 0 && size_ >= capacity_;
}

int ActionStack::size() const {
    return size_;
}

int ActionStack::capacity() const {
    return capacity_;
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
        os << i << ". [" << cur->aksi.actionType << "] " << cur->aksi.description << "\n";
        cur = cur->next;
        ++i;
    }
}

ActionItem makeAction(const std::string& type, const std::string& desc) {
    ActionItem a;
    a.actionType = type;
    a.description = desc;
    a.hasBefore = false;
    a.hasAfter = false;
    return a;
}
