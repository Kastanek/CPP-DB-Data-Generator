#pragma once
#include <random>
#include <string>
/// <summary>
/// Configuration strategy parsed from XML for generating data that is passed to the DataStrategy classes to generate the data
/// </summary>
struct GeneratingStrategy {
	long increment;
	long seed;
	long sessionseed;
	bool autoincrement;
	int nullPercent;
	int unique;
	int length;
	int records;
	std::string upperBound;
	std::string lowerBound;
	GeneratingStrategy() :autoincrement(false), nullPercent(0), unique(100), length(8),increment(1) {};
	long getSeed(long unique) {
		seed++;
		return unique == 0 ? sessionseed : seed % unique + sessionseed;
	}
	void initSeed() {
		std::random_device rd;
		sessionseed = rd();
	}
};