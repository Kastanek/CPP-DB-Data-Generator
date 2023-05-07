#include <memory>
#include <string>
#include <vector>
#include "StrategyContext.h"
#include "TableDataService.h"
#include "Xmlelements.h"


using namespace std;
TableDataService::TableDataService(const Table& table):table(table) {}

string TableDataService::getData(int rowIx, int columnIx) {
    auto& column = table.getColumns().at(columnIx);
    auto& data = column.getData();
    if (rowIx < data.size()) {
        return data.at(rowIx);
    }
    else if (!column.getAutogenerate()) {
        return EMPTY;
    }
    const std::string& type = column.getDataType();
    return strategyContext.getStrategy(type).getData(column.getStrategy());
}
