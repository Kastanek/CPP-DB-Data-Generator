#pragma once

#include <string>
#include <vector>
#include "StrategyContext.h"
#include "Xmlelements.h"

/// <summary>
/// Responsible for calculating Data to insert to a table
/// </summary>
class TableDataService {
private:
	/// <summary>
	/// Table to generate the data for
	/// </summary>
	Table table;

	/// <summary>
	/// Strategy context managing defined startegies
	/// </summary>
	/// <param name="table"></param>
	StrategyContext strategyContext;

	const std::string EMPTY = "";

public:
	/// <summary>
	/// Constructor taking the table to generate the data for
	/// </summary>
	TableDataService(const Table& table);

	/// <summary>
	/// Generates the data for the table in a cell at given row and column index
	/// Uses either the data or the strategy provided in XML configuration file.
	/// Uses Strategy context with defined DataStrategies to generate the data in case of autogenerate flag set to true
	/// </summary>
	/// <param name="row">Row index</param>
	/// <param name="column">Column index</param>
	/// <returns>Data to insert to the cell at row, column in the table</returns>
	std::string getData(int rowIx, int columnIx);
};