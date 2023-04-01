#include "DatabaseService.h"
#include<soci/soci.h>
#include<soci/sqlite3/soci-sqlite3.h>
#include<iostream>
#include "xmlelements.h"
#include "TableDataService.h"
using namespace std;
using namespace soci;
backend_factory const& backEnd = *soci::factory_sqlite3();
void DatabaseService::createTable(const Table& table)
{
	try
	{
		session sql(backEnd, "../data/mydatabase2.db");

		{
			sql.drop_table("MyTable");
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
		auto insertQuery = table.getInsertQuery();
		soci::statement stmt = (sql.prepare << insertQuery);
		TableDataService service(table);
		string value;
		indicator ind = i_null;
		for (int row = 0; row < table.records; row+=50000) {
			transaction tr(sql); 
			{
				for (int i = 0; i < 50000; i++) {
					for (int column = 0; column < 2; column++) {

						value = service.getData(row+i, column);
						//cout << value << endl;
						if (value.empty())
							stmt.exchange(soci::use(value, ind));
						else
							stmt.exchange(soci::use(value));
					}

					stmt.define_and_bind();
					stmt.execute(true);
					stmt.bind_clean_up();
				}
			}
			tr.commit();
		}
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
