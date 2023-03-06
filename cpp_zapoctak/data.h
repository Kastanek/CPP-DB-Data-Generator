#pragma once

#include <string>
#include <vector>

struct Data {
    std::vector<std::string> values;
    bool add(std::string& value) {
        values.push_back(std::move(value));
    }
};
