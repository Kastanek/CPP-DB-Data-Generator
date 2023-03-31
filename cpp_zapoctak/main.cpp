#include<soci/soci.h>
#include<soci/sqlite3/soci-sqlite3.h>
#include<iostream>
#include <string>
#include "pugixml.hpp"
#include "xmlelements.h"
#include "generatingStrategy.h"
#include "xmlParser.h"

using namespace std;
using namespace soci;
using namespace pugi;
backend_factory const& backEnd = *soci::factory_sqlite3();
int main(int argc, char** argv) {
    vector<string> args(argv + 1, argv + argc);

    XMLParser parser;
    vector<Table> tabless;
    parser.parse(args.at(0).c_str(), tabless);
   
    

    for (auto&& a : tabless) {
        cout << a.name << " " << a.records << " " << a.insertBy << " " << a.sql << endl;
        for (auto&& c : a.columns) {
            cout << c.autogenerate << " " << c.clone << " " << c.dataType << " " << c.name << " " << c.nullable << endl;
            auto s = c.strategy;
            cout<<s.autoincrement<<" "<<s.length<<" "<<s.lowerBound<<" "<<s.upperBound<<" "<<s.nullPercent<<" "<<s.unique<<endl;
        }
        cout << " \n" << endl;
    }
}
