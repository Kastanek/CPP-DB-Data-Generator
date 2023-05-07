#include <iostream>
#include <string>
#include <vector>
#include "XMLelements.h"
#include "pugixml.hpp"
#include "Xmlelements.h"
#include "XmlParser.h"

using namespace std;
using namespace pugi;

bool XMLParser::parse(const char* path, vector<Table>& tables) {
	xml_document doc;
	xml_parse_result result = doc.load_file(path);

	if (!result)
	{
		cerr << "XML file parsing failed: " << result.description() << endl;
		return 1;
	}

	xml_node xmlTables = doc.child("tables");
	int i = 1;
	for (xml_node xmlTable = xmlTables.child("table"); xmlTable; xmlTable = xmlTable.next_sibling("table"))
	{
		Table table(
			xmlTable.attribute("name").as_string("MyTable"),
			xmlTable.attribute("records").as_int(),
			xmlTable.attribute("insertBy").as_int(10000),
			xmlTable.child_value("sql")
		);


		// Process columns
		xml_node xmlColumns = xmlTable.child("columns");

		// Process column data and strategy
		for (xml_node xmlColumn = xmlColumns.child("column"); xmlColumn; xmlColumn = xmlColumn.next_sibling("column"))
		{
			Column column(
				xmlColumn.attribute("name").as_string(),
				xmlColumn.attribute("type").as_string("string"),
				xmlColumn.attribute("nullable").as_bool(true),
				xmlColumn.attribute("autogenerate").as_bool(false),
				xmlColumn.attribute("clone").as_int(1)
			);

			xml_node xmlData = xmlColumn.child("data");
			for (xml_node xmlValue = xmlData.child("value"); xmlValue; xmlValue = xmlValue.next_sibling("value"))
			{
				string dataValue = xmlValue.text().get();
				column.addData(move(dataValue));
				// process data value
			}

			xml_node xmlStrategy = xmlColumn.child("strategy");


			// Process strategies

			GeneratingStrategy strategy(
				xmlStrategy.attribute("autoincrement").as_bool(false),
				xmlStrategy.child("nullPercent").text().as_int(0),
				xmlStrategy.child("uniquePercent").text().as_int(100),
				xmlStrategy.child("length").text().as_int(8),
				table.getRecords(),
				xmlStrategy.child("upperBound").text().get(),
				xmlStrategy.child("lowerBound").text().get()
			);

			column.setStrategy(move(strategy));

			// process other strategies



			column.initStrategySeed();
			table.addColumn(move(column));

			for (int i = 1; i < column.getClone(); i++) {
				Column clone(column);
				clone.setCloneName(i + 1);
				clone.initStrategySeed();
				table.addColumn(move(clone));
			}
		}


		// process SQL post-processing
		tables.push_back(move(table));
	}
}


