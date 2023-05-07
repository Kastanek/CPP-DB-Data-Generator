#pragma once

#include <map>
#include <soci/soci.h>
#include <soci/sqlite3/soci-sqlite3.h>
#include <string>
#include <vector>
#include "Xmlelements.h"

/// <summary>
/// Service class responsible for tables creation, data insertion and post processing
/// </summary>
class DatabaseService {
private:
	/// <summary>
	/// Creates table in database based on Table object and soci session that defines the database connection
	/// The function uses portable DDL queries via dedicated SOCI functions to create the table in a way that is portable across different database servers
	/// </summary>
	/// <param name="table">Table to create in a database</param>
	/// <param name="sql">SQL session defining database connection</param>
	void createTable(const Table& table,soci::session& sql);

	/// <summary>
	/// Inserts data to table in database based on Table object and soci session that defines the database connection
	/// The function uses constructed insert query with dynamic values binding to insert data to the table
	/// The function uses transactions to speed up the insertion process
	/// </summary>
	/// <param name="table">Table to create in a database</param>
	/// <param name="sql">SQL session defining database connection</param>
	void insertData(const Table& table,soci::session&sql);

	/// <summary>
	/// Performs post processing query on the constructed table
	/// </summary>
	/// <param name="table">Table to create in a database</param>
	/// <param name="sql">SQL session defining database connection</param>
	void postProcessing(const Table& table, soci::session& sql);

	/// <summary>
	/// Converts string data type provided in XML configuration file to soci defined data type
	/// </summary>
	/// <param name="dataType">Desired column type provided in XML configuration file</param>
	/// <returns>soci defined data type for the column</returns>
	soci::data_type getDataType(const std::string& dataType);

	/// <summary>
	/// Mapping between XML configuration supported types and soci types
	/// </summary>
	std::map<std::string, soci::data_type> dataTypes{ 
		{"string",soci::dt_string}, 
		{"int", soci::dt_integer},
		{"double",soci::dt_double}, 
		{"date",soci::dt_date},
		{"long long",soci::dt_long_long},
		{"unsigned long long",soci::dt_unsigned_long_long}
	};
public:
	/// <summary>
	/// Creates all the tables in database based on provided vector of Table objects
	/// Is the entry point for the DatabaseService class
	/// </summary>
	/// <param name="tables">vector of Table objects to insert to a database</param>
	/// <param name="databaseString">databse configuration string</param>
	void createTables(const std::vector<Table>& tables, const std::string & databaseString);
};