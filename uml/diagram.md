```plantUML
@startuml
package app{
class XmlParser{
+ parse(vector<Table> tables): bool
}
package XMLelements{
class Table{
}
class Column{
}
class GeneratingStrategy{
}
}
class DatabaseService{
+ createTables(vector<Table> tables)
- createTable(Table table)
- insertData(Table table)
- postProcessing(Table table)
}
class TableDataService{
+ getData(int rowIx, int columnIx): string
}
abstract class DataStrategy{
+ getData(): string
}
class StrategyContext{
+ getStrategy(string dataType): DataStrategy
}
class ConcreteStrategy_N extends DataStrategy{
getData(): string
}
class ConcreteStrategy_1 extends DataStrategy{
getData(): string
}
Table<--Column :contains
Column<--GeneratingStrategy :contains
DatabaseService --> TableDataService: uses
XmlParser --> Table : parses
DatabaseService --> Table :uses
TableDataService --> StrategyContext :uses
StrategyContext -left-> DataStrategy :manages
}
@enduml
```