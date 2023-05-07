#pragma once

#include <string>
#include <vector>
#include "Xmlelements.h"

/// <summary>
/// Responsible for parsing the XML configuration file
/// </summary>
class XMLParser {
public:
	/// <summary>
	/// Parser the XML configuration file at given path and returns the parsed tables
	/// </summary>
	/// <param name="path"></param>
	/// <param name="tables"></param>
	/// <returns>parsed vector of Table objects</returns>
	bool parse(const char * path, std::vector<Table>& tables);
};