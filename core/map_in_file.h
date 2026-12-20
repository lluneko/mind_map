#pragma once
#include "mind_map.h"
#include <string>


void save_map(MindMap& map, const std::string& filename);
MindMap load_map(const std::string& filename);