#pragma once
#include "xmlelements.h"
#include<vector>
#include<string>
class TableDataService {
private:
	Table table;

public:
	TableDataService(const Table& t) :table(t) {};
	std::string getData(int row, int column);
};