#pragma once
#include "generatingStrategy.h"
#include <string>
#include <random>
#include<iostream>
#include <iomanip>
#include <sstream>
#include<time.h>
#include<ctime>


class DataStrategy {
public:
	virtual std::string getData(GeneratingStrategy& strategy) = 0;
};
class IntegerDataStrategy : public DataStrategy {
public:
	std::string getData(GeneratingStrategy& strategy) override {
		long unique = (strategy.unique / 100.0) * strategy.records;
		long seed = strategy.getSeed(unique);
		std::mt19937 rng(seed);
		std::uniform_int_distribution<int> dist(std::stoi(strategy.lowerBound), stoi(strategy.upperBound));
		return std::to_string(dist(rng));
	}
};
class DoubleDataStrategy : public DataStrategy {
	std::string getData(GeneratingStrategy& strategy) override {
		long unique = (strategy.unique / 100.0) * strategy.records;
		long seed = strategy.getSeed(unique);
		//std::cout << "unique: " << strategy.unique << std::endl;
		std::mt19937 rng(seed);
		std::uniform_real_distribution<double> dist(std::stod(strategy.lowerBound), std::stod(strategy.upperBound));
		return std::to_string(dist(rng));
	}
};
class StringDataStrategy : public DataStrategy {
	std::string getData(GeneratingStrategy& strategy) override {
		long unique= (strategy.unique/100.0)*strategy.records;
		long seed = strategy.getSeed(unique);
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
class BooleanDataStrategy : public DataStrategy {
public:
	std::string getData(GeneratingStrategy& strategy) override {
		long unique = (strategy.unique / 100.0) * strategy.records;
		long seed = strategy.getSeed(unique);
		std::mt19937 rng(seed);
		std::uniform_int_distribution<int> dist(0, 1);
		bool value = dist(rng);
		return value ? "true" : "false";
	}
};
class DateDataStrategy : public DataStrategy {
public:
	std::string getData(GeneratingStrategy& strategy) override {
		long unique = (strategy.unique / 100.0) * strategy.records;
		long seed = strategy.getSeed(unique);
		std::mt19937 rng(seed);

		// Extract lower and upper bounds as strings
		std::string lowerBound = strategy.lowerBound;
		std::string upperBound = strategy.upperBound;

		// Parse lower and upper bounds as dates
		std::tm lowerDate = parseDate(lowerBound);
		std::tm upperDate = parseDate(upperBound);

		// Convert lower and upper bounds to time_t values
		std::time_t lowerTime = std::mktime(&lowerDate);
		std::time_t upperTime = std::mktime(&upperDate);

		// Define a uniform distribution over the range of time_t values
		std::uniform_int_distribution<std::time_t> dist(lowerTime, upperTime);

		// Generate a random time_t value
		std::time_t randomTime = dist(rng);
		//std::cout << randomTime<<std::endl;
		std::tm result = {};
		localtime_s(&result, &randomTime);
		std::ostringstream s;
		s<<std::put_time(&result, "%Y-%m-%d");
		//std::cout << s.str();
		return s.str();
	}

private:
	// Helper function to parse a date string in the format DD-MM-YYYY
	std::tm parseDate(const std::string& dateStr) {
		std::tm date = {0};
		std::istringstream ss(dateStr);
		std::string token;
		std::getline(ss, token, '-');
		date.tm_year = std::stoi(token)-1900;
		std::getline(ss, token, '-');
		date.tm_mon = std::stoi(token);
		std::getline(ss, token, '-');
		date.tm_mday = std::stoi(token);
		return date;
	}
};

