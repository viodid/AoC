#include <iostream>
#include <fstream>
#include <string>
#include <vector>

std::string getJoltage(int digits, const std::string& bank);
std::string getJoltagePadding(int lpadding, int rpadding,
        const std::string& bank);

int main(void) {
    const std::string filename {"input.txt"};
    std::fstream fs{filename};
    if (!fs.is_open()) {
        std::cerr << "Error opening file " << filename << '\n';
        return EXIT_FAILURE;
    }

    std::vector<unsigned long long> joltages;
    for (std::string buf; std::getline(fs, buf);) {
        if (buf.empty()) continue;
        std::cout << buf << '\n';
        std::string joltage {getJoltage(12, buf)};
        std::cout << "joltage: " << joltage << '\n';
        joltages.push_back(std::stoull(joltage));
    }

    unsigned long long total {0};
    for (auto j : joltages)
        total += j;
    std::cout << "total: " << total << '\n';

    EXIT_SUCCESS;
}

std::string getJoltage(int digits, const std::string& bank) {
    
    return getJoltagePadding(0, digits-1, bank);
}

std::string getJoltagePadding(int lpadding, int rpadding,
        const std::string& bank)
{
    
    char max {0};
    for (auto c : bank.substr(lpadding, bank.size()-rpadding-lpadding))
        if (c > max) max = c;

    if (rpadding == 0)
        return std::string(1, max);

    return std::string(1, max) + getJoltagePadding(bank.substr(lpadding).find(max)+1+lpadding, --rpadding, bank);
}

