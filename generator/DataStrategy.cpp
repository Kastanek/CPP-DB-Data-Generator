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
	mt19937 rng(seed);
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
	catch (exception) {
		throw invalid_argument("Invalid lower or upper bound for integer data type");
	}



	uniform_int_distribution<int> dist(lower, upper);
	return to_string(dist(rng));
}

string DoubleDataStrategy::getData(GeneratingStrategy& strategy) {
	long seed = calculateSeed(strategy);
	mt19937 rng(seed);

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
	uniform_real_distribution<double> dist(lower, upper);
	return to_string(dist(rng));
}

string StringDataStrategy::getData(GeneratingStrategy& strategy) {
	long seed = calculateSeed(strategy);
	mt19937 rng(seed);

	if (null(strategy.getNullPercent(), rng))
		return "";

	const string charset = "abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789";
	uniform_int_distribution<int> dist(0, charset.size() - 1);
	// Generate the random string by appending random characters from the character set
	string result;
	result.reserve(strategy.getLength());
	for (int i = 0; i < strategy.getLength(); i++) {
		result += charset[dist(rng)];
	}
	return result;
}
string DateDataStrategy::getData(GeneratingStrategy& strategy) {
	long seed = calculateSeed(strategy);
	mt19937 rng(seed);

	if (null(strategy.getNullPercent(), rng))
		return "";

	// Extract lower and upper bounds as strings
	string lowerBound = strategy.getLowerBound();
	string upperBound = strategy.getUpperBound();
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
		throw invalid_argument("Invalid lower or upper bound for date data type");
	}
	// Convert lower and upper bounds to time_t values
	time_t lowerTime = mktime(&lowerDate);
	time_t upperTime = mktime(&upperDate);
	uniform_int_distribution<time_t> dist(lowerTime, upperTime);
	time_t randomTime = dist(rng);
	tm result = {};
	localtime_s(&result, &randomTime);
	ostringstream s;
	s << put_time(&result, "%Y-%m-%d");
	return s.str();

}

tm DateDataStrategy::parseDate(const string& dateStr) {
	try {
		tm date = { 0 };
		istringstream ss(dateStr);
		string token;
		getline(ss, token, '-');
		date.tm_year = stoi(token) - 1900;
		getline(ss, token, '-');
		date.tm_mon = stoi(token);
		getline(ss, token, '-');
		date.tm_mday = stoi(token);
		return date;
	}
	catch (exception) {
		throw invalid_argument("Invalid date format: " + dateStr);
	}
}

string LongLongDataStrategy::getData(GeneratingStrategy& strategy)
{
	if (strategy.isAutoIncrement())
		return to_string(strategy.getIncrement());
	long seed = calculateSeed(strategy);
	mt19937 rng(seed);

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
		throw invalid_argument("Invalid lower or upper bound for long long data type");
	}
	uniform_int_distribution<long long> dist(lower, upper);
	return to_string(dist(rng));
}

string UnsignedLongLongDataStrategy::getData(GeneratingStrategy& strategy)
{
	if (strategy.isAutoIncrement())
		return to_string(strategy.getIncrement());
	long seed = calculateSeed(strategy);
	mt19937 rng(seed);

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
		throw invalid_argument("Invalid lower or upper bound for unsigned long long data type");
	}
	uniform_int_distribution<unsigned long long> dist(lower, upper);
	return to_string(dist(rng));
}
long DataStrategy::calculateSeed(GeneratingStrategy& strategy)
{
	long unique = (strategy.getUniquePercent() / 100.0) * strategy.getRecords();
	return strategy.getSeed(unique);
}

bool DataStrategy::null(int nullPercent, mt19937& rng)
{
	uniform_int_distribution<int> dist(0, 100);
	return dist(rng) < nullPercent;
}

