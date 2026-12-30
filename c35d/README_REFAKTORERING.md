# C35 – konkret refaktoreringsförslag

Detta är en alternativ arbetskopia av c35-cleaned, inte en färdig spelversion. Originalets SFML/alib-rendering och MacPorts-byggmiljö behålls. Git-metadata och editor-workspace ingår inte. Originalarkivet innehöll inte grafikresurser eller alib.

## Struktur och ansvar

- app: MainFrame äger GamePlay, GameEngine, Conductor och MapGui.
- framework: FrameSystem och input-dispatch.
- core: grundtyper, repository, logg och RNG.
- model: Board, Unit, Player, HexCore, ActionType och UnitAction.
- simulation: kommandodata, GameEngine, fristående CombatSystem och pathfinding.
- gameplay: enhetsval och kartinteraktion.
- sequence: en enkel ägande FIFO-kö för tidsberoende sekvenser.
- ui: Action (befintlig knappklass), MapGui och Minimap.

## Genomförda ändringar

Board äger inte längre vald enhet eller knapplayout. GamePlay äger valet och MapGui översätter ActionType till befintliga Action-knappar. Board får vald enhet explicit vid rendering. GUI får första chansen att konsumera input före kartan; modal input skickas inte vidare till vanliga listeners. System-frame har första prioritet. Kartklick på tom hex växlar fortfarande väg, precis som i prototypen.

GameCommand är data; GameEngine tar emot den. Attack validerar angripare, riktning och fiende och använder CombatSystem för att beräkna rundor. **Detta är endast en förhandsberäkning:** ingen HP ändras i spelvärlden. Övriga kommandon returnerar Not implemented. Knapparna har fortfarande sina tidigare loggcallbacks; engine är ännu inte kopplad till dem. Conductor är en kö för Sequence, inte en färdig BattleSequence. MainFrame uppdaterar kön, men inga sekvenser läggs in ännu. Köobjekt ska inte modifiera kön reentrant under Update.

RNG:s tidigare oinitierade pekare ersätts med en ägd motor. Repository återanvänder inte ID efter clear. Spawn kontrollerar typ, spelare och koordinater. Flodmasken för motsatt riktning korrigeras.

## Nästa steg

1. Bygg och kör på din Mac med befintliga beroenden. Kontrollera knappar, minimap, kartval och kamerapanorering.
2. Flytta rendering från Board till BoardView och kamerans koordinater till Camera. Board och Unit har fortfarande alib/SFML-beroenden.
3. Låt GamePlay skapa konkreta kommandon från Action-knapparna. Bestäm regler för tur, rörelse, ägarskap och attack.
4. Utöka CommandResult med stabila enhets-ID:n och presentationssnapshots. Implementera atomisk applicering av stridsresultat inklusive död, urval, hex-medlemskap och eventuell framryckning. Implementera BattleSequence som spelar upp resultatet, inte beräknar det igen.
5. Samla global Board och repositories i GameState/GameSession först när referensmodellen kan migreras säkert. Controllers är kvar som oanvända utkast. Behåll FrameSystem-interface tills ett konkret behov motiverar ändring.

## Bygg och test

Makefile har anpassats till undermappar, men behåller clang++-mp-23, C++26, ../anim och /opt/local. Kör `make clean && make` på din befintliga utvecklingsmiljö. Fullt bygge kunde inte genomföras här eftersom clang++-mp-23 och projektets externa beroenden saknas. Debug och release make dry-run fungerade. Fristående test av CombatSystem och Conductor kördes framgångsrikt med:

```sh
g++ -std=c++20 -Wall -Wextra -Werror -I src/simulation -I src/sequence tests/core.cpp src/simulation/Combat.cpp -o /tmp/c35-core
/tmp/c35-core
```

Testet kontrollerar 100 stridsförlopp, ogiltiga stridsvärden och sekvenskön. Det verifierar inte GUI, GameEngine-integration eller hela spelet.
