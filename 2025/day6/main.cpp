#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <type_traits>

typedef unsigned long long ullint;

template <typename T>
std::vector<T> split(const std::string& raw_str);

int main(void)
{
    const std::string filename { "input.txt" };
    std::fstream fs { filename };
    if (!fs.is_open()) {
        std::cerr << "Error opening file " << filename << '\n';
        return EXIT_FAILURE;
    }
    std::vector<std::vector<ullint>> operands;
    std::vector<char> operators;
    for (std::string buf; std::getline(fs, buf);) {
        if (buf.empty()) continue;
        std::cout << buf << '\n';
        if (buf.find('+') == buf.npos && buf.find('*') == buf.npos)
            operands.push_back(split<ullint>(buf));
        else
            operators = split<char>(buf);
    }

    int count {0};
    for (auto& op : operands) {
        ++count;
        std::cout << "size " << count << ": " << op.size() << '\n';
    }
    std::cout << "size op: " << operators.size() << '\n';
    std::cout << "size operands: " << operands.size() << '\n';

    ullint total {0};
    for (size_t i {0}; i < operators.size(); ++i) {
        ullint result {0};
        if (operators[i] == '+')
            for (auto& op : operands)
                result += op[i];
        else if (operators[i] == '*')
            for (auto& op : operands) {
                if (!result) result = 1;
                result *= op[i];
            }
        total += result;
    }

    std::cout << "total: " << total << '\n';

    EXIT_SUCCESS;
}

template <typename T>
std::vector<T> split(const std::string& raw_str) {
    std::vector<T> elements;
    std::string elemnt;
    elemnt.reserve(64);
    for (size_t i {0}; i < raw_str.size(); ++i) {
        if (raw_str[i] == ' ') {
            if (!elemnt.empty()) {
                std::cout << "elemnt: " << elemnt << '\n';
                if (std::is_same<T, ullint>::value)
                    elements.push_back(std::stoull(elemnt));
                else
                    elements.push_back(elemnt[0]);
                elemnt.clear();
            }
            while (raw_str[i+1] == ' ' && i < raw_str.size()) {++i;}
            continue;
        }
        elemnt.push_back(raw_str[i]);
    }
    if (!elemnt.empty()) {
        std::cout << "elemnt: " << elemnt << '\n';
        if (std::is_same<T, ullint>::value)
            elements.push_back(std::stoull(elemnt));
        else
            elements.push_back(elemnt[0]);
    }

    return elements; // is this NRVO?
}
