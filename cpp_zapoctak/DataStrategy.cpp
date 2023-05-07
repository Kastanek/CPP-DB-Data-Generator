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
	if (strategy.getLowerBound().empty())
		lower = INT_MIN;
	else
		lower = stoi(strategy.getLowerBound());
	if (strategy.getUpperBound().empty())
		upper = INT_MAX;
	else
		upper = stoi(strategy.getUpperBound());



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
	if (strategy.getLowerBound().empty())
		lower = INT_MIN;
	else
		lower = stod(strategy.getLowerBound());
	if (strategy.getUpperBound().empty())
		upper = INT_MAX;
	else
		upper = stod(strategy.getUpperBound());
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
	if (strategy.isAutoIncrement())
		return to_string(strategy.getIncrement());
	long seed = calculateSeed(strategy);
	std::mt19937 rng(seed);

	if (null(strategy.getNullPercent(), rng))
		return "";

	long long lower;
	long long upper;
	if (strategy.getLowerBound().empty())
		lower = LLONG_MIN;
	else
		lower = stoll(strategy.getLowerBound());
	if (strategy.getUpperBound().empty())
		upper = LLONG_MAX;
	else
		upper = stoll(strategy.getUpperBound());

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
	if (strategy.getLowerBound().empty())
		lower = 0;
	else
		lower = stoull(strategy.getLowerBound());
	if (strategy.getUpperBound().empty())
		upper = ULLONG_MAX;
	else
		upper = stoull(strategy.getUpperBound());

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

