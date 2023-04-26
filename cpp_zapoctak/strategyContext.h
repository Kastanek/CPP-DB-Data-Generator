#pragma once
#include <map>
#include<string>
#include<memory>
#include "dataStrategy.h"
class StrategyContext {
private:
	static std::map<std::string, std::unique_ptr<DataStrategy>> strategies;
	StrategyContext() = delete;
public:
	static void registerStrategies();
	const static  std::unique_ptr<DataStrategy>& getStrategy(const std::string& dataType);
	
};