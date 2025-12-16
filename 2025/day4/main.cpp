#include <fstream>
#include <iostream>
#include <string>
#include <vector>

int main(void)
{
    const std::string filename { "input.txt" };
    std::fstream fs { filename };
    if (!fs.is_open()) {
        std::cerr << "Error opening file " << filename << '\n';
        return EXIT_FAILURE;
    }

    std::vector<std::vector<int>> matrix;
    int i {0};
    for (std::string buf; std::getline(fs, buf);) {
        matrix.push_back(std::vector<int>{});
        for (auto& c : buf)
            matrix[i].push_back(c == '@' ? 1 : 0);
        ++i;
    }

    EXIT_SUCCESS;
}
