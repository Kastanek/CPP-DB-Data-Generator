#include "DataStrategy.h"
#include <random>
#include <sstream>
#include <iomanip>
#include <limits.h>

using namespace std;

string IntegerDataStrategy::getData(GeneratingStrategy& strategy) {
	if (strategy.autoincrement)
		return to_string(strategy.increment++);
	long seed = calculateSeed(strategy);
	std::mt19937 rng(seed);
	int lower;
	int upper;
	if (strategy.lowerBound.empty())
		lower = INT_MIN;
	if (strategy.upperBound.empty())
		upper = INT_MAX;


	lower = stoi(strategy.lowerBound);
	upper = stoi(strategy.upperBound);

	std::uniform_int_distribution<int> dist(std::stoi(strategy.lowerBound), stoi(strategy.upperBound));
	return std::to_string(dist(rng));
}

string DoubleDataStrategy::getData(GeneratingStrategy& strategy) {
	long seed = calculateSeed(strategy);
	std::mt19937 rng(seed);

	double lower;
	double upper;
	if (strategy.lowerBound.empty())
		lower= INT_MIN;
	if (strategy.upperBound.empty())
		upper = INT_MAX;
	std::uniform_real_distribution<double> dist(std::stod(strategy.lowerBound), std::stod(strategy.upperBound));
	return std::to_string(dist(rng));
}

string StringDataStrategy::getData(GeneratingStrategy& strategy) {
	long seed = calculateSeed(strategy);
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

string BooleanDataStrategy::getData(GeneratingStrategy& strategy) {
	long seed = calculateSeed(strategy);
	std::mt19937 rng(seed);
	std::uniform_int_distribution<int> dist(0, 1);
	bool value = dist(rng);
	return value ? "true" : "false";
}

string DateDataStrategy::getData(GeneratingStrategy& strategy) {
	long seed = calculateSeed(strategy);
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
	s << std::put_time(&result, "%Y-%m-%d");
	//std::cout << s.str();
	return s.str();

}

std::tm DateDataStrategy::parseDate(const std::string& dateStr) {
	std::tm date = { 0 };
	std::istringstream ss(dateStr);
	std::string token;
	std::getline(ss, token, '-');
	date.tm_year = std::stoi(token) - 1900;
	std::getline(ss, token, '-');
	date.tm_mon = std::stoi(token);
	std::getline(ss, token, '-');
	date.tm_mday = std::stoi(token);
	return date;
}

std::string LongLongDataStrategy::getData(GeneratingStrategy& strategy)
{
	if (strategy.autoincrement)
		return to_string(strategy.increment++);
	long seed = calculateSeed(strategy);
	std::mt19937 rng(seed);

	long long lower;
	long long upper;
	if (strategy.lowerBound.empty())
		lower = LLONG_MIN;
	if (strategy.upperBound.empty())
		upper = LLONG_MAX;
	std::uniform_int_distribution<long long> dist(std::stoll(strategy.lowerBound), stoll(strategy.upperBound));
	return std::to_string(dist(rng));
}

std::string UnsignedLongLongDataStrategy::getData(GeneratingStrategy& strategy)
{
	if (strategy.autoincrement)
		return to_string(strategy.increment++);
	long seed = calculateSeed(strategy);
	std::mt19937 rng(seed);

	unsigned long long lower;
	unsigned long long upper;
	if (strategy.lowerBound.empty())
		lower = 0;
	if (strategy.upperBound.empty())
		upper = ULLONG_MAX;
	std::uniform_int_distribution<unsigned long long> dist(std::stoull(strategy.lowerBound), stoull(strategy.upperBound));
	return std::to_string(dist(rng));
}
long DataStrategy::calculateSeed(GeneratingStrategy& strategy)
{
	long unique = (strategy.unique / 100.0) * strategy.records;
	return strategy.getSeed(unique);
}

