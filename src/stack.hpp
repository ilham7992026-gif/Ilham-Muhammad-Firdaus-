#ifndef STACK_HPP
#define STACK_HPP

#include "linked_list.hpp"

#include <string>

// Item aksi untuk Stack LIFO (riwayat/undo sederhana).
// actionType: "TAMBAH", "HAPUS", "UBAH", "LAIN"
struct ActionItem {
    std::string actionType;
    std::string description;
    Candidate before; // snapshot sebelum aksi (untuk undo UBAH/HAPUS)
    Candidate after;  // snapshot sesudah aksi (untuk undo TAMBAH/UBAH)
    bool hasBefore = false;
    bool hasAfter = false;
};

struct StackNode {
    ActionItem aksi;
    StackNode* next;
    explicit StackNode(const ActionItem& a) : aksi(a), next(nullptr) {}
};

// Stack manual (LIFO) berbasis node pointer.
// Mendukung fixed capacity opsional untuk menunjukkan pemeriksaan overflow.
class ActionStack {
public:
    explicit ActionStack(int capacity = 100);
    ~ActionStack();
    ActionStack(const ActionStack&) = delete;
    ActionStack& operator=(const ActionStack&) = delete;

    bool push(const ActionItem& aksi); // false jika overflow (capacity penuh)
    bool pop(ActionItem& out);          // false jika underflow/kosong
    bool peek(ActionItem& out) const;   // false jika kosong
    bool isEmpty() const;
    bool isFull() const;
    int size() const;
    int capacity() const;
    void clear();
    void display(std::ostream& os) const;

private:
    StackNode* top_;
    int size_;
    int capacity_;
};

ActionItem makeAction(const std::string& type, const std::string& desc);

#endif
