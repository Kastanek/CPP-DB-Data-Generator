#include <iostream>
#include "pugixml.hpp"
#include <soci/soci.h>
#include <soci/sqlite3/soci-sqlite3.h>
#include <string>
#include "DatabaseService.h"
#include "GeneratingStrategy.h"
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
    for (auto&& c : table.columns) {
        c.strategy.initSeed();
        newColumns.push_back(c);
        for (int i = 1; i <c.clone; i++) {
            Column clone(c);
            clone.name += to_string(i + 1);
            clone.strategy.initSeed();
            newColumns.push_back(clone);
        }
    }
    table.columns = newColumns;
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
   
   

    /*for (auto&& a : tabless) {
        cout << a.name << " " << a.records << " " << a.insertBy << " " << a.postSql << endl;
        for (auto&& c : a.columns) {
            cout << c.autogenerate << " " << c.clone << " " << c.dataType << " " << c.name << " " << c.nullable << endl;
            auto s = c.strategy;
            cout<<s.autoincrement<<" "<<s.length<<" "<<s.lowerBound<<" "<<s.upperBound<<" "<<s.nullPercent<<" "<<s.unique<<endl;
        }
        cout << " \n" << endl;
    }*/
    return 0;
}
