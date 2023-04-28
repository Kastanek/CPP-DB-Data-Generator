# Table Generator
## Popis
Aplikace slouží pro vkládání a generování dat do databáze z předaného konfiguračního XML souboru.
Může být vhodná pro rychlé vygenerování dat různých vlastností pro testování aplikací pracujících s různorodými daty. Program umí vložit do databáze definovaná data, případně nadefinovat způsob generování dat.

Aplikace je napsána v jazyce C++ a používá [vcpkg](https://vcpkg.io/en/) package manager

### Knihovny
Aplikace používá následující externí knihovny

- [SOCI](https://github.com/SOCI/soci) - práce s databázemi v C++, poskytuje vysokoúrovňové rozhraní nezávislé na konkrétním databázovém systému pro přístup k relačním databázím.
- [pugixml](https://github.com/zeux/pugixml) - jednoduchý a rychlý XML parser pro C++ s podporou XPath.
- [sqlite3](https://github.com/sqlite/sqlite) - relační databázový systém, který poskytuje funkcionalitu pro ukládání, organizování a správu dat v relačních tabulkách bez nutnosti připojení k databázovému serveru

## Spuštění aplikace

## Dokumentace
Dokumentaci je možno vygenerovat pomocí [doxygenu](https://www.doxygen.nl/). V rootu projektu se nachází [Doxyfile](./Doxyfile), příkaz `doxygen Doxyfile` vytvoří adresář `docs`, v němž se nachází adresář `html` obsahující soubor `index.html`, který stačí otevřít v prohlížeči.
## XML dokument

### Šablona
Šablona konfiguračního xml souboru se nachází ve složce `template` v souboru `template.xml`.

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
                    <faker locale="en">
                        <description></description>
                    </faker>
                    <length></length>
                    <lowerBound></lowerBound>
                    <upperBound></upperBound>
                    <nullPercent></nullPercent>
                    <uniquePercent></uniquePercent>
                </strategy>
            </column>

        </columns>
        <sqlpostprocessing></sqlpostprocessing>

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
    - `name` – jméno tabulky – pokud není atribut uveden, zvolí se defaultně jméno "Table`i`", kde `i` je pořadové číslo tabulky v XML dokumentu
    - `records` – počet záznamů (řádků), které má tabulka obsahovat – povinný atribut
    - `insertBy` – udává po kolika řádcích se bude do tabulky vkládat (pomocí jednoho INSERT příkazu)
- obsahuje list sloupců `<columns>`

### `<columns>`
- tag obsahující list tagů popisujících jednotlivé sloupce `<column>`

### `<column>`
- tag popisující konkrétní sloupec
- obsahuje následující atributy:
    - `name`
        - jméno sloupce
        - pokud není uvedeno, zvolí se automaticky "Column`i`", kdy i je pořadové číslo sloupce v tabulce"
    - `type`
        - datový typ sloupce
        - podporované možnosti jsou:
            - `string`,
            - `int`,
            - `long`,
            - `bool`,
            - `double`,
            - `date`
        - pokud není atribut uveden, defaultně je zvolen typ `string`
    - `nullable`
        - boolean udávající, zda-li sloupec může obsahovat `null` hodnoty, defaultně `true`
    - `clone`
        - udává, kolikrát má být sloupec vygenerován
        - hodnota n znamená, že bude vygenerováno n sloupců, tedy n=1 je shodná s neposkytnutím atributu
        - další generované sloupce jsou pojmenovány "Column`i`", takže například při hodnotě `clone`=2 budou vygenerovány sloupce
          `name` a `Column2`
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


### `<sqlpostprocessing>`
- obsahuje SQL query, která se má vykonat po vygenerování tabulky

## Zobrazení vygenerovaných dat

Pro zobrazení dat je nejjednodušší použít některý z webových SQLite viewers. Například [tady](https://sqliteviewer.app/) nebo [tady](https://inloop.github.io/sqlite-viewer/).
## Rozšiřitelnost

## Příklady
V adresáři `./src/main/examples` je připraveno několik příkladů použití. Doporučuji spuštění příkladu `allExamples.xml`, kde jsou všechny tabulky vygenerovány najednou a je možné porovnat s konfiguračními XML soubory.

## Princip ukládání dat

## Generování náhodných dat


## Možná rozšíření
- podpora více datových typů sloupců
- podpora více generujících strategií, případně více parametrů těch stávajících
- parametrické nastavení DataSource