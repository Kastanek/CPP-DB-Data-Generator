#pragma once

#include <iostream>
#include <ostream>
#include <sstream>
#include <string>
#include <vector>
#include "GeneratingStrategy.h"
#include "Xmlelements.h"
struct Column {

	std::string name;
	std::string dataType;
	bool nullable;
	bool autogenerate;
	int clone;
	std::vector<std::string> data;
	GeneratingStrategy strategy;


	Column() :
		name(name),
		dataType(dataType),
		nullable(true),
		autogenerate(true),

		strategy(strategy),
		clone(1)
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

	void addData(std::string d) {
		data.push_back(d);
	}


};


struct Table {
	int records;
	int insertBy = 1000;
	std::string name;
	std::vector<Column> columns;
	std::string postSql;

	std::string getInsertQuery() const {
		std::ostringstream oss;
		oss << "INSERT INTO " << name << "(";

		// Append column names to the query string
		std::string sep = "";
		for (const auto& column : columns) {
			oss << sep << column.name;
			sep = ", ";
		}

		// Append parameter placeholders to the query string
		oss << ") VALUES(";
		sep = "";
		for (const auto& column : columns) {
			oss << sep << ":" << column.name;
			sep = ", ";
		}

		oss << ")";
		std::cout << oss.str();
		return oss.str();
	}

};

