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
    std::vector<std::vector<std::string>> pad_operands;
    std::vector<char> operators;
    for (std::string buf; std::getline(fs, buf);) {
        if (buf.empty()) continue;
        std::cout << buf << '\n';
        if (buf.find('+') == buf.npos && buf.find('*') == buf.npos) {
            operands.push_back(split<ullint>(buf));
            pad_operands.push_back(split<std::string>(buf));
        } else {
            operators = split<char>(buf);
        }
    }

    int count {0};
    for (auto& op : operands) {
        ++count;
        std::cout << "size " << count << ": " << op.size() << '\n';
    }

    count = 0;
    for (auto& op : pad_operands) {
        ++count;
        std::cout << "padding size " << count << ": " << op.size() << '\n';
    }

    std::cout << "size op: " << operators.size() << '\n';
    std::cout << "size operands: " << operands.size() << '\n';
    std::cout << "size padding operands: " << pad_operands.size() << '\n';

    ullint total {0};
    for (size_t i {0}; i < operators.size(); ++i) {
        ullint result {0};
        if (operators[i] == '+') {
            for (auto& op : operands)
                result += op[i];
        }
        else if (operators[i] == '*') {
            for (auto& op : operands) {
                if (!result) result = 1;
                result *= op[i];
            }
        }
        total += result;
    }
    std::cout << "total part 1: " << total << '\n';

    total = 0;
    for (size_t i {0}; i < operators.size(); ++i) {
        ullint result {0};
        if (operators[i] == '+') {
            for (size_t j {0}; j < pad_operands.size(); ++j) {
                ullint number {0};
                for (char& c : pad_operands[j][i]) {
                    if (c != ' ')
                        number *= 10 + c - '0';
                }
                result += number;
            }
        }

        else if (operators[i] == '*') {
            for (size_t j {0}; j < pad_operands.size(); ++j) {
                ullint number {0};
                for (char& c : pad_operands[j][i]) {
                    if (c != ' ')
                        number *= 10 + c - '0';
                }
                if (!result) result = 1;
                result *= number;
            }
        }
        total += result;
    }
    std::cout << "total part 2: " << total << '\n';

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
                if constexpr (std::is_same<T, ullint>::value) {
                    elements.push_back(std::stoull(elemnt));
                } else if constexpr (std::is_same<T, char>::value) {
                    elements.push_back(elemnt[0]);
                } else if constexpr (std::is_same<T, std::string>::value) {
                    elements.push_back(elemnt);
                }
                elemnt.clear();
            }
            while (raw_str[i+1] == ' ' && i < raw_str.size()) {++i;}
            continue;
        }
        elemnt.push_back(raw_str[i]);
    }
    if (!elemnt.empty()) {
        std::cout << "elemnt: " << elemnt << '\n';
                if constexpr (std::is_same<T, ullint>::value) {
                    elements.push_back(std::stoull(elemnt));
                } else if constexpr (std::is_same<T, char>::value) {
                    elements.push_back(elemnt[0]);
                } else if constexpr (std::is_same<T, std::string>::value) {
                    elements.push_back(elemnt);
                }
    }

    return elements; // is this NRVO?
}

