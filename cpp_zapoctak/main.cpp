#include<soci/soci.h>
#include<soci/sqlite3/soci-sqlite3.h>
#include<iostream>
#include <string>
#include "pugixml.hpp"

using namespace std;
using namespace soci;
using namespace pugi;
backend_factory const& backEnd = *soci::factory_sqlite3();
int main() {

    try {
        // Connect to the database
        session sql(backEnd, "mydatabase2.db");

        /*/ // Create a table with two columns
         sql << "CREATE TABLE mytable (id INT, name TEXT)";

         // Insert data into the table
         std::string name = "Alice";
         int id = 1;
         sql << "INSERT INTO mytable (id, name) VALUES (:id, :name)", soci::use(id), soci::use(name);

         // Insert more data into the table
         name = "Bob";
         id = 2;
         sql << "INSERT INTO mytable (id, name) VALUES (:id, :name)", soci::use(id), soci::use(name);

         std::cout << "Table created and data inserted successfully\n";*/
        string x;
        sql << "SELECT * FROM mytable", into(x);
        cout << x;
    }
    catch (exception& e) {
        cout << e.what() << endl;
    }

    cout << "\nParsing employees data (sample.xml).....\n\n";

    xml_document doc;

    // load the XML file
    if (!doc.load_file("sample.xml")) return -1;

    xml_node tools = doc.child("EmployeesData").child("Employees");


    for (xml_node_iterator it = tools.begin(); it != tools.end(); ++it)
    {
        cout << "Employees:";

        for (xml_attribute_iterator ait = it->attributes_begin();
            ait != it->attributes_end(); ++ait)
        {
            cout << " " << ait->name() <<
                "=" << ait->value();
        }

        cout << endl;
    }

    cout << endl;
    return 0;
}
