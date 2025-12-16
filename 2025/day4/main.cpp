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

    EXIT_SUCCESS;
}
