#include <fstream>
#include <iostream>
#include <limits>
#include <set>
#include <sstream>
#include <string>
#include <unordered_map>
#include <vector>

struct Node {
    const int value;
    std::set<Node*> children {};
};

void AddExistingNode(std::unordered_map<int, Node*>& map, int val, Node* node)
{
    if (!map.contains(val))
        map[val] = node;
}

std::vector<int> GetAllValuesFromLine(const std::string& line)
{
    std::vector<int> values;
    std::istringstream input { line };
    for (std::string value; std::getline(input, value, ',');)
        values.push_back(std::stoi(value));
    return values;
}

void ConnectNodes(std::set<Node*>& from, Node* to)
{
    for (auto* node : from) {
        node->children.insert(to);
        to->children.insert(node);
    }
}

std::set<Node*> ParseNodes(std::ifstream& f)
{
    std::set<Node*> nodes;
    for (std::string line; std::getline(f, line);) {
        if (line.empty())
            continue;
        int hyphen { static_cast<int>(line.find("-")) };
        int value { std::stoi(line.substr(0, hyphen)) };
        Node* src { new Node { value } };
        const std::vector<int> values { GetAllValuesFromLine(line.substr(hyphen + 1)) };
        for (auto val : values)
            nodes.insert(new Node { val });
        ConnectNodes(nodes, src);
        nodes.insert(src);
    }
    return nodes;
}

// Node* GetCenterNode(std::unordered_map<int, Node*>& map)
// {
//     while (map.size() > 1) {
//         std::unordered_map<int, Node*> cp_map { map };
//         for (auto& rm : cp_map) {
//             if (rm.second->children.size() < 4) {
//                 int rm_val { rm.first };
//                 for (auto& it : rm.second->children)
//                     it.second->children.erase(rm_val);
//                 map.erase(rm_val);
//                 break;
//             }
//         }
//     }
//     return map.begin()->second;
// }

int main()
{
    std::ifstream f { "input.txt" };
    std::set<Node*> set { ParseNodes(f) };
    for (const auto& node : set)
        std::cout << "node: " << node->value << " - "
                  << "children: " << node->children.size() << "\n";
    // std::cout << "result: " << GetCenterNode(set)->value << "\n";
    return 0;
}
