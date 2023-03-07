#include <iostream>
#include<string>
#include <vector>
#include "xmlParser.h"
#include "pugixml.hpp"
using namespace std;
using namespace pugi;

bool XMLParser::parse() {
	try {

	}
	catch(const exception & e) {
		std::cerr << "Error: " << e.what() << std::endl;
		return 1;
	}
}


