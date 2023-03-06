#pragma once
#include<string>
enum class DataType {
    STRING,
    LONG,
    INT,
    DOUBLE,
    BOOL,
    DATE
};

std::string getSQLiteEquivalent(DataType dataType) {
    switch (dataType) {
    case DataType::STRING:
        return "varchar";
    case DataType::LONG:
        return "int8";
    case DataType::INT:
        return "int4";
    case DataType::DOUBLE:
        return "float8";
    case DataType::BOOL:
        return "boolean";
    case DataType::DATE:
        return "date";
    default:
        return "";
    }
}