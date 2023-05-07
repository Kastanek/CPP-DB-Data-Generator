#include <iomanip>
#include <limits.h>
#include <random>
#include <sstream>
#include "DataStrategy.h"
#include "Xmlelements.h"

using namespace std;

string IntegerDataStrategy::getData(GeneratingStrategy& strategy) {
	if (strategy.isAutoIncrement())
		return to_string(strategy.getLength());
	long seed = calculateSeed(strategy);
	std::mt19937 rng(seed);
	if (null(strategy.getNullPercent(), rng))
		return "";
	int lower;
	int upper;
	try {
		if (strategy.getLowerBound().empty())
			lower = INT_MIN;
		else
			lower = stoi(strategy.getLowerBound());
		if (strategy.getUpperBound().empty())
			upper = INT_MAX;
		else
			upper = stoi(strategy.getUpperBound());
	}
	catch (std::exception) {
		throw std::invalid_argument("Invalid lower or upper bound for integer data type");
	}



	std::uniform_int_distribution<int> dist(lower, upper);
	return std::to_string(dist(rng));
}

string DoubleDataStrategy::getData(GeneratingStrategy& strategy) {
	long seed = calculateSeed(strategy);
	std::mt19937 rng(seed);

	if (null(strategy.getNullPercent(), rng))
		return "";

	double lower;
	double upper;
	try {
		if (strategy.getLowerBound().empty())
			lower = INT_MIN;
		else
			lower = stod(strategy.getLowerBound());
		if (strategy.getUpperBound().empty())
			upper = INT_MAX;
		else
			upper = stod(strategy.getUpperBound());
	}
	catch (exception) {
		throw invalid_argument("Invalid lower or upper bound for double data type");
	}
	std::uniform_real_distribution<double> dist(lower, upper);
	return std::to_string(dist(rng));
}

string StringDataStrategy::getData(GeneratingStrategy& strategy) {
	long seed = calculateSeed(strategy);
	std::mt19937 rng(seed);

	if (null(strategy.getNullPercent(), rng))
		return "";

	const std::string charset = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
	// Create a distribution over the character set
	std::uniform_int_distribution<int> dist(0, charset.size() - 1);
	// Generate the random string by appending random characters from the character set
	std::string result;
	result.reserve(strategy.getLength());
	for (int i = 0; i < strategy.getLength(); i++) {
		result += charset[dist(rng)];
	}
	return result;
}
string DateDataStrategy::getData(GeneratingStrategy& strategy) {
	long seed = calculateSeed(strategy);
	std::mt19937 rng(seed);

	if (null(strategy.getNullPercent(), rng))
		return "";

	// Extract lower and upper bounds as strings
	std::string lowerBound = strategy.getLowerBound();
	std::string upperBound = strategy.getUpperBound();
	// Parse lower and upper bounds as dates
	if (lowerBound.empty())
		lowerBound = "1900-01-01";
	if (upperBound.empty())
		upperBound = "2100-01-01";
	tm lowerDate{ 0 };
	tm upperDate{ 0 };
	try {
		lowerDate = parseDate(lowerBound);
		upperDate = parseDate(upperBound);
	}
	catch (exception)
	{
		throw std::invalid_argument("Invalid lower or upper bound for date data type");
	}
	// Convert lower and upper bounds to time_t values
	std::time_t lowerTime = std::mktime(&lowerDate);
	std::time_t upperTime = std::mktime(&upperDate);
	// Define a uniform distribution over the range of time_t values
	std::uniform_int_distribution<std::time_t> dist(lowerTime, upperTime);

	// Generate a random time_t value
	std::time_t randomTime = dist(rng);
	std::tm result = {};
	localtime_s(&result, &randomTime);
	std::ostringstream s;
	s << std::put_time(&result, "%Y-%m-%d");
	return s.str();

}

std::tm DateDataStrategy::parseDate(const std::string& dateStr) {
	try {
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
	catch (exception) {
		throw invalid_argument("Invalid date format: " + dateStr);
	}
}

std::string LongLongDataStrategy::getData(GeneratingStrategy& strategy)
{
	if (strategy.isAutoIncrement())
		return to_string(strategy.getIncrement());
	long seed = calculateSeed(strategy);
	std::mt19937 rng(seed);

	if (null(strategy.getNullPercent(), rng))
		return "";

	long long lower;
	long long upper;
	try {
		if (strategy.getLowerBound().empty())
			lower = LLONG_MIN;
		else
			lower = stoll(strategy.getLowerBound());
		if (strategy.getUpperBound().empty())
			upper = LLONG_MAX;
		else
			upper = stoll(strategy.getUpperBound());
	}
	catch (exception) {
		throw std::invalid_argument("Invalid lower or upper bound for long long data type");
	}
	std::uniform_int_distribution<long long> dist(lower, upper);
	return std::to_string(dist(rng));
}

std::string UnsignedLongLongDataStrategy::getData(GeneratingStrategy& strategy)
{
	if (strategy.isAutoIncrement())
		return to_string(strategy.getIncrement());
	long seed = calculateSeed(strategy);
	std::mt19937 rng(seed);

	if (null(strategy.getNullPercent(), rng))
		return "";

	unsigned long long lower;
	unsigned long long upper;
	try {
		if (strategy.getLowerBound().empty())
			lower = 0;
		else
			lower = stoull(strategy.getLowerBound());
		if (strategy.getUpperBound().empty())
			upper = ULLONG_MAX;
		else
			upper = stoull(strategy.getUpperBound());
	}
	catch (exception) {
		throw std::invalid_argument("Invalid lower or upper bound for unsigned long long data type");
	}
	std::uniform_int_distribution<unsigned long long> dist(lower, upper);
	return std::to_string(dist(rng));
}
long DataStrategy::calculateSeed(GeneratingStrategy& strategy)
{
	long unique = (strategy.getUniquePercent() / 100.0) * strategy.getRecords();
	return strategy.getSeed(unique);
}

bool DataStrategy::null(int nullPercent, std::mt19937& rng)
{
	std::uniform_int_distribution<int> dist(0, 100);
	return dist(rng) < nullPercent;
}

