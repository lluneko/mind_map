#include <gtest/gtest.h>
#include <fstream>
#include <cstdio>
#include "core/mind_map.h"
#include "core/map_in_file.h"

TEST(mind_map_test, add_root_w) {
    MindMap map;
    int id = map.add_root("пупупу", 0, 0);
    std::vector<Node> all = map.get_all_nodes();
    ASSERT_TRUE(all.size() == 1);
    EXPECT_EQ(all[0].id, id);
    EXPECT_EQ(all[0].parent_id, -1);
    EXPECT_EQ(all[0].text, "пупупу");
}

TEST(mind_map_test, add_child_w) {
    MindMap map;
    int root = map.add_root("батя", 0, 0);
    int child = map.add_child(root, "сына", 10, 20);
    std::vector<Node> all = map.get_all_nodes();
    ASSERT_TRUE(all.size() == 2);
    EXPECT_EQ(map.get_node(child).parent_id, root);
}

TEST(mind_map_test, add_child_no_parent) {
    MindMap map;
    EXPECT_THROW(map.add_child(999, "меня нет", 0, 0), std::out_of_range);
}

TEST(mind_map_test, same_root) {
    MindMap map;
    map.add_root("корень", 0, 0);
    EXPECT_THROW(map.add_root("типа новый корень", 0, 0), std::invalid_argument);
}

TEST(mind_map_test, get_node_wrong_id) {
    MindMap map;
    EXPECT_THROW(map.get_node(1), std::out_of_range);
}

TEST(mind_map_test, remove_node) {
    MindMap map;
    int root = map.add_root("батя", 0, 0);
    int child = map.add_child(root, "сына", 10, 10);
    map.remove_node(child);
    EXPECT_TRUE(map.get_all_nodes().size() == 1);
}

TEST(mind_map_test, remove_branch) {
    MindMap map;
    int root = map.add_root("деда", 0, 0);
    int child = map.add_child(root, "батя", 10, 10);
    map.add_child(child, "сына", 20, 20);
    map.remove_node(child);
    EXPECT_TRUE(map.get_all_nodes().size() == 1);
}

TEST(mind_map_test, remove_root_clear_all) {
    MindMap map;
    int root = map.add_root("батя", 0, 0);
    map.add_child(root, "сына", 10, 10);
    map.remove_node(root);
    EXPECT_TRUE(map.get_all_nodes().empty());
}

TEST(mind_map_test, remove_missing) {
    MindMap map;
    EXPECT_THROW(map.remove_node(1), std::out_of_range);
}

TEST(mind_map_test, set_text_w) {
    MindMap map;
    int id = map.add_root("корень", 0, 0);
    map.set_text(id, "новое имя");
    EXPECT_EQ(map.get_node(id).text, "новое имя");
}

TEST(mind_map_test, set_text_empty) {
    MindMap map;
    int id = map.add_root("корень", 0, 0);
    EXPECT_THROW(map.set_text(id, ""), std::invalid_argument);
}

TEST(mind_map_test, set_text_missing_node) {
    MindMap map;
    EXPECT_THROW(map.set_text(1, "пупупу"), std::out_of_range);
}

TEST(mind_map_test, clears_map) {
    MindMap map;
    int root = map.add_root("батя", 0, 0);
    map.add_child(root, "сына", 10, 10);
    map.clear();
    EXPECT_TRUE(map.get_all_nodes().empty());
}

TEST(mind_map_test, clear_add_new_root) {
    MindMap map;
    map.add_root("корень", 0, 0);
    map.clear();
    int id = map.add_root("новый корень", 0, 0);
    EXPECT_TRUE(map.get_all_nodes().size() == 1);
    EXPECT_EQ(map.get_node(id).text, "новый корень");
}

TEST(map_io_test, save_load) {
    MindMap map;
    int root = map.add_root("батя", 0, 0);
    int c1 = map.add_child(root, "первый", 100, 50);
    map.add_child(root, "второй", 100, -50);
    save_map(map, "test_file.txt");
    MindMap loaded = load_map("test_file.txt");
    std::remove("test_file.txt");
    EXPECT_EQ(loaded.get_all_nodes().size(), map.get_all_nodes().size());
    EXPECT_EQ(loaded.get_node(root).text, "батя");
    EXPECT_EQ(loaded.get_node(c1).text, "первый");
    EXPECT_EQ(loaded.get_node(c1).parent_id, root);
}

TEST(map_io_test, load_missing_file) {
    EXPECT_THROW(load_map("test_file_none.txt"), std::runtime_error);
}

TEST(map_io_test, load_wrong_header) {
    std::ofstream out("test_file.txt");
    out << "чушь собачья\n";
    out.close();
    EXPECT_THROW(load_map("test_file.txt"), std::runtime_error);
    std::remove("test_file.txt");
}

TEST(map_io_test, load_wrong_node) {
    std::ofstream out("test_file.txt");
    out << "MINDMAP\nNODE абракадабра\n";
    out.close();
    EXPECT_THROW(load_map("test_file.txt"), std::runtime_error);
    std::remove("test_file.txt");
}