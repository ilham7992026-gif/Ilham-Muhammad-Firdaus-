#ifndef IO_UTILS_HPP
#define IO_UTILS_HPP

#include "linked_list.hpp"

#include <string>
#include <vector>

struct LoadReport {
    int totalRows = 0;
    int loaded = 0;
    int skipped = 0;
    bool ok = false; // true bila load sukses dan data aktif boleh dipakai
    std::vector<std::string> errors;
};

std::string trim(const std::string& s);
bool parseIntStrict(const std::string& s, int& out);
bool parseDoubleStrict(const std::string& s, double& out);
std::vector<std::string> splitCsvLine(const std::string& line);

Candidate makeEmptyCandidate();
bool validateAndNormalize(Candidate& c, std::string& reason);
bool parseCandidateRow(const std::vector<std::string>& cols, Candidate& out, std::string& reason);

// Transactional load: baca & validasi ke struktur sementara dulu.
// Hanya mengganti isi `list` jika seluruh baris valid (tanpa error).
LoadReport loadCsvToList(const std::string& path, LinkedList& list, std::size_t expectedCount);
std::string statusReason(const Candidate& c);
bool saveCsvFromList(const std::string& path, const LinkedList& list, std::string& err);

#endif
