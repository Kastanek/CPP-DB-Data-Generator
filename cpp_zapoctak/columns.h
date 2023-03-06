#pragma once

#include <string>
#include <vector>
#include "column.h"

struct Columns  {
    std::vector<Column> columns;
    bool add(Column& value) {
        columns.push_back(std::move(value));
    }
};