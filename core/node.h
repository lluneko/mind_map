#pragma once
#include <string>


struct Node {
    int id = -1;
    int parent_id = -1;
    double x = 0.0;
    double y = 0.0;
    std::string text;
};