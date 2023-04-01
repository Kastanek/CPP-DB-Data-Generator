#include "DatabaseService.h"
#include<soci/soci.h>
#include<soci/sqlite3/soci-sqlite3.h>
#include<iostream>
#include "xmlelements.h"
using namespace std;
using namespace soci;
backend_factory const& backEnd = *soci::factory_sqlite3();
void DatabaseService::createTable(const Table& table)
{

	try
	{
		session sql(backEnd, "mydatabase2.db");
		{
			ddl_type ddl = sql.create_table(table.name);
			for (auto&& column : table.columns)
			{
				if (column.nullable)
					ddl.column(column.name, getDataType(column.dataType));
				else
					ddl.column(column.name, getDataType(column.dataType))("NOT NULL");

			}
		}


		// prepare statement
		soci::statement stmt = (sql.prepare << "INSERT INTO MyTable(MyColumn,MyColumn2) VALUES(:val1, :val2)");


		for (int i = 0; i < 2; i++) {

		stmt.exchange(soci::use(table.columns.at(i).data.at(i)));
		}

		stmt.define_and_bind();
		stmt.execute(true);
		stmt.bind_clean_up();



		


		//soci::statement stmt = (sql.prepare << "INSERT INTO MyTable (MyColumn) VALUES (:value1");

		//// Bind values to the placeholders in the statement
		//string value1 = "world";
		//std::string value2 = "hello";
		//stmt.exchange(soci::use(value1));
		////stmt.exchange(soci::use(value2));

		//stmt.define_and_bind();
		//stmt.execute(true);
		//stmt.bind_clean_up();


		/*for (int i = 0; i < table.records; i++) {
			for (auto&& column : table.columns)
			{
				stmt.exchange(use(column.data.at(i)));

			}
			stmt.execute(true);


		}*/
	}
	catch (std::exception const& e)
	{
		cerr << e.what() << endl;
	}

}

soci::data_type DatabaseService::getDataType(const std::string dataType)
{
	auto it = dataTypes.find(dataType);

	if (it == dataTypes.end()) {

		return dataTypes["string"];

	}
	return it->second;
}

void DatabaseService::insertData(const Table& table)
{
	for (int i = 0; i < table.records; i++) {
		for (auto&& column : table.columns)
		{


		}
	}

}

void DatabaseService::createTables(const std::vector<Table>& tables)
{
	for (auto&& table : tables) {

		createTable(table);
	}
}
