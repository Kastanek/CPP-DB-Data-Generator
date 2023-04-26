#pragma once
#include<string>
#include<random>
struct GeneratingStrategy {
	long seed;
	long sessionseed;
	bool autoincrement;
	int nullPercent;
	int unique;
	int length;
	int records;
	std::string upperBound;
	std::string lowerBound;
	long getSeed(long unique) {
		seed++;
		return unique == 0 ? sessionseed : seed % unique + sessionseed;
	}
	void init() {
		std::random_device rd;
		sessionseed = rd();
		unique = 100;
		nullPercent = 0;
		length = 7;
	}
};