#pragma once

#include <Geode/Geode.hpp>

using namespace geode::prelude;

class LevelStringExt {
public:
    LevelStringExt(std::string& level_string);

    bool is_empty();
    void insert_objects(std::vector<std::string_view> objects);

    std::string get_compressed();
    std::vector<std::string_view> get_objects(int id = INT_MAX);
    
    std::string m_level_string;
};
