#ifndef LINKED_LIST_HPP
#define LINKED_LIST_HPP

#include <cstddef>
#include <iostream>
#include <string>

struct Candidate {
    int id = 0;
    std::string namaPelapor;
    std::string kategori;
    std::string kodeUnit;
    double kesesuaianPersen = -1.0;
    int tingkatKeparahan = -1;
    int dampakMasyarakat = -1;
    int urgensiPenanganan = -1;
    std::string statusData;
    std::string dataOrigin;
    int seed = 42;
    double skorM1 = 0.0;
    double skorM2 = 0.0;
    double skorAkhir = 0.0;
};

struct Node {
    Candidate data;
    Node* next;
    explicit Node(const Candidate& c) : data(c), next(nullptr) {}
};

class LinkedList {
public:
    LinkedList();
    ~LinkedList();

    LinkedList(const LinkedList&) = delete;
    LinkedList& operator=(const LinkedList&) = delete;

    Node* getHead() const;
    Node*& headRef();
    bool isEmpty() const;
    std::size_t count() const;

    Node* findById(int id) const;
    bool containsId(int id) const;

    bool insertBack(const Candidate& c);
    bool insertFront(const Candidate& c);

    bool updateById(int id, const Candidate& updated);
    bool deleteById(int id);

    void clear();
    void display(std::ostream& os) const;

private:
    Node* head_;
};

void printCandidate(std::ostream& os, const Candidate& c);

#endif
