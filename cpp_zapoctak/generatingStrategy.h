#pragma once
#include<string>
struct GeneratingStrategy {
    GeneratingStrategy():autoincrement(false),nullPercent(0),unique(100),length(1) {}
    bool autoincrement;
    int nullPercent;
    int unique;
    int length = 8;
    std::string upperBound;
    std::string lowerBound;
};  