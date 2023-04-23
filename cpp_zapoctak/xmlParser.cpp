#include <iostream>
#include<string>
#include <vector>
#include "xmlParser.h"
#include "pugixml.hpp"
#include "xmlelements.h"
#include "generatingStrategy.h"
using namespace std;
using namespace pugi;
bool XMLParser::parse(const char* path, vector<Table>& tabless) {
    pugi::xml_document doc;
    pugi::xml_parse_result result = doc.load_file(path);

    if (!result)
    {
        std::cerr << "XML file parsing failed: " << result.description() << std::endl;
        return 1;
    }

    pugi::xml_node tables = doc.child("tables");
    for (pugi::xml_node table = tables.child("table"); table; table = table.next_sibling("table"))
    {
        Table tabl;
        tabl.name = table.attribute("name").as_string();
        tabl.records = table.attribute("records").as_int();
        tabl.insertBy = table.attribute("insertBy").as_int();

        // Process columns
        pugi::xml_node columns = table.child("columns");

        for (pugi::xml_node column = columns.child("column"); column; column = column.next_sibling("column"))
        {
            Column columnss;
            columnss.name = column.attribute("name").as_string();
            columnss.dataType = column.attribute("type").as_string();
            columnss.nullable = column.attribute("nullable").as_bool(true);
            columnss.clone = column.attribute("clone").as_int();
            columnss.autogenerate = column.attribute("autogenerate").as_bool();

            // Process column data and strategy
            pugi::xml_node data = column.child("data");
            for (pugi::xml_node value = data.child("value"); value; value = value.next_sibling("value"))
            {
                std::string dataValue = value.text().get();
                columnss.addData(move(dataValue));
                // process data value
            }

            pugi::xml_node strategy = column.child("strategy");
            GeneratingStrategy strategies;
            if (!strategy.empty())
            {
                bool autoincrement = strategy.attribute("autoincrement").as_bool();

                // Process faker strategy
                pugi::xml_node faker = strategy.child("faker");
                if (!faker.empty())
                {
                    std::string locale = faker.attribute("locale").as_string();
                    std::string description = faker.child_value("description");
                    // process faker strategy
                }

                // Process other strategies
                strategies.length = strategy.child("length").text().as_int();
                strategies.lowerBound = strategy.child("lowerBound").text().get();
                strategies.upperBound = strategy.child("upperBound").text().get();
                strategies.unique = strategy.child("uniquePercent").text().as_int();
                strategies.nullPercent = strategy.child("nullPercent").text().as_int();
                strategies.records=tabl.records;
                columnss.strategy = strategies;
                cout << strategy.child("uniquePercent").text().as_int() << endl;

                // process other strategies
            }
            tabl.columns.push_back(columnss);
        }

        // Process SQL post-processing
        tabl.sql = table.child_value("sqlpostprocessing");
        // process SQL post-processing
        tabless.push_back(move(tabl));
    }
}


