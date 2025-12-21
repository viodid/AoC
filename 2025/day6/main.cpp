#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <type_traits>

typedef unsigned long long ullint;

template <typename T>
std::vector<T> split(const std::string& raw_str);
std::vector<std::vector<ullint>> parseRightToLeft(std::vector<std::string>& rows);
bool isEmptyColumn(std::vector<std::string>& rows, size_t idx);
ullint calculateTotal(const std::vector<char>& operators, const std::vector<std::vector<ullint>>& operands, bool is_r_l);

int main(void)
{
    const std::string filename { "input.txt" };
    std::fstream fs { filename };
    if (!fs.is_open()) {
        std::cerr << "Error opening file " << filename << '\n';
        return EXIT_FAILURE;
    }
    std::vector<std::vector<ullint>> operands;
    std::vector<std::string> rows;
    std::vector<char> operators;
    for (std::string buf; std::getline(fs, buf);) {
        if (buf.empty()) continue;
        if (buf.find('+') == buf.npos && buf.find('*') == buf.npos) {
            operands.push_back(split<ullint>(buf));
            rows.push_back(buf);
        } else {
            operators = split<char>(buf);
        }
    }

    std::vector<std::vector<ullint>> r_l_operands {parseRightToLeft(rows)};

    std::cout << "size op: " << operators.size() << '\n';
    std::cout << "size operands: " << operands.size() << '\n';
    std::cout << "size padding operands: " << r_l_operands.size() << '\n';

    std::cout << "total part 1: " << calculateTotal(operators, operands, false) << '\n';
    std::cout << "total part 2: " << calculateTotal(operators, r_l_operands, true) << '\n';

    EXIT_SUCCESS;
}

ullint calculateTotal(const std::vector<char>& operators, const std::vector<std::vector<ullint>>& operands, bool is_r_l) {
    ullint total {0};
    for (size_t i {0}; i < operators.size(); ++i) {
        ullint result {0};
        if (operators[i] == '+') {
            // [[4, 431, 623], [175, 581, 32]]
            if (is_r_l) {
                for (auto& op : operands[i]) {
                    result += op;
                }
            } else {
                // [[123, 328, 51, 64], [45, 64, 387, 23]]
                for (auto& op : operands)
                    result += op[i];
            }
        }
        else if (operators[i] == '*') {
            if (!result) result = 1;
            if (is_r_l) {
                for (auto& op : operands[i]) {
                    result *= op;
                }
            } else {
                for (auto& op : operands)
                    result *= op[i];
            }
        }
        total += result;
    }
    return total;
}

std::vector<std::vector<ullint>> parseRightToLeft(std::vector<std::string>& rows) {
    std::vector<std::vector<ullint>> padding_operands;

    for (int i {static_cast<int>(rows[0].size())-1}; i >= 0; --i) {
        std::vector<ullint> col_numbers;
        while (i >= 0 && !isEmptyColumn(rows, i)) {
            ullint number {0};
            for (auto& row : rows) {
                if (row[i] != ' ')
                    number = number * 10 + row[i] - '0';
            }
            col_numbers.push_back(number);
            --i;
        }
        padding_operands.insert(padding_operands.begin(), col_numbers);
    }

    return padding_operands;
}
 
bool isEmptyColumn(std::vector<std::string>& rows, size_t idx) {
    bool flag {true};
    for (size_t i {0}; i < rows.size(); ++i) {
        if (rows[i][idx] != ' ') flag = false;
    }
    return flag;
}

template <typename T>
std::vector<T> split(const std::string& raw_str) {
    std::vector<T> elements;
    std::string elemnt;
    elemnt.reserve(64);
    for (size_t i {0}; i < raw_str.size(); ++i) {
        if (raw_str[i] == ' ') {
            if (!elemnt.empty()) {
                if constexpr (std::is_same<T, ullint>::value)
                    elements.push_back(std::stoull(elemnt));
                else if constexpr (std::is_same<T, char>::value)
                    elements.push_back(elemnt[0]);
                elemnt.clear();
            }
            while (raw_str[i+1] == ' ' && i < raw_str.size()) {++i;}
            continue;
        }
        elemnt.push_back(raw_str[i]);
    }
    if (!elemnt.empty()) {
        if constexpr (std::is_same<T, ullint>::value)
            elements.push_back(std::stoull(elemnt));
        else if constexpr (std::is_same<T, char>::value)
            elements.push_back(elemnt[0]);
    }

    return elements;
}

