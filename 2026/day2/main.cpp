#include <fstream>
#include <iostream>
#include <iterator>
#include <stdexcept>
#include <string>
#include <type_traits>
#include <utility>
#include <vector>

enum class Waypoint {
    red,
    orange,
    yellow,
    green,
    blue,
    violet
};

constexpr std::string_view kWaypoints { "roygbv" };

int idx(Waypoint waypoint)
{
    return std::to_underlying(waypoint);
}

int idx(const char inst)
{
    const size_t index { kWaypoints.find(inst) };
    if (index == std::string::npos)
        throw std::runtime_error("invalid waypoint");
    return index;
}

Waypoint ParseWaypoint(const char inst)
{
    const size_t index { kWaypoints.find(inst) };
    if (index == std::string_view::npos)
        throw std::runtime_error("invalid waypoint");
    return Waypoint(index);
}

int CalculateDistance(const std::string& inst)
{
    int result { 0 };
    Waypoint curr { Waypoint::red };
    for (size_t i { 0 }; i < inst.size(); ++i) {
        Waypoint next { ParseWaypoint(inst[i]) };
        if (next == curr)
            result += 6;
        else if (next > curr)
            result += (idx(next) - idx(curr));
        else
            result += (6 - idx(curr)) + idx(next);
        curr = next;
    }
    return result;
}

void RearrangeInstructions(std::string& inst)
{
    std::vector<int> vector { 0, 0, 0, 0, 0, 0 };
    for (auto i : inst)
        vector[idx(i)]++;

    auto index { idx(Waypoint::red) };
    for (size_t i { 0 }; i < inst.size(); ++i) {
        while (!vector[index])
            index = (index + 5) % 6;
        vector[index]--;
        inst[i] = kWaypoints[index];
    }
}

int main(int argc, char** argv)
{
    std::ifstream f { "input.txt" };
    if (!f) {
        std::cerr << "cannot open input.txt\n";
        return 1;
    }

    std::string instructions { std::istream_iterator<char>(f), { } };
    const bool second { argc == 2 && argv[1][0] == '2' };
    if (second)
        RearrangeInstructions(instructions);
    std::cout << "result: " << CalculateDistance(instructions) << std::endl;

    return 0;
}
