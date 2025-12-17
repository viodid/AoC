#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <utility>


int main(void)
{
    const std::string filename { "input.txt" };
    std::fstream fs { filename };
    if (!fs.is_open()) {
        std::cerr << "Error opening file " << filename << '\n';
        return EXIT_FAILURE;
    }

    std::vector<std::pair<unsigned long long, unsigned long long>> ranges;
    for (std::string buf; std::getline(fs, buf);) {
        if (buf.empty()) break;
        std::cout << buf << '\n';
        ranges.push_back(std::pair {
                    std::stoull(buf.substr(0, buf.find('-'))),
                    std::stoull(buf.substr(buf.find('-')+1)),
                });
    }

    int fresh_ingredients {0};
    for (std::string buf; std::getline(fs, buf);) {
        if (buf.empty()) continue;
        unsigned long long ingredient {std::stoull(buf)};
        for (auto& range : ranges) {
            if (ingredient >= range.first && ingredient <= range.second) {
                ++fresh_ingredients;
                break;
            }
        }
    }

    for (auto& pair : ranges)
        std::cout << pair.first << '-' << pair.second << '\n';

    std::cout << "total fresh ingredients: " << fresh_ingredients << '\n';

    EXIT_SUCCESS;
}

