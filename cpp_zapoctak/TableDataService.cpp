#include <memory>
#include <string>
#include <vector>
#include "StrategyContext.h"
#include "TableDataService.h"
#include "Xmlelements.h"


using namespace std;
TableDataService::TableDataService(const Table& table):table(table) {}

string TableDataService::getData(int rowIx, int columnIx) {
    auto& column = table.columns.at(columnIx);
    auto& data = column.data;
    if (rowIx < data.size()) {
        return data.at(rowIx);
    }
    else if (!column.autogenerate) {
        return EMPTY;
    }
    std::string& type = column.dataType;
    return strategyContext.getStrategy(type).getData(column.strategy);
}
