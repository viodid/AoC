#include <fstream>
#include <iostream>
#include <string>
#include <vector>

bool isAccessible(const std::vector<std::vector<int>>& matrix, int row, int col);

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

    size_t rolls {0};
    for (size_t i {0}; i < matrix.size(); ++i) {
        for (size_t j {0}; j < matrix[i].size(); ++j) {
            if (matrix[i][j]) {
                if (isAccessible(matrix, i, j)) {
                    ++rolls;
                    matrix[i][j] = 5;
                }
            }
        }
    }

    for (size_t i {0}; i < matrix.size(); ++i) {
        for (size_t j {0}; j < matrix[i].size(); ++j) {
            std::cout << matrix[i][j] << " ";
        }
        std::cout << "\n";
    }
    std::cout << "rolls that can be accessed: " << rolls << '\n';

    EXIT_SUCCESS;
}

bool isAccessible(const std::vector<std::vector<int>>& matrix, int row, int col) {
    size_t rolls_around {0};
    for (int i {row-1};i <= row+1; ++i) {
        if (i < 0 || i > matrix.size()) continue;
        for (int j {col-1}; j <= col+1; ++j) {
            if (i == row && j == col) continue;
            if (j < 0 || j >= matrix[i].size()) continue;
            rolls_around += matrix[i][j] > 0 ? 1 : 0;
        }
    }
    return rolls_around < 4;
}
