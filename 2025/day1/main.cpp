#include <iostream>
#include <fstream>
#include <array>


int main(void) {
    std::string filename {"input.txt"};
    std::fstream fs{filename};
    if (!fs.is_open()) {
        std::cerr << "Error opening file" << filename << std::endl;
        return EXIT_FAILURE;
    }
    for (std::array<char, 10> buff; fs.getline(&buff[0], 10);){
        std::cout << &buff[0] << std::endl;
    }
    return EXIT_SUCCESS;
}
