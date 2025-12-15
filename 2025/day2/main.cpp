#include <iostream>
#include <fstream>
#include <vector>
#include <unordered_set>
#include <string>

void pairHalf(std::vector<unsigned long long>& invalid_ids, std::string& range);
void pairAny(std::unordered_set<unsigned long long>& invalid_ids, std::string& range);
std::string getHalf(std::string& str);

int main(void) {
    const std::string filename {"input.txt"};
    std::fstream fs{filename};
    if (!fs.is_open()) {
        std::cerr << "Error opening file " << filename << '\n';
        return EXIT_FAILURE;
    }

    std::vector<unsigned long long> invalid_ids_half;
    std::unordered_set<unsigned long long> invalid_ids_any;

    for (std::string buf; std::getline(fs, buf, ',');) {
        pairHalf(invalid_ids_half, buf);
        pairAny(invalid_ids_any, buf);
    }

    unsigned long long total_half {0};
    for (auto id : invalid_ids_half)
        total_half += static_cast<unsigned long long>(id);

    unsigned long long total_any {0};
    for (auto id : invalid_ids_any)
        total_any += static_cast<unsigned long long>(id);

    std::cout << "total halfs: " << total_half << '\n';
    std::cout << "total any: " << total_any << '\n';
    return EXIT_SUCCESS;
}

void pairHalf(std::vector<unsigned long long>& invalid_ids, std::string& range) {
    if (range.empty()) return;
    std::string start {range.substr(0, range.find('-'))};
    std::string start_half {getHalf(start)};
    unsigned long long end {std::stoull(range.substr(range.find("-") + 1))};

    unsigned long long invalid_id {std::stoull(start_half + start_half)};

    while (invalid_id <= end) {
        std::cout << range << '\n'
            << "invalid id: " << invalid_id << '\n';
        if (invalid_id <= end && invalid_id >= std::stoull(start))
            invalid_ids.push_back(invalid_id);
        else if (invalid_id > end)
            return;
        unsigned long long half {std::stoull(start_half)};
        start_half = std::to_string(++half);
        invalid_id = std::stoull(start_half + start_half);

        std::cout << "vector size: " << invalid_ids.size() << '\n'
            << "----" << '\n';
    }
}

std::string getHalf(std::string& str) {
    if (str.size() == 1) return "0";
    return std::string {str.substr(0, str.size()/2)};

}

void pairAny(std::unordered_set<unsigned long long>& invalid_ids, std::string& range) {
    if (range.empty()) return;
    unsigned long long start {std::stoull(range.substr(0, range.find('-')))};
    unsigned long long end {std::stoull(range.substr(range.find("-") + 1))};

    std::cout << range << '\n';

    for (;start <= end; start++) {
        std::string start_str {std::to_string(start)};
        for (size_t pattern_size {1}; pattern_size <= start_str.size()/2; pattern_size++) {
            if (pattern_size > 1 && start % 2) continue;
            std::string str_pattern {start_str.substr(0, pattern_size)};
            std::string pattern;
            for (size_t i {0}; i < start_str.size() / pattern_size; i++)
                pattern += str_pattern;
            unsigned long long pattern_long {std::stoull(pattern)};
            if (invalid_ids.find(pattern_long) == invalid_ids.end() && pattern_long >= start && pattern_long <= end) {
                invalid_ids.insert(pattern_long);
                std::cout << "pattern: " << pattern << '\n';
            }
        }
    }

    std::cout << "----" << '\n';
}

