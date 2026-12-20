#pragma once
#include <map>
#include <string>
#include <vector>
#include "node.h"


class MindMap {
private:
    std::map<int, Node> nodes;
    int next_id = 1;
    int root_id = -1;
    void collect_children(int id, std::vector<int>& out);
public:
    int add_root(std::string text, double x, double y);
    int add_child(int parent_id, std::string text, double x, double y);
    const Node& get_node(int id);
    std::vector<Node> get_all_nodes();
    static MindMap from_nodes(std::vector<Node> loaded_nodes);
    void remove_node(int id);
    void set_text(int id, std::string text);
    void clear();
};