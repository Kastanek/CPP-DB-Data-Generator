#pragma once
#include "xmlelements.h"
#include<vector>
#include<string>
#include "seeder.h"
class TableDataService {
private:
	Table table;

public:
	TableDataService(const Table& t) :table(t) {};
	std::string getData(int row, int column);
};