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
    std::unordered_map<int, Node*> children {};
};

void AddNewNodes(std::unordered_map<int, Node*>& map_nodes, const std::vector<int>& values)
{
    for (auto val : values) {
        if (!map_nodes.contains(val))
            map_nodes[val] = new Node { val };
    }
}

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

void ConnectNodes(std::unordered_map<int, Node*>& map,
    std::vector<int> from, int to)
{
    for (int from_val : from) {
        AddExistingNode(map[from_val]->children, to, map[to]);
        AddExistingNode(map[to]->children, from_val, map[from_val]);
    }
}

std::unordered_map<int, Node*> ParseNodes(std::ifstream& f)
{
    std::unordered_map<int, Node*> map_nodes;
    for (std::string line; std::getline(f, line);) {
        if (line.empty())
            continue;
        int hyphen { static_cast<int>(line.find("-")) };
        int value { std::stoi(line.substr(0, hyphen)) };
        AddNewNodes(map_nodes, { value });
        const std::vector<int> values { GetAllValuesFromLine(line.substr(hyphen + 1)) };
        AddNewNodes(map_nodes, values);
        ConnectNodes(map_nodes, values, value);
    }
    return map_nodes;
}

int dfs(const Node* node, std::set<const Node*>& visited, int length = std::numeric_limits<int>::max())
{
    if (visited.contains(node))
        return 0;
    if (node->children.size() <= 3)
        return 1;
    visited.insert(node);
    for (const auto& it : node->children)
        length = std::min(length, 1 + dfs(it.second, visited, length));
    return length;
}

Node* GetCenterNode(const std::unordered_map<int, Node*>& map)
{
    for (const auto& it : map) {
        if (it.second->children.size() < 4)
            continue;
        int last_length { 0 };
        bool center { true };
        for (const auto& it_ch : it.second->children) {
            std::set<const Node*> visited;
            int length = dfs(it_ch.second, visited);
            std::cout << "node: " << it.second->value
                      << " - path: " << it_ch.second->value
                      << " - length: " << length << "\n";
            if (last_length == 0)
                last_length = length;
            if (last_length != length) {
                center = false;
                break;
            }
        }
        if (center)
            std::cout << "\npossible result: " << it.second->value << "\n";
        // return it.second;
    }
    return nullptr;
}

int main()
{
    std::ifstream f { "input.txt" };
    const std::unordered_map<int, Node*> map { ParseNodes(f) };
    // for (const auto& node : map)
    //     std::cout << "node: " << node.first << " - "
    //               << "children: " << node.second->children.size() << "\n";
    GetCenterNode(map);
    // std::cout << "result: " << GetCenterNode(map)->value << "\n";
    return 0;
}
