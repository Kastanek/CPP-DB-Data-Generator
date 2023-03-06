#pragma once
#include <iostream>
#include <string>
#include "data.h"
#include "dataType.h"
#include "generatingStrategy.h"
struct Column {

	std::string name;
	DataType dataType = DataType::STRING;
	bool nullable = true;
	bool autogenerate;
	int clone = 1;
	Data data;
	GeneratingStrategy strategy;
	//StrategyService* service = nullptr;

	Column() = default;

	Column(const Column& column, const std::string& newName) :
		name(newName),
		dataType(column.dataType),
		nullable(column.nullable),
		autogenerate(column.autogenerate),
		data(column.data),
		strategy(column.strategy),
		//service(column.service)
	{}

	void setName(const std::string& name) {
		this->name = name;
	}
};