#pragma once
#include <map>
#include<string>
#include<memory>
#include "dataStrategy.h"
/// <summary>
/// Manages all the DataStrategies as singletons
/// </summary>
class StrategyContext {
private:
	/// <summary>
	/// Map of all the strategies where key is the data type from XML configuration file
	/// </summary>
	std::map<std::string, std::unique_ptr<DataStrategy>> strategies;
public:
    StrategyContext();
	/// <summary>
	/// Returns reference to the strategy based on dataType specifier
	/// </summary>
	DataStrategy& getStrategy(const std::string& dataType);
	
};