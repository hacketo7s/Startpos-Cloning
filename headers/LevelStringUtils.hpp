#pragma once

#include <Geode/Geode.hpp>

using namespace geode::prelude;

class LevelStringUtils {
public:
    static inline std::string decompress_level_string(
        std::string& level_string
    ) {
        if (level_string.empty()) {
            return "";
        }

        /*decompressString returns an empty string if the string is already
          decompressed according to google*/
        auto result = ZipUtils::decompressString(level_string, false, 0);
        if (result.empty()) {
            return level_string;
        } else {
            return result;
        }
    }

    /*Im not sure if gd uses level 9 compression, but the game seems to accept 
      it eitherway (probably because it calls ZipUtils::decompressString too)
      
      doing max compression if the game doesnt care*/
    static inline std::string compress_level_string(
        std::string& level_string
    ) {
        return ZipUtils::compressString(level_string, false, 9, 0);
    }

    static std::vector<std::string> get_objects_of_id(
        const std::string& level_string, 
        const std::string& id
    );
};
