#include "TableDataService.h"
#include "xmlelements.h"
#include <vector>
#include <string>
#include "strategyContext.h"
#include <memory>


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
