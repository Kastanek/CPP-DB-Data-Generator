#pragma once

#include <iostream>
#include <ostream>
#include <random>
#include <sstream>
#include <string>
#include <vector>
#include "Xmlelements.h"


//Builder patter would be a better option to those long constructors, but since we use them only once, I decided not to implement them, here is a small satisfaction at least [](

/// <summary>
/// Configuration strategy parsed from XML for generating data that is passed to the DataStrategy classes to generate the data
/// </summary>
class GeneratingStrategy {
private:
	long increment;
	long seed;
	long sessionseed;
	bool autoincrement;
	int nullPercent;
	int uniquePercent;
	int length;
	int records;
	std::string upperBound;
	std::string lowerBound;
public:
	GeneratingStrategy() {}
	GeneratingStrategy(bool autoincrement,int nullPercent,int uniquePercent,int length, int records,std::string upperBound,std::string lowerBound);
	long getSeed(long unique);
	long getIncrement();
	bool isAutoIncrement() const;
	int getNullPercent() const;
	int getUniquePercent() const;
	int getLength() const;
	int getRecords() const;
	void initSeed();
	const std::string& getUpperBound() const;
	const std::string& getLowerBound() const;
};
class Column {
private:
	std::string name;
	std::string dataType;
	bool nullable;
	bool autogenerate;
	int clone;
	std::vector<std::string> data;
	GeneratingStrategy strategy;

public:
	Column(std::string name, std::string dataType, bool nullable, bool autogenerate, int clone);
	Column(const Column& other);
	const std::string& getName() const;
	void setCloneName(const std::string& name,int clone);
	bool getNullable() const;
	bool getAutogenerate() const;
	int getClone() const;
	const std::string& getDataType() const;
	GeneratingStrategy& getStrategy();
	const std::vector<std::string>& getData() const;
	void addData(std::string&& data);
	void initStrategySeed();
	void setStrategy(GeneratingStrategy&& strategy) {
		this->strategy = std::move(strategy);
	}


};


class Table {
private:
	int records;
	int insertBy = 1000;
	std::string name;
	std::vector<Column> columns;
	std::string postSql;
public:
	Table(std::string name, int records, int insertBy, std::string postSql);
	std::string getName() const;
	std::string getInsertQuery() const;
	std::vector<Column>& getColumns();
	int getRecords() const;
	int getInsertBy() const;
	const std::string& getPostSql() const;
	void addColumn(Column&& column);
	void setColumns(std::vector<Column>&& columns);
	std::size_t size() const;
	std::vector<Column>::const_iterator begin() const { return columns.cbegin(); }
	std::vector<Column>::const_iterator end() const  { return columns.cend(); }


};

