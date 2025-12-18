#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <utility>
#include <algorithm>

typedef unsigned long long ullint;

int main(void)
{
    const std::string filename { "input.txt" };
    std::fstream fs { filename };
    if (!fs.is_open()) {
        std::cerr << "Error opening file " << filename << '\n';
        return EXIT_FAILURE;
    }

    std::vector<std::pair<ullint, ullint>> ranges;
    for (std::string buf; std::getline(fs, buf);) {
        if (buf.empty()) break;
        ranges.push_back(std::pair {
                    std::stoull(buf.substr(0, buf.find('-'))),
                    std::stoull(buf.substr(buf.find('-')+1)),
                });
    }

    std::sort(ranges.begin(), ranges.end());

    int fresh_ingredients {0};
    for (std::string buf; std::getline(fs, buf);) {
        if (buf.empty()) continue;
        ullint ingredient {std::stoull(buf)};
        for (auto& range : ranges) {
            if (ingredient >= range.first && ingredient <= range.second) {
                ++fresh_ingredients;
                break;
            }
        }
    }

    ullint total_fresh {0};
    ullint last_unchecked_id {0};
    for (auto& pair : ranges) {
        if (pair.second < last_unchecked_id) continue;
        ullint lower_bound {pair.first > last_unchecked_id ? pair.first : last_unchecked_id};
        total_fresh += pair.second - lower_bound + 1;
        last_unchecked_id = pair.second + 1;
    }

    std::cout << "total fresh ingredients: " << fresh_ingredients << '\n';
    std::cout << "total valid fresh ingredients: " << total_fresh << '\n';

    EXIT_SUCCESS;
}

