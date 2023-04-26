#include <iostream>
#include<string>
#include <vector>
#include "xmlParser.h"
#include "pugixml.hpp"
#include "xmlelements.h"
#include "generatingStrategy.h"
using namespace std;
using namespace pugi;
bool XMLParser::parse(const char* path, vector<Table>& tables) {
    pugi::xml_document doc;
    pugi::xml_parse_result result = doc.load_file(path);

    if (!result)
    {
        std::cerr << "XML file parsing failed: " << result.description() << std::endl;
        return 1;
    }

    pugi::xml_node xmlTables = doc.child("tables");
    for (pugi::xml_node xmlTable = xmlTables.child("table"); xmlTable; xmlTable = xmlTable.next_sibling("table"))
    {
        Table table;
        table.name = xmlTable.attribute("name").as_string();
        table.records = xmlTable.attribute("records").as_int();
        table.insertBy = xmlTable.attribute("insertBy").as_int();

        // Process columns
        pugi::xml_node xmlColumns = xmlTable.child("columns");

        for (pugi::xml_node xmlColumn = xmlColumns.child("column"); xmlColumn; xmlColumn = xmlColumn.next_sibling("column"))
        {
            Column column;
            column.name = xmlColumn.attribute("name").as_string();
            column.dataType = xmlColumn.attribute("type").as_string();
            column.nullable = xmlColumn.attribute("nullable").as_bool(true);
            column.clone = xmlColumn.attribute("clone").as_int();
            column.autogenerate = xmlColumn.attribute("autogenerate").as_bool();

            // Process column data and strategy
            pugi::xml_node xmlData = xmlColumn.child("data");
            for (pugi::xml_node xmlValue = xmlData.child("value"); xmlValue; xmlValue = xmlValue.next_sibling("value"))
            {
                std::string dataValue = xmlValue.text().get();
                column.addData(move(dataValue));
                // process data value
            }

            pugi::xml_node xmlStrategy = xmlColumn.child("strategy");
            GeneratingStrategy strategy;
            if (!xmlStrategy.empty())
            {
                bool autoincrement = xmlStrategy.attribute("autoincrement").as_bool();

                // Process faker strategy
                pugi::xml_node faker = xmlStrategy.child("faker");
                if (!faker.empty())
                {
                    std::string locale = faker.attribute("locale").as_string();
                    std::string description = faker.child_value("description");
                    // process faker strategy
                }

                // Process other strategies
                strategy.length = xmlStrategy.child("length").text().as_int();
                strategy.lowerBound = xmlStrategy.child("lowerBound").text().get();
                strategy.upperBound = xmlStrategy.child("upperBound").text().get();
                strategy.unique = xmlStrategy.child("uniquePercent").text().as_int();
                strategy.nullPercent = xmlStrategy.child("nullPercent").text().as_int();
                strategy.records=table.records;
                column.strategy = strategy;
                cout << xmlStrategy.child("uniquePercent").text().as_int() << endl;

                // process other strategies
            }
            table.columns.push_back(move(column));
        }

        // Process SQL post-processing
        table.sql = xmlTable.child_value("sqlpostprocessing");
        // process SQL post-processing
        tables.push_back(move(table));
    }
}


