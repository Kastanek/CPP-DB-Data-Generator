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
int main(int argc, char** argv) {
    vector<string> args(argv + 1, argv + argc);
    XMLParser parser;
    vector<Table> tables;
    parser.parse(args.at(0).c_str(), tables);
    DatabaseService service;
    service.createTables(tables);
    return 0;
}
