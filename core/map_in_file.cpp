#include "map_in_file.h"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <vector>

void save_map(MindMap& map, const std::string& filename) {
    std::ofstream out(filename);
    if (!out.is_open()) throw std::runtime_error("не удалось открыть файл для записи");
    out << "MINDMAP" << std::endl;
    for (const auto& node : map.get_all_nodes()) {
        out << "NODE " << node.id << " " << node.parent_id << " "
            << node.x << " " << node.y << " " << node.text << std::endl;
    }
}

MindMap load_map(const std::string& filename) {
    std::ifstream in(filename);
    if (!in.is_open()) throw std::runtime_error("не удалось открыть файл для чтения");
    std::string header;
    std::getline(in, header);
    if (!header.empty() && header.back() == '\r') header.pop_back();
    if (header != "MINDMAP") throw std::runtime_error("неверный формат файла");
    std::vector<Node> nodes;
    std::string line;
    while (std::getline(in, line)) {
        if (!line.empty() && line.back() == '\r') line.pop_back();
        if (!line.empty()) {
            std::istringstream iss(line);
            std::string tag;
            Node node;
            iss >> tag >> node.id >> node.parent_id >> node.x >> node.y;
            if (tag != "NODE" || iss.fail()) throw std::runtime_error("некорректная строка узла");
            iss >> std::ws; // сдвигает поток чтения если есть пробелы или всякая такая муть
            std::getline(iss, node.text); // тут только так иначе только одно слово читает а не весь текст
            nodes.push_back(node);
        }
    }
    return MindMap::from_nodes(std::move(nodes));
}
