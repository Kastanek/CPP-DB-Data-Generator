#pragma once
#include<string>
#include<random>
struct GeneratingStrategy {
	GeneratingStrategy() :autoincrement(false), nullPercent(0), unique(100), length(1) {
	}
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
	}
};