#ifndef ALGORITHMS_HPP
#define ALGORITHMS_HPP

#include "linked_list.hpp"

#include <string>
#include <vector>

struct RankingResult {
    std::vector<Candidate> valid;
    int totalValid = 0;
    int totalIncomplete = 0;
    int totalInvalid = 0;
};

// Call stack nyata: mainMenu/runMenu -> showRanking -> buildRanking -> calculateScores
RankingResult buildRanking(const LinkedList& list);
void showRanking(const LinkedList& list, std::ostream& os);

void selectionSortRanking(std::vector<Candidate>& arr);

Node* linearSearchById(LinkedList& list, int id);
const Node* linearSearchByIdConst(const LinkedList& list, int id);
void linearSearchByKategori(const LinkedList& list, const std::string& keyword, std::ostream& os);

double calculateScores(Candidate& c, double minKes, double maxKes, double minDampak, double maxDampak);
void calculateScoresForAll(LinkedList& list);

#endif
