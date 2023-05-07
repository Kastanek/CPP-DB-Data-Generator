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
	/// <summary>
	/// Value for incrementing columns
	/// </summary>
	long increment;

	/// <summary>
	/// Seed for random number generator
	/// </summary>
	long seed;

	/// <summary>
	/// Random number to guarantee that the seed is unique for every column and every run of the application
	/// </summary>
	long sessionseed;

	/// <summary>
	/// Whether the column should be autoincrementing
	/// </summary>
	bool autoincrement;

	/// <summary>
	/// Percentage of null values in a column
	/// </summary>
	int nullPercent;

	/// <summary>
	/// Percentage of distinct values in a column
	/// </summary>
	int uniquePercent;

	/// <summary>
	/// Length of the data in a column if the datatype is string
	/// </summary>
	int length;

	/// <summary>
	/// Number of records in the table
	/// </summary>
	int records;

	/// <summary>
	/// Lower bound for the data in a column
	/// </summary>
	std::string upperBound;

	/// <summary>
	/// Upper bound for the data in a column
	/// </summary>
	std::string lowerBound;
public:
	GeneratingStrategy() {}
	GeneratingStrategy(bool autoincrement,int nullPercent,int uniquePercent,int length, int records,std::string upperBound,std::string lowerBound);
	/// <summary>
	/// Calculates the seed for random number generator based on the percent of unique values
	/// </summary>
	/// <param name="unique">Percent of unique values in a column</param>
	/// <returns>Seed for random data generation</returns>
	long getSeed(long unique);

	/// <summary>
	/// For autoincrementing columns, returns previous+1
	/// </summary>
	/// <returns>previous +1</returns>
	long getIncrement();

	/// <summary>
	/// Determines whether the column is autoincrementing
	/// </summary>
	/// <returns>true if it is autoincrementing</returns>
	bool isAutoIncrement() const;

	/// <summary>
	/// Getter for nullPercent
	/// </summary>
	/// <returns>The value of nullPercent field</returns>
	int getNullPercent() const;

	/// <summary>
	/// Getter for uniquePercent
	/// </summary>
	/// <returns>The value of uniquePercent field</returns>
	int getUniquePercent() const;

	/// <summary>
	/// Getter for length
	/// </summary>
	/// <returns>The value of length field</returns>
	int getLength() const;

	/// <summary>
	/// Getter for records
	/// </summary>
	/// <returns>TRhe value of records field</returns>
	int getRecords() const;

	/// <summary>
	/// Initializes sessionRandom unique seed for every column
	/// </summary>
	void initSeed();

	/// <summary>
	/// Getter for upperBound
	/// </summary>
	/// <returns>The value of upperBoundField</returns>
	const std::string& getUpperBound() const;

	/// <summary>
	/// Getter for lowerBound
	/// </summary>
	/// <returns>The value of lowerBound field</returns>
	const std::string& getLowerBound() const;
};
/// <summary>
/// Represents a column in a table, contains the data and the strategy for generating the data
/// </summary>
class Column {
private:
	/// <summary>
	/// Name of the column
	/// </summary>
	std::string name;

	/// <summary>
	/// Data type of the column
	/// </summary>
	std::string dataType;

	/// <summary>
	/// Whether the column can containm null values
	/// </summary>
	bool nullable;

	/// <summary>
	/// Whether the column should use strategy to generate data
	/// </summary>
	bool autogenerate;

	/// <summary>
	/// Number of clones of the column
	/// </summary>
	int clone;

	/// <summary>
	/// Data in the column
	/// </summary>
	std::vector<std::string> data;

	/// <summary>
	/// Strategy to generate data if autogenerate flag is set to true
	/// </summary>
	GeneratingStrategy strategy;

public:
	Column(std::string name, std::string dataType, bool nullable, bool autogenerate, int clone);
	Column(const Column& other);
	/// <summary>
	/// Getter for name
	/// </summary>
	/// <returns>Name of the column</returns>
	const std::string& getName() const;

	/// <summary>
	/// Sets the name for the cloned column, it just adds the index of the clone to the original name
	/// </summary>
	/// <param name="clone"></param>
	void setCloneName(int clone);

	/// <summary>
	/// Getter for nullable
	/// </summary>
	/// <returns>True whether nullable is set tot true</returns>
	bool getNullable() const;
	/// <summary>
	/// Getter for autogenerate
	/// </summary>
	/// <returns>true if autogenerate is set to true</returns>
	bool getAutogenerate() const;

	/// <summary>
	/// Getter for clone
	/// </summary>
	/// <returns>How many times the column should be cloned</returns>
	int getClone() const;

	/// <summary>
	/// Getetr for dataType
	/// </summary>
	/// <returns>data type of the column</returns>
	const std::string& getDataType() const;
	/// <summary>
	/// Getter for strategy
	/// </summary>
	/// <returns>Strategy for the column</returns>
	GeneratingStrategy& getStrategy();

	/// <summary>
	/// Adds and moves a new data to the column
	/// </summary>
	/// <param name="data">data as a string value</param>
	void addData(std::string&& data);

	/// <summary>
	/// Initializes the seed for the strategy of the column
	/// </summary>
	void initStrategySeed();

	/// <summary>
	/// Size of the data in the column
	/// </summary>
	/// <returns>Size of the data in the column</returns>
	std::size_t size() const;

	/// <summary>
	/// Sets and moves the strategy for the column
	/// </summary>
	/// <param name="strategy">Strategy to set</param>
	void setStrategy(GeneratingStrategy&& strategy);

	/// <summary>
	/// Iterator to iterate through column data
	/// </summary>
	/// <returns>begin</returns>
	std::vector<std::string>::const_iterator begin() const;

	/// <summary>
	/// Iterator to iterate through column data
	/// </summary>
	/// <returns>end</returns>
	std::vector<std::string>::const_iterator end() const;

	/// <summary>
	/// Getter for column's data at index
	/// </summary>
	/// <param name="idx">index of the data(row)</param>
	/// <returns>data at index</returns>
	const std::string& operator[](std::size_t idx) const;


};

/// <summary>
/// Represents the Tables to insert to the database
/// </summary>
class Table {
private:
	/// <summary>
	/// Number of records the table should have
	/// </summary>
	int records;

	/// <summary>
	/// By how many records should be inserted to the table = batch size
	/// Uses transactions
	/// </summary>
	int insertBy;

	/// <summary>
	/// Name of the table
	/// </summary>
	std::string name;

	/// <summary>
	/// Column of the table
	/// </summary>
	std::vector<Column> columns;

	/// <summary>
	/// Postprocessing SQL query to run after the table was succesfully created
	/// </summary>
	std::string postSql;
public:
	Table(std::string name, int records, int insertBy, std::string postSql);

	/// <summary>
	/// Getter for name
	/// </summary>
	/// <returns>Neame of the table</returns>
	std::string getName() const;

	/// <summary>
	/// Constructs and returns the insert query for the table that is used with prepared statement top insert the data
	/// </summary>
	/// <returns>string insertQuery</returns>
	std::string getInsertQuery() const;

	/// <summary>
	/// Getter for records
	/// </summary>
	/// <returns>Records in th table</returns>
	int getRecords() const;

	/// <summary>
	/// Getter for insertBy
	/// </summary>
	/// <returns>The value of insertBy</returns>
	int getInsertBy() const;

	/// <summary>
	/// Getter for postSql 
	/// </summary>
	/// <returns>Postprocessing query</returns>
	const std::string& getPostSql() const;

	/// <summary>
	/// Adds and moves new column to the table
	/// </summary>
	/// <param name="column">Column object</param>
	void addColumn(Column&& column);

	/// <summary>
	/// Set and moves the columns of the table
	/// </summary>
	/// <param name="columns">vector of Column objects</param>
	void setColumns(std::vector<Column>&& columns);

	/// <summary>
	/// How many columns the table has
	/// </summary>
	/// <returns>Number of columns in the table</returns>
	std::size_t size() const;

	/// <summary>
	/// Iterator to iterate throught the columns of the table
	/// </summary>
	/// <returns>begin</returns>
	std::vector<Column>::const_iterator begin() const;

	/// <summary>
	/// Iterator to iterate throught the columns of the table
	/// </summary>
	/// <returns>end</returns>
	std::vector<Column>::const_iterator end() const;

	/// <summary>
	/// For accesing the columns of the table
	/// </summary>
	/// <param name="idx">index of the column</param>
	/// <returns>Column at index</returns>
	Column& operator[](std::size_t idx);

	void process();


};

