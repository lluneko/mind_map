#include "mind_map.h"
#include <stdexcept>


int MindMap::add_root(std::string text, double x, double y) {
    if (root_id != -1) throw std::invalid_argument("карта уже имеет корень");
    int id = next_id;
    next_id++;
    nodes[id] = Node{id, -1, x, y, text};
    root_id = id;
    return id;
}

int MindMap::add_child(int parent_id, std::string text, double x, double y) {
    if (nodes.find(parent_id) == nodes.end()) {
        throw std::out_of_range("родитель не найден");
    }
    int id = next_id;
    next_id++;
    nodes[id] = Node{id, parent_id, x, y, text};
    return id;
}

const Node& MindMap::get_node(int id) {
    if (nodes.find(id) == nodes.end()) throw std::out_of_range("узел не найден");
    return nodes.at(id);
}

std::vector<Node> MindMap::get_all_nodes() {
    std::vector<Node> result;
    for (const auto& [id, node] : nodes) result.push_back(node);
    return result;
}

MindMap MindMap::from_nodes(std::vector<Node> loaded_nodes) {
    MindMap map;
    for (const auto& node : loaded_nodes) {
        if (node.id <= 0) throw std::invalid_argument("неверный id узла");
        if (map.nodes.find(node.id) != map.nodes.end()) {
            throw std::invalid_argument("повторяющийся id узла");
        }
        if (node.parent_id == -1) {
            if (map.root_id != -1) throw std::invalid_argument("найдено несколько корней");
            map.root_id = node.id;
        }
        map.nodes[node.id] = node;
        if (node.id >= map.next_id) map.next_id = node.id + 1;
    }
    for (const auto& node : loaded_nodes) {
        if (node.parent_id != -1 && map.nodes.find(node.parent_id) == map.nodes.end()) {
            throw std::out_of_range("родитель узла не найден");
        }
    }
    return map;
}

void MindMap::collect_children(int id, std::vector<int>& out) {
    out.push_back(id);
    for (const auto& [node_id, node] : nodes) {
        if (node.parent_id == id) collect_children(node_id, out);
    }
}

void MindMap::remove_node(int id) {
    if (nodes.find(id) == nodes.end()) throw std::out_of_range("узел не найден");
    if (id == root_id) {
        clear();
        return;
    }
    std::vector<int> to_remove;
    collect_children(id, to_remove);
    for (int r_id : to_remove) nodes.erase(r_id);
}

void MindMap::set_text(int id, std::string text) {
    auto p = nodes.find(id);
    if (p == nodes.end()) throw std::out_of_range("узел не найден");
    if (text.empty()) throw std::invalid_argument("текст узла пустой");
    nodes.at(id).text = text;
}

void MindMap::clear() {
    nodes.clear();
    root_id = -1;
    next_id = 1;
}