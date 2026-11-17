# Zadanie od učiteľa (e-learning)

> Prepis originálneho zadania v češtine, bez úprav obsahu. Má prednosť pred `docs/prompt-claude-code.md`.

## Název projektu

Záchranná výprava po katastrofě

## Scénář

Představte si, že jste členy týmu, který byl vyslán do oblasti postižené rozsáhlou přírodní katastrofou. V důsledku silného zemětřesení došlo k poškození cest, sesuvům půdy, výpadkům komunikace a několika požárům. V některých částech oblasti zůstali lidé, kteří potřebují pomoc. Tým má k dispozici terénní vozidlo, omezené množství paliva, vody, potravin, zdravotnického materiálu a několik základních nástrojů. Úkolem týmu je postupně procházet postiženou oblast, hledat přeživší, pomáhat jim a nakonec se bezpečně vrátit na základnu. Situace se během výpravy neustále mění. Některé cesty mohou být neprůjezdné, může přijít další otřes, zhoršit se počasí nebo dojít k poruše vozidla.

Tým proto musí podle aktuální situace rozhodovat, kam se vydá dál a jaké vybavení použije. Výprava probíhá na mapě rozdělené na jednotlivá místa. Každé místo může být bezpečné, poškozené nebo nebezpečné. Na některých místech mohou být nalezeni lidé, kteří potřebují různé druhy pomoci. Cílem není pouze zachránit co nejvíce lidí. Tým musí zároveň hospodařit se svými vlastními silami a prostředky. Pokud například spotřebuje příliš mnoho paliva nebo zdravotnického materiálu, nemusí být schopen pokračovat v záchranné akci.

Program má vytvořit jednoduchou textovou simulaci celé výpravy, ve které hráč rozhoduje o dalších krocích týmu. Není vytvořit grafickou hru, ale funkční textovou simulaci, ve které se stav světa mění podle rozhodnutí hráče a náhodných událostí.

## Účastníci a prvky scénáře

V příběhu vystupují:

- záchranný tým – rozhoduje o dalším postupu,
- postižená oblast – skládá se z jednotlivých míst,
- přeživší – mohou být nalezeni na různých místech,
- vozidlo – umožňuje pohyb mezi místy,
- přírodní podmínky – například déšť, mlha, sesuv půdy nebo další otřesy,
- náhodné události – během výpravy mohou nastat neočekávané situace.

Hráč by měl mít pocit, že skutečně řídí záchrannou výpravu a musí reagovat na měnící se situaci.

## Možné scénáře použití

**Zahájení výpravy** - na začátku program vytvoří oblast a umístí do ní několik míst, přeživších a nebezpečných situací.

Tým dostane například:

- 100 jednotek paliva,
- 20 jednotek vody,
- 15 jednotek zdravotnického materiálu,
- 10 jednotek potravin,
- vozidlo v dobrém technickém stavu.

Program následně zobrazí základní informace o situaci.

**Pohyb po oblasti** - hráč si vybere, kam se tým vydá. Obrazovka může vypadat následovně:

```
Nacházíte se na základně. Dostupné směry: sever, východ.

Kam pojedete?
```

Po přesunu se spotřebuje část paliva a může se změnit stav vozidla.

**Nalezení přeživších** - Tým dorazí na místo, kde se nacházejí tři lidé. Program oznámí:

```
Našli jste skupinu přeživších.
Jeden člověk je zraněný a potřebuje lékařskou pomoc.
Co uděláte?

    poskytnout pomoc
    pokračovat dál
```

Pokud tým poskytne pomoc, spotřebuje část zdravotnického materiálu.

**Poškozená cesta** - během cesty může tým narazit na sesuv půdy.

```
Cesta před vámi je zablokovaná.
Co uděláte?

    pokusit se překážku objet
    pokusit se ji odstranit
    vrátit se zpět
```

Každá možnost může mít jiné následky.

**Další zemětřesení** - Během výpravy může nastat další otřes. Například:

```
Země se začíná znovu třást!
Vozidlo bylo poškozeno a cesta na jih je nyní neprůjezdná.
```

Program musí změnit stav prostředí a případně poškodit vozidlo.

**Nedostatek zásob** - Pokud týmu dochází voda nebo zdravotnický materiál, situace se začne komplikovat. Například:

```
Zásoby vody jsou téměř vyčerpány.
Pokud nenajdete další zdroj, tým nebude moci pokračovat.
```

**Nouzová situace** - Vozidlo se může porouchat.

```
Motor přestal fungovat.
Máte k dispozici opravárenské vybavení.
Co uděláte?

    pokusit se vozidlo opravit
    pokračovat pěšky
    přerušit výpravu
```

**Úspěšný návrat** - Pokud tým zachrání alespoň část lidí a vrátí se na základnu, výprava končí. Program zobrazí například:

```
Výprava dokončena.
Zachráněno: 14 osob
Spotřebované palivo: 73 jednotek
Spotřebovaný zdravotnický materiál: 9 jednotek
Stav vozidla: 62 %
Záchranná operace skončila....
```

## Rizika

Při návrhu programu je potřeba počítat s těmito problémy:

- hráč se může pokusit zadat neplatný příkaz,
- mapa může být příliš malá nebo příliš jednoduchá,
- náhodné události mohou způsobit neřešitelnou situaci,
- tým může příliš rychle spotřebovat všechny zásoby,
- výprava může trvat příliš dlouho,
- může vzniknout situace, kdy už není možné pokračovat, ale program to nerozpozná,
- některé náhodné události mohou být příliš časté,
- hráč může mít příliš málo možností rozhodování,
- při špatném návrhu může být výsledek téměř úplně závislý na náhodě,
- program může špatně pracovat s hranicemi mapy,
- může dojít k nekonečné smyčce při pohybu nebo vyhodnocování událostí.

## Povinné funkce

Program musí obsahovat minimálně tyto části:

1. **Vytvoření oblasti** - oblast musí obsahovat více míst a jednotlivá místa musí být mezi sebou nějak propojena.
2. **Pohyb týmu** - hráč může přecházet mezi dostupnými místy přičemž pohyb spotřebovává palivo nebo jiný zdroj.
3. **Stav záchranného týmu** je určen zásobou vody, množstvím potravin, zdravotnickým materiálem a případně stavem fyzických sil týmu.
4. **Stav vozidla** - vozidlo má určitý technický stav a při cestování nebo událostech se může poškodit.
5. **Přeživší** - na některých místech se nacházejí lidé, některé osoby mohou být zraněné a záchrana spotřebovává určité zdroje.
6. **Nebezpečná místa** - například požár, sesuv půdy nebo poškozená cesta.
7. **Náhodné události** - program musí obsahovat náhodně generované události, události musí mít vliv na další průběh hry.
8. **Rozhodování hráče** - hráč musí mít v různých situacích alespoň dvě možnosti, jednotlivé volby musí mít odlišné následky.
9. **Spotřeba zdrojů** - zdroje nesmí klesnout pod povolené minimum, vyčerpání důležitého zdroje musí mít důsledek.
10. **Podmínky ukončení** - úspěšný návrat na základnu, přerušení výpravy, případně stav, kdy tým není schopen pokračovat.
11. **Výsledné hodnocení záchranné mise** - počet zachráněných osob, spotřebované zdroje, stav vozidla, délka výpravy, případně počet zvládnutých krizových situací.
12. **Práce s náhodou** - program musí využívat generování náhodných hodnot přičemž pro testování musí být možné ovlivnit počáteční stav náhody například pomocí seedu.

## Volitelné funkce

Pro zájemce lze program rozšířit například o:

- několik různých typů vozidel,
- více členů záchranného týmu s různými schopnostmi,
- rozdílné typy zranění,
- možnost rozdělit tým na dvě skupiny,
- počasí měnící se během výpravy,
- denní a noční režim,
- omezenou viditelnost,
- vysílačku a komunikaci se základnou,
- možnost přivolat další pomoc,
- několik různých oblastí,
- různé obtížnosti,
- více typů katastrof,
- generování náhodné mapy,
- mapu zobrazovanou pomocí ASCII znaků,
- ukládání průběhu výpravy,
- načtení uložené hry,
- statistiky několika předchozích výprav,
- speciální události podle toho, jak se hráč během výpravy rozhodoval.

## Akceptační kritéria

Projekt bude považován za funkční, pokud:

1. Program lze spustit bez chyb.
2. Na začátku vznikne nová záchranná výprava.
3. Oblast obsahuje více vzájemně propojených míst.
4. Hráč se může mezi místy pohybovat.
5. Program správně rozpozná nedostupný směr.
6. Pohyb ovlivňuje alespoň jeden zdroj.
7. Vozidlo má svůj technický stav.
8. Vozidlo se může během výpravy poškodit.
9. V oblasti se nacházejí přeživší.
10. Přeživší lze zachránit.
11. Záchrana spotřebuje odpovídající zdroj.
12. Program obsahuje náhodné události.
13. Náhodné události mění stav výpravy.
14. Hráč musí v některých situacích rozhodovat mezi více možnostmi.
15. Volba hráče má viditelný dopad na další průběh.
16. Program dokáže reagovat na vyčerpání zdrojů.
17. Program dokáže ukončit výpravu úspěšně.
18. Program dokáže ukončit výpravu neúspěšně nebo ji přerušit.
19. Na konci se zobrazí souhrn výsledků.
20. Program korektně odmítne neplatný vstup.
21. Program během běžného průchodu nepadá a nevytváří nekonečné smyčky.

## Testovací scénáře

| č. | Scénář testu | Očekávaný výsledek |
|---|---|---|
| 1 | Spuštění programu | Vytvoří se nová výprava a zobrazí se základní stav. |
| 2 | Hráč zvolí dostupný směr | Tým se přesune a změní se stav paliva. |
| 3 | Hráč zvolí cestu, která z aktuálního místa neexistuje. | Program pohyb odmítne a výprava pokračuje beze změny. |
| 4 | Tým přijede k přeživším a zvolí pomoc | Počet zachráněných osob se zvýší a spotřebuje se zdravotnický materiál. |
| 5 | Tým najde přeživší, ale rozhodne se pokračovat | Lidé nejsou započítáni mezi zachráněné a tým pokračuje dál. |
| 6 | Nastane událost způsobující poškození vozidla | Technický stav vozidla se sníží. |
| 7 | Hráč se pokusí opravit poškozené vozidlo | Stav vozidla se zlepší a spotřebuje se opravárenský materiál. |
| 8 | Palivo klesne na nulu. | Vozidlo již nelze běžným způsobem použít. |
| 9 | Spuštění výpravy s předem známým seedem | Lze zopakovat stejnou sekvenci náhodných událostí. |
| 10 | Nastane další zemětřesení | Změní se stav alespoň části oblasti. |
| 11 | Hráč zadá neplatný vstup - například písmeno místo očekávaného čísla | Program nespadne a vyzve hráče k novému zadání. |
| 12 | Tým zachrání alespoň jednu skupinu lidí a vrátí se na základnu | Výprava je ukončena a zobrazí se výsledné statistiky. |
| 13 | Tým ztratí možnost pokračovat | Program výpravu ukončí jako neúspěšnou a zobrazí důvod. |
