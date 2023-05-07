#include <chrono>
#include <iostream>
#include <random>
#include <soci/soci.h>
#include <soci/sqlite3/soci-sqlite3.h>
#include <thread>
#include "DatabaseService.h"
#include "Xmlelements.h"
#include "StrategyContext.h"
#include "TableDataService.h"

using namespace std;
using namespace soci;

backend_factory const& backEnd = *soci::factory_sqlite3();


soci::data_type DatabaseService::getDataType(const std::string& dataType)
{
	auto it = dataTypes.find(dataType);

	if (it == dataTypes.end()) {

		return dataTypes["string"];

	}
	return it->second;
}
void DatabaseService::createTable(const Table& table, session& sql)
{
	ddl_type ddl = sql.create_table(table.getName());
	for (auto&& column : table)
	{
		if (column.getNullable())
			ddl.column(column.getName(), getDataType(column.getDataType()));
		else
			ddl.column(column.getName(), getDataType(column.getDataType()))("NOT NULL");
	}
}

void DatabaseService::insertData(const Table& table, session& sql)
{
	TableDataService service(table);
	indicator ind = i_null;
	// prepare statement 
	auto insertQuery = table.getInsertQuery();
	soci::statement stmt = (sql.prepare << insertQuery);
	int insertBy = table.getInsertBy() > table.getInsertBy() ? table.getRecords() : table.getInsertBy();

	vector<string> values;
	cout << "Inserting " << table.getRecords() << " records into table " << table.getName() << endl;
	int toInsert = table.getRecords();
	for (int row = 0; row < table.getRecords(); row += insertBy) {
		transaction tr(sql);
		{
			values.reserve(table.size());
			for (int i = 0; i < insertBy; i++) {
				if (row+i >= table.getRecords()) break;
				for (int column = 0; column < table.size(); column++) {

					values.push_back(service.getData(row + i, column));

				}
				for (auto const& e : values) {
					if (e.empty())
						stmt.exchange(use(e, ind));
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
		cout << "Transaction of " << (toInsert > insertBy ? insertBy : toInsert) << " records was performed";
		toInsert -= insertBy;
		if (toInsert > 0)
			cout << ", " << toInsert << " records remain to insert" << endl;
	}
	cout << endl << endl;
	cout << "Data for table " << table.getName() << " were succesfully inserted" << endl;
}

void DatabaseService::postProcessing(const Table& table, soci::session& sql)
{
	if (table.getPostSql().empty()) return;
	sql << table.getPostSql();
}



void DatabaseService::createTables(const std::vector<Table>& tables, const std::string& databaseString)
{
	auto start = chrono::high_resolution_clock::now();


	for (auto&& table : tables) {
		try {
			session sql(backEnd, databaseString);
			createTable(table, sql);
			insertData(table, sql);
			postProcessing(table, sql);
			cout << endl;
		}
		catch (std::exception const& e)
		{
			cerr << e.what() << endl;
		}
	}

	auto end = chrono::high_resolution_clock::now();

	double duration = chrono::duration_cast<chrono::microseconds>(end - start).count() / 1000000.0;

	cout << "Execution time: " << duration << " seconds" << endl;
}
