#pragma once

#include <string>
#include <vector>
#include "table.h"

struct Tables {
    std::vector<Table> values;
    bool add(Table& value) {
        values.push_back(std::move(value));
    }
};
