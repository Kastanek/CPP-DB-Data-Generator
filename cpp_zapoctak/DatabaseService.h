#pragma once
#include "xmlelements.h"
#include<vector>
#include<string>
#include<soci/soci.h>
#include<soci/sqlite3/soci-sqlite3.h>
#include<map>

class DatabaseService {
private:
	void createTable(const Table& table,soci::session& sql);
	void insertData(const Table& table,soci::session&sql);
	void postProcessing(const Table& table, soci::session& sql);
	soci::data_type getDataType(const std::string dataType);
	std::map<std::string, soci::data_type> dataTypes{ {"string",soci::dt_string}, {"int", soci::dt_integer}, {"double",soci::dt_double}, {"date",soci::dt_date}};
public:
	void createTables(const std::vector<Table>& tables);
};