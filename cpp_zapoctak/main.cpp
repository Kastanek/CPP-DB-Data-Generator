#include <iostream>
#include "pugixml.hpp"
#include <soci/soci.h>
#include <soci/sqlite3/soci-sqlite3.h>
#include <string>
#include "DatabaseService.h"
#include "Xmlelements.h"
#include "XmlParser.h"
//sqlite viewer https://inloop.github.io/sqlite-viewer/
//https://sqliteviewer.app/
using namespace std;
using namespace soci;
using namespace pugi;

//find suitable class
void processTable(Table& table) {
    vector<Column> newColumns;
    for (auto&& c : table.getColumns()) {
        c.initStrategySeed();
        newColumns.push_back(c);
        for (int i = 1; i <c.getClone(); i++) {
            Column clone(c);
            clone.setCloneName(c.getName(), i + 1);
            clone.initStrategySeed();
            newColumns.push_back(clone);
        }
    }
    table.setColumns(move( newColumns));
}
int main(int argc, char** argv) {
    vector<string> args(argv + 1, argv + argc);

    XMLParser parser;
    vector<Table> tabless;
    parser.parse(args.at(0).c_str(), tabless);
    DatabaseService service;
    for (auto&& t : tabless) {
		processTable(t);
	}
    service.createTables(tabless);
  
    return 0;
}
