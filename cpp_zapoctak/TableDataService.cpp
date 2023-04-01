#include "TableDataService.h"
#include "xmlelements.h"
#include <vector>
#include <string>

std::string TableDataService::getData(int row, int column)
{
    auto data = table.columns.at(column).data;
    if (  row<data.size()) {
        return data.at(row);
    }
    return "strategy";
}
