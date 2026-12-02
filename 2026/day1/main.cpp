#include <exception>
#include <fstream>
#include <iostream>
#include <map>
#include <queue>
#include <string>
#include <utility>

class Cmp {
public:
    explicit Cmp(bool is_max)
        : is_max_(is_max) { };
    bool operator()(const std::pair<int, int>& l, const std::pair<int, int>& r) const
    {
        if (is_max_)
            return l.second < r.second;
        else
            return l.second > r.second;
    }

private:
    bool is_max_ { true };
};

void print_boundary(const std::map<int, int>& ids, const Cmp& cmp)
{
    std::priority_queue<std::pair<int, int>, std::vector<std::pair<int, int>>, Cmp> heap(cmp);
    for (const auto& id : ids) {
        heap.push(std::pair<int, int> { id.first, id.second });
    }
    size_t result { 1 };
    for (int i { 0 }; i < 3 and !heap.empty(); ++i) {
        auto& p { heap.top() };
        std::cout << p.first << ": " << p.second << "\n";
        result *= p.first;
        heap.pop();
    }
    std::cout << "result: " << result << std::endl;
}

int main(int argc, char** argv)
{
    std::ifstream f { "input.txt" };
    if (!f)
        return 1;

    std::map<int, int> ids;
    for (std::string line; std::getline(f, line);) {
        try {
            ids[std::stoi(line)]++;
        } catch (std::exception& e) {
            std::cerr << e.what() << ": '" << line << "'\n";
        }
    }
    if (argc == 2 && argv[1][0] == '2')
        print_boundary(ids, Cmp { false });
    else
        print_boundary(ids, Cmp { true });
    return 0;
}
