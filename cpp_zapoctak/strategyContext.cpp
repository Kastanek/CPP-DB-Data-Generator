#include <map>
#include <memory>
#include "StrategyContext.h"


StrategyContext::StrategyContext()
{
    strategies.emplace("int", std::make_unique<IntegerDataStrategy>());
    strategies.emplace("double", std::make_unique<DoubleDataStrategy>());
    strategies.emplace("string", std::make_unique<StringDataStrategy>());
    strategies.emplace("date", std::make_unique<DateDataStrategy>());
    strategies.emplace("long long", std::make_unique<LongLongDataStrategy>());
    strategies.emplace("unsigned long long", std::make_unique<UnsignedLongLongDataStrategy>());
}
 DataStrategy& StrategyContext::getStrategy(const std::string& dataType) {
    auto it = strategies.find(dataType);
    if (it == strategies.end()) {
        throw std::invalid_argument("Invalid data type");
    }
    return *it->second;
}
