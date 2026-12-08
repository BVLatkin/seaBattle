# Задания: вторая версия «Морского боя»

Богдан сделал окно игры и правила, в которые встроены все четыре способности.
Сейчас способности — **заглушки**: число использований равно 0, поэтому кнопки
в окне серые. Задача — написать логику в своих файлах и включить способность,
поставив число использований.

**Правило команды:** каждый меняет только свои файлы. Тогда ветки сливаются
без конфликтов. `game.cpp` и `gui.cpp` не трогать — если там что-то нужно,
написать Богдану.

## Как начать

1. `git checkout main` и `git pull`
2. Создать свою ветку (команды ниже).
3. Для окна поставить raylib:
   - **Mac:** `brew install raylib pkg-config`
   - **Windows:** ничего не нужно, Visual Studio скачает raylib сама.
4. Проверять себя тестом (проверки способности включаются, когда число
   использований больше 0):
   ```
   mkdir -p build
   g++ -std=c++17 -Iinclude tests/game_test.cpp src/board.cpp src/game.cpp src/ai.cpp src/sonar.cpp src/torpedo.cpp src/smoke.cpp src/counterattack.cpp -o build/game_test && ./build/game_test
   ```
   На Mac можно `clang++`, в Visual Studio — цель **game_test.exe**.
5. Запуск окна на Mac:
   ```
   clang++ -std=c++17 -Iinclude src/*.cpp $(pkg-config --cflags --libs raylib) -o build/seabattle && ./build/seabattle
   ```
   В Visual Studio — цель **seabattle.exe**, Ctrl+F5.
6. Коммитить маленькими шагами, затем `git push -u origin <ветка>` и
   Pull Request в `main`.

## Эльдар — сонар, дымовая завеса, правка ИИ

Ветка: `git checkout -b feature/sonar-smoke`

Файлы: `include/sonar.h`, `src/sonar.cpp`, `include/smoke.h`, `src/smoke.cpp`,
`include/ai.h`, `src/ai.cpp`

**Сонар** — `SonarScan` в `src/sonar.cpp`
- Пройти квадрат 3×3 вокруг `center` (строки и столбцы от −1 до +1).
- Клетки за краем поля пропускать (`Board::InBounds`).
- Считать клетки, где `board.CellAt(...)` — `Cell::kShip` или `Cell::kHit`.
- В `include/sonar.h` поставить `kSonarUses = 3`.

**Дымовая завеса** — `src/smoke.cpp`
- `Activate()`: если завеса уже стоит или `uses_left_ == 0` — `false`; иначе
  уменьшить `uses_left_`, `active_ = true`, вернуть `true`.
- `Filter(real)`: под завесой компьютер всегда «видит» промах —
  вернуть `ShotResult::kMiss`.
- `OnEnemyTurnEnd()`: `active_ = false`.
- В `include/smoke.h` поставить `kUses = 1`.

**ИИ** — `src/ai.cpp`
- В длинной партии `NextShot()` бросает «Нет доступных клеток для выстрела»,
  хотя корабли ещё есть. Когда основные клетки закончились, стрелять по любой
  ещё не обстрелянной клетке, исключение не бросать.

Готово, когда `game_test` пишет «сонар: OK» и «дымовая завеса: OK», а в окне
работают кнопки «Сонар» и «Дым. завеса».

## Дима — торпеда, контратака, поле 12×12

Ветка: `git checkout -b feature/torpedo-counter`

Файлы: `include/torpedo.h`, `src/torpedo.cpp`, `include/counterattack.h`,
`src/counterattack.cpp`, `include/board.h` (только две константы)

**Торпеда** — `LaunchTorpedo` в `src/torpedo.cpp`
- `horizontal == true` — идти по строке `line` слева направо; `false` — по
  столбцу `line` сверху вниз.
- Первую клетку `Cell::kShip` обстрелять через `board.Shoot(row, col)` и
  вернуть `{результат, {row, col}}`. Промахи и подбитые палубы пролетать.
- Если целых палуб на линии нет — вернуть `TorpedoResult{}`.
- В `include/torpedo.h` поставить `kTorpedoUses = 1`.

**Контратака** — `src/counterattack.cpp`
- `OnEnemyShot(result)`: если `result == ShotResult::kKill` и
  `uses_left_ > 0` — уменьшить `uses_left_` и вернуть `true`, иначе `false`.
- В `include/counterattack.h` поставить `kUses = 2`.

**Поле 12×12** — `include/board.h`
- `kSize = 12`
- `kFleet[] = {5, 4, 3, 3, 2, 2, 2, 1, 1, 1, 1}`
- Проверить `board_test`:
  ```
  g++ -std=c++17 -Iinclude tests/board_test.cpp src/board.cpp -o build/board_test && ./build/board_test
  ```

Готово, когда `board_test` пишет «поле 12×12, 11 кораблей», `game_test` —
«торпеда: OK» и «контратака: OK», а в окне работают кнопки «Торпеда» и
после потери корабля появляется «КОНТРАТАКА!».

## Порядок слияния

Ветки Эльдара и Димы не пересекаются по файлам — Pull Request можно сливать
в любом порядке. После каждого слияния все делают `git checkout main` и
`git pull`.
