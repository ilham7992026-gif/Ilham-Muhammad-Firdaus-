#ifndef STACK_HPP
#define STACK_HPP

#include <string>

struct StackNode {
    std::string aksi;
    StackNode* next;
    explicit StackNode(const std::string& a) : aksi(a), next(nullptr) {}
};

class ActionStack {
public:
    ActionStack();
    ~ActionStack();
    ActionStack(const ActionStack&) = delete;
    ActionStack& operator=(const ActionStack&) = delete;

    void push(const std::string& aksi);
    bool pop(std::string& out);
    bool isEmpty() const;
    int size() const;
    void clear();
    void display(std::ostream& os) const;

private:
    StackNode* top_;
    int size_;
};

#endif
