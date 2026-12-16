#include <LevelStringExt.hpp>
#include <Geode/Geode.hpp>

using namespace geode::prelude;

/*a level string has objects, seperated by semicolons. an object consists of 
properties in the format of key value pairs, they are seperated by commas. 
For example "1,31,2,15", where '1' is the key for object id and '31' is the 
object id. '2' is the x position key and '15' is the x position*/

LevelStringExt::LevelStringExt(std::string& string) {
    auto result = ZipUtils::decompressString(string, false, 0);

    if (result != "") {
        this->m_level_string = result;
    } else {
        this->m_level_string = string;
    }
}

bool LevelStringExt::is_empty() {
    if (this->m_level_string.empty()) {
        return true;
    }
    
    return false;
}

std::string LevelStringExt::get_compressed() {
    return ZipUtils::compressString(
        this->m_level_string, 
        false, 
        6, 
        0
    );
}

std::vector<std::string_view> LevelStringExt::get_objects(int id) {
    std::vector<std::string_view> ret;

    auto objects = string::splitView(this->m_level_string, ';');
    if (objects.empty()) {
        return ret;
    }

    /* calling get_objects without any parameters makes id default to
       INT_MAX which means you want to get all the objects. */
    if (id == INT_MAX) {
        return objects;
    }

    auto str_id = numToString(id);
    for (auto& object: objects) {
        auto properties = string::splitView(
            object, 
            ','
        );

        std::string_view key;
        bool check_value_pair = false;

        for (auto property: properties) {
            if (!check_value_pair) {
                key = property;
                check_value_pair = true;

                continue;
            }

            if (key == "1" && property == str_id) {
                ret.push_back(object);
                break;
            } 

            check_value_pair = false;
        }
    } 

    return ret;
}

// should pass in a vector that you get from get_objects()
void LevelStringExt::insert_objects(std::vector<std::string_view> objects) {
    for (auto& object: objects) {
        this->m_level_string.append(object).push_back(';');
    }
}
