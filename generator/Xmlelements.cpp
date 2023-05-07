#include "Xmlelements.h"
#include <string>
#include<sstream>
#include <vector>

using namespace std;

////////////////////////////////////////////////////////////////////////////
//GeneratingStrategy stuff
////////////////////////////////////////////////////////////////////////////

GeneratingStrategy::GeneratingStrategy() :upperBound(""), lowerBound(""), length(8), uniquePercent(100), nullPercent(0), autoincrement(false), increment(0), records(0) {}

GeneratingStrategy::GeneratingStrategy(bool autoincrement, int nullPercent, int uniquePercent, int length, int records, std::string upperBound, std::string lowerBound) :
	autoincrement(autoincrement), nullPercent(nullPercent), uniquePercent(uniquePercent), length(length), records(records), upperBound(upperBound), lowerBound(lowerBound), increment(0)
{}

long GeneratingStrategy::getSeed(long unique)
{
	seed++;
	return unique == 0 ? sessionseed : seed % unique + sessionseed;
}


long GeneratingStrategy::getIncrement()
{
	return increment++;
}

bool GeneratingStrategy::isAutoIncrement() const
{
	return autoincrement;
}

int GeneratingStrategy::getNullPercent() const
{
	return nullPercent;
}

int GeneratingStrategy::getUniquePercent() const
{
	return uniquePercent;
}

int GeneratingStrategy::getLength() const {
	return length;
}

int GeneratingStrategy::getRecords() const {
	return records;
}

const std::string& GeneratingStrategy::getUpperBound() const {
	return upperBound;
}

const std::string& GeneratingStrategy::getLowerBound() const {
	return lowerBound;
}
/////////////////////////////////////////////////////////////////
//Table stuff
/////////////////////////////////////////////////////////////////

Table::Table(string name, int records, int insertBy, string postSql) :name(name), records(records), insertBy(insertBy), postSql(postSql)
{}
string Table::getName() const
{
	return name;
}
string Table::getInsertQuery() const {
	ostringstream oss;
	oss << "INSERT INTO " << name << "(";

	// Append column names to the query string
	string sep = "";
	for (const auto& column : columns) {
		oss << sep << column.getName();
		sep = ", ";
	}

	// Append parameter placeholders to the query string
	oss << ") VALUES(";
	sep = "";
	for (const auto& column : columns) {
		oss << sep << ":" << column.getName();
		sep = ", ";
	}

	oss << ")";
	return oss.str();
}


int Table::getRecords() const
{
	return records;
}

int Table::getInsertBy() const
{
	return insertBy;
}

const std::string& Table::getPostSql() const
{
	return postSql;
}

void Table::addColumn(Column&& column)
{
	columns.push_back(std::move(column));
}

void Table::setColumns(std::vector<Column>&& columns)
{
	this->columns = std::move(columns);
}

std::size_t Table::size() const
{
	return columns.size();
}

std::vector<Column>::const_iterator Table::begin() const
{
	return columns.cbegin();
}

std::vector<Column>::const_iterator Table::end() const
{
	return columns.cend();

}

Column& Table::operator[](std::size_t idx)
{
	return columns[idx];
}
////////////////////////////////////////////////
//Column staff
////////////////////////////////////////////////

Column::Column(const Column& other) :name(other.name), dataType(other.dataType), nullable(other.nullable), autogenerate(other.autogenerate), clone(other.clone), data(other.data), strategy(other.strategy)
{}

Column::Column(std::string name, std::string dataType, bool nullable, bool autogenerate, int clone) :
	name(name), dataType(dataType), nullable(nullable), autogenerate(autogenerate), clone(clone) {}
GeneratingStrategy& Column::getStrategy()
{
	return strategy;
}

const string& Column::getName() const
{
	return name;
}

void Column::setCloneName(int clone)
{
	this->name = name + to_string(clone);
}

bool Column::getNullable() const
{
	return nullable;
}

bool Column::getAutogenerate() const
{
	return autogenerate;
}

int Column::getClone() const
{
	return clone;
}

const std::string& Column::getDataType() const
{
	return dataType;
}

void Column::addData(string&& d)
{
	data.push_back(move(d));
}

void GeneratingStrategy::initSeed()
{
	std::random_device rd;
	sessionseed = rd();
}
void Column::initStrategySeed()
{
	strategy.initSeed();
}

std::size_t Column::size() const
{
	return data.size();
}

void Column::setStrategy(GeneratingStrategy&& strategy)
{
	this->strategy = std::move(strategy);
}

std::vector<std::string>::const_iterator Column::begin() const
{
	return data.cbegin();
}

std::vector<std::string>::const_iterator Column::end() const
{
	return data.cend();
}

const std::string& Column::operator[](std::size_t idx) const
{
	return data[idx];
}
