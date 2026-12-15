#include <LevelStringUtils.hpp>
#include <Geode/Geode.hpp>

using namespace geode::prelude;

/*a level string has objects, seperated by semicolons an object consists of 
key value pairs seperated by commas. For example: "1,31" where '1' represents
object id and '31' is the object id of a start position*/

std::vector<std::string> LevelStringUtils::get_objects_of_id(
    const std::string& level_string,
    const std::string& id
) { 
    std::vector<std::string> objects = string::split(level_string, ';');
    std::vector<std::string> ret;

    for (auto object: objects) {
        object.push_back(';');

        std::vector<std::string> properties = string::split(object, ',');
        std::string key;

        bool check_value_pair = false;

        for (auto property: properties) {
            if (!check_value_pair) {
                key = property;
                check_value_pair = true;
            } else {
                if (key == "1" && property == id) ret.push_back(object);
                key.clear();
                check_value_pair = false;

                break;
            }
        }
    } 

    return ret;
}
