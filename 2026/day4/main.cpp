#include <fstream>
#include <iostream>
#include <string>
#include <vector>

std::vector<std::string> ParseBarcodes(std::ifstream& f)
{
    std::vector<std::string> barcodes;
    for (std::string line; std::getline(f, line);) {
        if (line.empty())
            continue;
        barcodes.push_back(line);
    }
    return barcodes;
}

// o??v???y -> 5
//
// ??bg?v??

bool SubstituteWildcardsAndCompare(std::string& pattern, const std::string& group)
{
    for (size_t i { 0 }; i < pattern.size() && i < group.size(); ++i) {
        if (pattern[i] == '?') {
            pattern[i] = group[i];
            continue;
        }
        if (group[i] == '?')
            continue;
        if (pattern[i] != group[i])
            return false;
    }
    return true;
}

bool CheckPatternSize(const std::string& barcode, size_t size)
{
    std::string pattern = barcode.substr(0, size);
    for (size_t group { 1 }; group <= barcode.size() / size; ++group) {
        if (!SubstituteWildcardsAndCompare(pattern, barcode.substr(group * size, size)))
            return false;
        std::cout << "pattern: " << pattern << "\n";
    }
    return true;
}

int CalculateInstructions(std::vector<std::string>& barcodes)
{
    int total_instructions { 0 };
    for (auto& barcode : barcodes) {
        bool found_pattern { false };
        std::cout << "barcode: " << barcode << "\n";
        for (size_t i { 1 }; i < barcode.size(); ++i) {
            if (CheckPatternSize(barcode, i)) {
                found_pattern = true;
                std::cout << "pattern size: " << i << "\n";
                total_instructions += i;
                break;
            }
        }
        if (!found_pattern)
            total_instructions += barcode.size();
        std::cout << "--------" << "\n";
    }
    return total_instructions;
}

int main()
{
    std::ifstream f { "input.txt" };
    std::vector<std::string> barcodes { ParseBarcodes(f) };
    int instructions { CalculateInstructions(barcodes) };
    std::cout << "intructions: " << instructions << "\n";
    return 0;
}
