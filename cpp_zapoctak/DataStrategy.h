#pragma once
#include "generatingStrategy.h"
#include <string>
#include <random>
#include<iostream>
#include "seeder.h"

class DataStrategy {
public:
	virtual std::string getData(GeneratingStrategy& strategy) = 0;
};
class IntegerDataStrategy : public DataStrategy {
public:
	std::string getData(GeneratingStrategy& strategy) override {
		long seed = LONG_MIN;
		std::mt19937 rng(seed);
		std::uniform_int_distribution<int> dist(std::stoi(strategy.lowerBound), stoi(strategy.upperBound));

		// Generate and return a random number within the specified range
		return std::to_string(dist(rng));
	}
};
class DoubleDataStrategy : public DataStrategy {
	std::string getData(GeneratingStrategy& strategy) override {
		long seed = LONG_MIN;
		std::mt19937 rng(seed);
		return 0;
	}
};
class StringDataStrategy : public DataStrategy {
	std::string getData(GeneratingStrategy& strategy) override {
		long seed = seeder::getSeed();
		//std::cout << "seed: " << seed << std::endl;
		std::mt19937 rng(seed);
		const std::string charset = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";

		// Create a distribution over the character set
		std::uniform_int_distribution<int> dist(0, charset.size() - 1);

		// Generate the random string by appending random characters from the character set
		std::string result;
		result.reserve(strategy.length);
		for (int i = 0; i < strategy.length; i++) {
			result += charset[dist(rng)];
		}
		return result;
	}
};
