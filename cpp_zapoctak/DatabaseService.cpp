#include "DatabaseService.h"
#include<soci/soci.h>
#include<soci/sqlite3/soci-sqlite3.h>
#include<iostream>
#include "xmlelements.h"
#include "TableDataService.h"
#include <chrono>
#include<thread>
#include "strategyContext.h"
#include <random>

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
		string test = "test";
		indicator ind = i_null;
		int insertBy = table.insertBy > table.records ? table.records : table.insertBy;
		cout << insertBy << endl;

		StrategyContext::registerStrategies();
		vector<string> values;
		for (int row = 0; row < table.records; row += insertBy) {
			transaction tr(sql);
			{
				//values.reserve(table.columns.size());
				for (int i = 0; i < insertBy; i++) {
					if ((row + i) % 100000 == 0)
						cout << row + i << table.name << endl;
					for (int column = 0; column < table.columns.size(); column++) {

						values.push_back(service.getData(row + i, column));

					}
					for (auto const& e : values) {
						if (e.empty())
							stmt.exchange(use(e,ind));
						else
							stmt.exchange(use(e));
					}
					stmt.define_and_bind();
					stmt.execute(true);
					stmt.bind_clean_up();
					values.clear();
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

void DatabaseService::createTables(const std::vector<Table>& tables)
{
	auto start = chrono::high_resolution_clock::now();
	/*for (auto&& table : tables) {

		createTable(table);
	}*/
	std::vector<std::thread> threads;

	/*for (auto&& table : tables) {
		threads.emplace_back([this, table]() {
			createTable(table);
			});
	}*/
	for (auto&& table : tables) {
		createTable(table);
	}


	for (auto&& thread : threads) {
		thread.join();
	}
	auto end = chrono::high_resolution_clock::now();

	double duration = chrono::duration_cast<chrono::microseconds>(end - start).count() / 1000000.0;

	cout << "Execution time: " << duration << " seconds" << endl;
}
