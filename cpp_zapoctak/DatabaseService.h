#pragma once
#include "xmlelements.h"
#include<vector>
#include<string>
#include<soci/soci.h>
#include<map>

class DatabaseService {
private:
	void createTable(const Table& table);
	soci::data_type getDataType(const std::string dataType);
	std::map<std::string, soci::data_type> dataTypes{ {"string",soci::dt_string}, {"int", soci::dt_integer}, {"double",soci::dt_double}, {"date",soci::dt_date}};
	void insertData(const Table& table);
public:
	void createTables(const std::vector<Table>& tables);
};