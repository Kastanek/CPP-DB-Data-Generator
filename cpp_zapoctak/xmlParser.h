#pragma once

#include <string>
#include <vector>
#include "xmlelements.h"
class XMLParser {
private:


public:
	bool parse(const char * path, std::vector<Table>& tabless);
};