#pragma once

#include <string>
#include "Xmlelements.h"

/// <summary>
/// Base class for data generation strategies
/// Uses the Strategy Design pattern, new strategies can be simply defined by inheriting and overriding the getData method
/// </summary>
class DataStrategy {
public:
	/// <summary>
	/// Calculates the data for a given strategy based on the XML configuration strategy tag properties
	/// </summary>
	/// <param name="strategy"></param>
	/// <returns>string representation of the data to insert to the database</returns>
	virtual std::string getData(GeneratingStrategy& strategy) = 0;

protected:
	long calculateSeed(GeneratingStrategy& strategy);
	bool null(int nullPercent, std::mt19937& rng);
};

/// <summary>
/// Strategy for generating integer data 
/// </summary>
class IntegerDataStrategy : public DataStrategy {
public:
	std::string getData(GeneratingStrategy& strategy) override;
};

/// <summary>
/// Strategy for generating double data
/// </summary>
class DoubleDataStrategy : public DataStrategy {
public:
	std::string getData(GeneratingStrategy& strategy) override;
};

/// <summary>
/// Strategy for generating string data
/// </summary>
class StringDataStrategy : public DataStrategy {
public:
	std::string getData(GeneratingStrategy& strategy) override;
};

/// <summary>
/// Strategy for generating date data
/// </summary>
class DateDataStrategy : public DataStrategy {
public:
	std::string getData(GeneratingStrategy& strategy) override;

private:
	/// <summary>
	/// Helper function to parse a date string in the format DD - MM - YYYY
	/// </summary>
	std::tm parseDate(const std::string& dateStr);
};

/// <summary>
/// Strategy for generating long long data
/// </summary>
class LongLongDataStrategy :public DataStrategy {
public:
	std::string getData(GeneratingStrategy& strategy) override;
};

/// <summary>
/// Strategy for generating unsigned long long data
/// </summary>
class UnsignedLongLongDataStrategy :public DataStrategy {
public:
	std::string getData(GeneratingStrategy& strategy) override;
};