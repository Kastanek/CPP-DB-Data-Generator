# Table Generator
## Popis
Aplikace slouží pro vkládání a generování dat do databáze z předaného konfiguračního XML souboru.
Může být vhodná pro rychlé vygenerování dat různých vlastností pro testování aplikací pracujících s různorodými daty. Program umí vložit do databáze definovaná data, případně nadefinovat způsob generování dat.

Aplikace je napsána v jazyce C++ 17, používá [vcpkg](https://vcpkg.io/en/) package manager a [MSBuild](https://learn.microsoft.com/en-us/visualstudio/msbuild/msbuild?view=vs-2022) build system.

### Knihovny
Aplikace používá následující externí knihovny

- [SOCI](https://github.com/SOCI/soci) - práce s databázemi v C++, poskytuje vysokoúrovňové rozhraní nezávislé na konkrétním databázovém systému pro přístup k relačním databázím.
- [pugixml](https://github.com/zeux/pugixml) - jednoduchý a rychlý XML parser pro C++ s podporou XPath.
- [sqlite3](https://github.com/sqlite/sqlite) - relační databázový systém, který poskytuje funkcionalitu pro ukládání, organizování a správu dat v relačních tabulkách bez nutnosti připojení k databázovému serveru

## Spuštění aplikace
Aplikace přijímá povinně dva argumenty:
  1. cesta ke konfiguračnímu XML souboru (např. `./examples/allExamples.xml`)
  2. cesta k výstupnímu `.db` souboru (např. `./data/myDatabase.db`)

### Build
Pro získání dependencies k následnému buildu budete potřebovat [vcpkg package manager](https://vcpkg.io/en/)
```
//Windows

mkdir C:\src\vcpkg                                         //recommended path for vcpkg
cd C:\src\vcpkg   
git clone https://github.com/Microsoft/vcpkg.git
.\vcpkg\bootstrap-vcpkg.bat
vcpkg integrate install
```
Podrobnější informace k jeho nainstalování naleznete na [oficiálních](https://vcpkg.io/en/getting-started.html) stránkách
#### Windows (x64)
Aplikaci je třeba nejprve zkompilovat, to lze provést z rootu projektu na příkazové řádce `msbuild.exe ./generator.sln /p:Configuration=Release /p:Platform=x64`. Poté už stačí pouze spustit
např. s těmito argumenty`.\x64\Release\generator.exe ./examples/allExamples.xml ./data/myDatabase.db`. Při prvním buildu by se díky
`vcpkg.json` manifest souboru měly nainstalovat všechny potřebné dependencies.

#### Linux
Pro kompilaci na Linuxu je potřeba `mono`. Poté je již postup podobný.

#### Visual Studio
Pokud máte nainstalováno Visual Studio, dvojitým poklepáním na soubor `generator.sln` v něm aplikaci otevřete. Odtud už jej stačí pustit klávesovou zkratkou `Ctrl + F5`
## Dokumentace
Dokumentaci je možno vygenerovat pomocí [doxygenu](https://www.doxygen.nl/). V rootu projektu se nachází [Doxyfile](./Doxyfile), příkaz `doxygen Doxyfile` vytvoří adresář `docs`, v němž se nachází adresář `html` obsahující soubor `index.html`, který stačí otevřít v prohlížeči.
## XML dokument

### Šablona
Šablona konfiguračního XML souboru se nachází ve složce `template` v souboru [configuration.xml](./template/configuration.xml)

### Schema
V adresáři `schema/` se nachází validační [XML schema](./schema/schema.xsd) proti jemuž je před spuštěním aplikace vhodné konfigurační XML soubor zvalidovat.
Pro validaci je nejvhodnější schema nalinkovat na konkrétní `.xml`soubor, tak jak je tomu v [template](./template/configuration.xml). Při použití vhodného IDE s rozšířením pro XML se bude konfigurační XML file validovat v reálném čase.
Do tagu `<tables>` stačí přidat následující atributy s cestou k [XML schematu](./schema/schema.xsd) :
```xml
<tables xmlns:xsi="http://www.w3.org/2001/XMLSchema-instance"
        xsi:noNamespaceSchemaLocation="pathTo->./schema/schema.xsd">
```
Validace bohužel není součástí běhu aplikace, jelikož ji zvolená knihovna nepodporuje.
### Struktura XML dokumentu

Struktura XML dokumentu je následující:
````xml
<?xml version="1.0" encoding="utf-8" ?>
<tables>
    <table name="MyTable" records="1000" insertBy="1000">
        <columns>    
            <column name="MyColumn" autogenerate="true" type="string" nullable="false" clone="3" >
                <data>
                    <value>Hodnota</value>
                </data>
                <strategy>
                    <length></length>
                    <lowerBound></lowerBound>
                    <upperBound></upperBound>
                    <nullPercent></nullPercent>
                    <uniquePercent></uniquePercent>
                </strategy>
            </column>
        </columns>
        <sql></sql>

    </table>
    <table>
        ...
    </table>
</tables>
````

### `<tables>`
- kořenový tag dokumentu obsahující list tagů popisujících jednotlivé tabulky `<table>`

### `<table>`
- tag pro specifikaci jednotlivých tabulek
- obsahuje následující atributy
    - `name` – jméno tabulky – povinný atribut
    - `records` – počet záznamů (řádků), které má tabulka obsahovat – povinný atribut
    - `insertBy` – udává po kolika řádcích se bude do tabulky vkládat (pomocí transakce)
- obsahuje list sloupců `<columns>`

### `<columns>`
- tag obsahující list tagů popisujících jednotlivé sloupce `<column>`

### `<column>`
- tag popisující konkrétní sloupec
- obsahuje následující atributy:
    - `name`
        - jméno sloupce
        - povinný atribut
    - `type`
        - datový typ sloupce
        - podporované možnosti jsou:
            - `string`,
            - `int`,
            - `long long`,
            - `unsigned long long`
            - `double`,
            - `date`
        - pokud není atribut uveden, defaultně je zvolen typ `string`
    - `nullable`
        - boolean udávající, zda-li sloupec může obsahovat `null` hodnoty, defaultně `true`
    - `clone`
        - udává, kolikrát má být sloupec vygenerován
        - hodnota n znamená, že bude vygenerováno n sloupců, tedy n=1 je shodná s neposkytnutím atributu
        - další generované sloupce jsou pojmenovány "PuvodniJmeno`i+1`", takže například při hodnotě `clone`=2 budou vygenerovány sloupce
          `name` a `name2`
        - vhodné především pro automatické generování
    - `autogenerate`
        - boolean udávající, zda-li se mají hodnoty nedefinované v tagu data generovat
        - pokud je nastaven na `false`, nedefinované hodnoty sloupců budou `null`
        - pokud je nastaven na `true`, hodnoty se budou generovat podle způsobu popsaném v tagu `<strategy>`
        - defaultně `false`
- obsahuje výčet dat v `<data>` a strategii pro autogenerování v `<strategy>`

### `<data>`
- obsahuje výčet dat v tagu `<value>` pro vložení do tabulky

### `<value>`
- obsahuje konkrétní data pro vložení do tabulky

### `<strategy>`
- tag sloužící pro definování způsobu automatického generování dat
- obsahuje atribut `autoincrement`, kdy při nastavení na `true` se v příslušném sloupci bude provádět autoinkrementace počínaje číslem 1
- obsahuje následující elementy:
    - `<length>`
        - specifikuje délku náhodně vygenerovaného řetězce
    - `<uniquePercent>`
        - udává procentuální zastoupení odlišných (distinct) hodnot
    - `<nullPercent>`
        - udává procentuální zastoupení `null` hodnot
    - `<lowerBound>`
        - udává spodní hranici pro číselné typy a datumy
    - `<upperBound>`
        - udává horní hranici pro číselné typy a datumy


### `<sql>`
- obsahuje SQL query, která se má vykonat po vygenerování tabulky

## Zobrazení vygenerovaných dat
Pro zobrazení dat je nejjednodušší použít některý z webových SQLite viewers. Například [tady](https://sqliteviewer.app/) nebo [tady](https://inloop.github.io/sqlite-viewer/).
## Rozšiřitelnost pro jiné DB systémy
Protože pro vytváření tabulek aplikace používá portable DDL queries, tak pro použití jiného databázového systému stačí změnit `backend_factory` nastavenou v [DatabaseService.cpp](./generator/DatabaseService.cpp), přidat potřebné dependencies do [vcpkg.json](./vcpkg.json) a aplikace bude fungovat.
## Příklady
V adresáři `./examples` je připraveno několik příkladů použití. Doporučuji spuštění příkladu [allExamples.xml](./examples/allExamples.xml), kde jsou všechny tabulky vygenerovány najednou a je možné porovnat s konfiguračními XML soubory.

## Generování náhodných dat
Pro zajištění unikátnosti se používá vhodně zvolený předpočítaný seed, který pro velké intervaly možných hodnot téměř jistě zaručuje přesný počet distinct hodnot zadaných v konfiguračním souboru. Pokud budeme generovat např. 100 čísel v intervalu 0-100, se 100% unikátností, je možné, že počet distinct hodnot bude lehce nižší.
Pro vyplnění null hodnot se používá vygenerování náhodného čísla v intervalu 0-100. Pokud je vygenerované číslo menší než hodnota `nullPercent`, do přislušné buňky se vloží hodnota `null`. Pro tabulky s méně záznamy tedy počet `null hodnot nemusí přesně odpovídat požadované hodnotě.

## Architektura
### [XmlElements.h](generator/Xmlelements.h)
- třídy reprezentující mapování z XML souboru do C++ tříd, tedy `Table`, `Column`, `GeneratingStrategy`
### [XmlParser](generator/Xmlparser.h)
- parser pro XML soubor, zodpovědný za namapování z XML tagů do C++ tříd `Table`, `Column`, `GeneratingStrategy`
### [DatabaseService](generator/DatabaseService.h)
- zodpovědná za vytvoření tabulek naparsovaných  [XmlParsererem](generator/Xmlparser.h)
- pro určení hodnoty na konkrétní řádek a sloupec tabulky využívá [TableDataService](generator/TableDataService.h)
### [TableDataService](generator/TableDataService.h)
- zodpovědná za určení hodnoty pro konkrétní řádek a sloupec tabulky
- využívá [StrategyContext](generator/StrategyContext.h) pro výběr konkrétní strategie určené pro vygenerování hodnoty pro konkrétní datový typ, řádek a sloupec tabulky
### [StrategyContext](generator/StrategyContext.h)
- spravuje všechny konkrétní strategie odděděné od abstraktní třídy [DataStrategy](generator/DataStrategy.h)
### [DataStrategy](generator/DataStrategy.h)
- base třída pro všechny generující strategie pro různé typy dat, využívá Strategy Design Pattern
## Diagram
- níže je jednoduchý diagram popisující hlavní vztahy mezi třídami a jejich nejdůležitější metody
![diagram](uml/diagram.svg)
## Možná rozšíření
- podpora více datových typů sloupců
- podpora více generujících strategií, případně více parametrů těch stávajících
- parametrické nastavení Databázového systému
