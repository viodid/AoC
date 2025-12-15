#include <iostream>
#include <fstream>
#include <array>
#include <string>
#include <string_view>


enum direction_e {
    LEFT,
    RIGHT,
};

struct rotation_t {
    direction_e direction;
    int         distance;   
};

rotation_t parseRotation(std::string_view str);

int math_mod(int a, int b) {
    return ((a % b) + b) % b;
}

int main(void) {
    const std::string filename {"input.txt"};
    std::fstream fs{filename};
    if (!fs.is_open()) {
        std::cerr << "Error opening file" << filename << '\n';
        return EXIT_FAILURE;
    }

    int lock_state {50};
    unsigned int point_zero {0};
    unsigned long long any_zero {0};
    for (std::string buf; std::getline(fs, buf);){

        if (buf.empty()) continue;
        std::cout << buf << '\n';

        rotation_t rotation {parseRotation(buf)};
        if (rotation.direction == RIGHT) {
            any_zero += ((lock_state + rotation.distance) / 100);
            lock_state = (lock_state + rotation.distance) % 100;
        } else if (rotation.direction == LEFT) {
            any_zero += (rotation.distance / 100);
            any_zero += ((rotation.distance % 100) >= lock_state && lock_state != 0) ? 1 : 0;
            lock_state = math_mod(lock_state - rotation.distance, 100);
        }

        if (lock_state == 0)
            point_zero++;
        std::cout << "lock state: " << lock_state << '\n';
        std::cout << "any zero: " << any_zero << '\n';
        std::cout << "------" << '\n';
    }
    std::cout << "point zero: " << point_zero << '\n';
    std::cout << "any zero: " << any_zero << '\n';
    return EXIT_SUCCESS;
}

rotation_t parseRotation(std::string_view str) {
    rotation_t rotation;
    if (str[0] == 'R')
        rotation.direction = RIGHT;
    else if (str[0] == 'L')
        rotation.direction = LEFT;
    rotation.distance = std::stoi(&str[1]);
    return rotation;
}
