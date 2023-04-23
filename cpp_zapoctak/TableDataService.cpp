#include "TableDataService.h"
#include "xmlelements.h"
#include <vector>
#include <string>
#include "strategyContext.h"
#include <memory>



std::string TableDataService::getData(int rowIx, int columnIx)
{
	
	auto& column = table.columns.at(columnIx);
	auto& data= column.data;
	if (rowIx < data.size()) {
		return data.at(rowIx);
	}
	std::string& type = column.dataType;

	return StrategyContext::getStrategy(type)->getData(column.strategy);
}
