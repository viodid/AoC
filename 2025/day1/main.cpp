#include <iostream>
#include <fstream>
#include <array>


enum direction_e {
    LEFT,
    RIGHT,
};

struct rotation_t {
    direction_e direction;
    int         distance;   
};

rotation_t parseRotation(char* str);

int main(void) {
    std::string filename {"input.txt"};
    std::fstream fs{filename};
    if (!fs.is_open()) {
        std::cerr << "Error opening file" << filename << std::endl;
        return EXIT_FAILURE;
    }

    int lock_state {0};
    int count {0};
    for (std::array<char, 10> buff; fs.getline(&buff[0], 10);){
        std::cout << &buff[0] << std::endl;
        rotation_t rotation {parseRotation(&buff[0])};
        if (rotation.direction == RIGHT)
            // TODO: upper and lower bounds
            lock_state += rotation.distance;
        else if (rotation.direction == LEFT)
            // TODO: upper and lower bounds
            lock_state -= rotation.distance;
        if (lock_state == 0)
            count++;
        std::cout << "lock state: " << lock_state << std::endl;
    }
    std::cout << count << std::endl;
    return EXIT_SUCCESS;
}

rotation_t parseRotation(char* str) {
    rotation_t rotation;
    if (str[0] == 'R')
        rotation.direction = RIGHT;
    else if (str[0] == 'L')
        rotation.direction = LEFT;
    rotation.distance = atoi(&str[1]);
    return rotation;
}
