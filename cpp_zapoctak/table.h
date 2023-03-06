#pragma once

#include <string>
#include <iostream>

#include "columns.h"
using namespace std;

class Table {
public:
    int records;
    int insertBy = 1000;
    string name;
    Columns columns;
    string sql;

    Table() : name(TableNameHandler::getName()) {}

private:
    static class TableNameHandler {
    public:
        static int tableNumber;
        static string getName() {
            tableNumber++;
            return "Table" + to_string(tableNumber);
        }
    };
};

int Table::TableNameHandler::tableNumber = 0;
