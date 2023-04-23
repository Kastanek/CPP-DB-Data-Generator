#pragma once

#include <iostream>
#include <string>
#include "generatingStrategy.h"
#include "xmlelements.h"
#include<vector>
#include<ostream>
#include<sstream>
struct Column {

	std::string name;
	std::string dataType;
	bool nullable;
	bool autogenerate;
	int clone;
	std::vector<std::string> data;
	GeneratingStrategy strategy;
	//StrategyService* service = nullptr;


	Column() :
		name(name),
		dataType(dataType),
		nullable(true),
		autogenerate(true),
		strategy(strategy),
		clone(1)
		//service(column.service)
	{}
	Column(const Column& other) :
		name(other.name),
		dataType(other.dataType),
		nullable(other.nullable),
		autogenerate(other.autogenerate),
		clone(other.clone),
		data(other.data),
		strategy(other.strategy)
	{}
	

	void setName(const std::string&& name) {
		this->name = name;
	}
	void addData(std::string d) {
		data.push_back(d);
	}
	void setStrategy(GeneratingStrategy& strategy) {
		this->strategy = strategy;
	}

};


struct Table {
	int records;
	int insertBy = 1000;
	std::string name;
	std::vector<Column> columns;
	std::string sql;

	std::string getInsertQuery() const {
		//TODO extremely uneffective and ugly
		std::vector<std::string> names;
		for (const auto& column : columns) {
			names.push_back(column.name);
		}

		std::ostringstream oss;
		oss << "INSERT INTO "<<name<<"(";
		for (size_t i = 0; i < names.size(); ++i) {
			if (i != 0) {
				oss << ", ";
			}
			oss << names[i];
		}
		oss << ") VALUES(";
		for (size_t i = 0; i < names.size(); ++i) {
			if (i != 0) {
				oss << ", ";
			}
			oss << ":";
			oss << names[i];
		}
		oss << ")";
		std::cout << oss.str();
		return oss.str();

	}

};

