#include <fstream>
#include <iostream>
#include <string>
#include <vector>
#include <type_traits>

typedef unsigned long long ullint;

template <typename T>
std::vector<T> split(const std::string& raw_str);
bool isEmptyColumn(std::vector<std::string>& rows, size_t idx);
ullint calculateTotal(const std::vector<char>& operators, const std::vector<ullint>& operands);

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
        std::cout << buf << '\n';
        if (buf.find('+') == buf.npos && buf.find('*') == buf.npos) {
            operands.push_back(split<ullint>(buf));
            pad_operands.push_back(buf);
        } else {
            operators = split<char>(buf);
        }
    }

    std::vector<std::vector<std::string>> r_l_operands {parseRightToLeft(pad_operands)};

    int count {0};
    for (auto& op : operands) {
        ++count;
        std::cout << "size " << count << ": " << op.size() << '\n';
    }

    count = 0;
    for (auto& op : r_l_operands) {
        ++count;
        std::cout << "padding size " << count << ": " << op.size() << '\n';
    }

    std::cout << "size op: " << operators.size() << '\n';
    std::cout << "size operands: " << operands.size() << '\n';
    std::cout << "size padding operands: " << r_l_operands.size() << '\n';

    std::cout << "total part 1: " << calculateTotal(operators, operands) << '\n';
    std::cout << "total part 2: " << calculateTotal(operators, r_l_operands) << '\n';

    EXIT_SUCCESS;
}

ullint calculateTotal(const std::vector<char>& operators, const std::vector<ullint>& operands) {
    ullint total {0};
    ullint total_part_2 {0};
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
    return total;
}

std::vector<ullint> parseRigtToLeft(std::vector<std::string>& rows) {
    std::vector<ullint> padding_operands;
    padding_operands.resize(rows.size());

    for (size_t i {0}; i < rows.size(); ++i)
        std::cout << "size row " << i << ": " << rows[i].size() << '\n';

    for (size_t i {0}; i < rows[0].size(); ++i) {
        ullint number {0};
        if (isEmptyColumn(rows, i)) {
            padding_operands.push_back(number);
            continue;
        }
        for (auto& row : rows) {
            if (row[i] != ' ')
                number *= 10 + c - '0';
        }
    }

    return padding_operands;
}
 
bool isEmptyColumn(std::vector<std::string>& rows, size_t idx) {
    bool flag {false};
    for (size_t i {0}; i < rows.size(); ++i)
        if (rows[i][idx] != ' ') flag = true;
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
                std::cout << "elemnt: " << elemnt << '\n';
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
        std::cout << "elemnt: " << elemnt << '\n';
        if constexpr (std::is_same<T, ullint>::value)
            elements.push_back(std::stoull(elemnt));
        else if constexpr (std::is_same<T, char>::value)
            elements.push_back(elemnt[0]);
    }

    return elements;
}

