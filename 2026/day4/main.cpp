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
bool FitsPattern(const std::string& pattern, char c, size_t offset)
{
    if (pattern.empty())
        return false;
    char target { pattern[offset % pattern.size()] };
    if (target != '?' && target != c)
        return false;
    return true;
}

int CalculateInstructions(std::vector<std::string>& barcodes)
{
    int total_instructions { 0 };
    for (auto& barcode : barcodes) {
        std::cout << "barcode: " << barcode << "\n";
        std::string pattern { };
        for (size_t i { 0 }; i < barcode.size(); ++i) {
            if (!FitsPattern(pattern, barcode[i], i))
                pattern.append(&barcode[pattern.size()], i - pattern.size() + 1);
            std::cout << "pattern: " << pattern << "\n";
        }
        total_instructions += pattern.size();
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
