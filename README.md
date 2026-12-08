# [Žaidimo pavadinimas / Game name]

**Autorius / Author:** [vardas pavardė / your name]

**Taisyklės / Rules:** [3–5 sakiniai: kaip laimima, kaip pralaimima, kokie klavišai. / 3–5 sentences: how you win, how you lose, which keys there are.]

---

> Viską virš šios linijos parašai tu (M1). Viskas žemiau yra praktikos aprašas: palik jį arba ištrink, kai M6 parašysi savo README.
>
> You write everything above this line (M1). Everything below is the practice brief: keep it, or delete it when you write your own README in M6.

# Struktūrinio programavimo praktika (C++)

Sukurk savo žaidimą C++ kalba su grafine biblioteka [raylib](https://www.raylib.com/): **Gyvatėlė, Breakout, Minų laukas, 2048, Pong** arba **Labirintas su lygiais** (norintiems sunkiau – **Tetris**). Dirbi individualiai, šešiais etapais, ir gale gini savo darbą.

## Kaip dirbti

- **Atsidaryk** projektą CLion (File → Open → šis aplankas). CMake profilis **Debug** (MinGW) jau paruoštas `CMakePresets.json`.
- **raylib nieko diegti nereikia:** pirmą kartą sukompiliuojant CMake ją atsisiunčia ir sukompiliuoja pats (minutę ar dvi), vėliau naudoja jau paruoštą.
- **Paleisti:** konfigūracija **game** → ▶ Run. Atsidaro langas; Esc, Q arba lango X jį uždaro. Žaidimas pats persijungia į projekto aplanką, todėl `levels/` (M4) ir `scores.txt` (M5) randami, kad ir kaip paleistum.
- **Testai:** CLion konfigūracija **All CTest** → Run, arba terminale `ctest --preset debug`. Tai CI patikrinimai (`checks/`) ir nuo M6 tavo testai (`tests/`). Nė vienas neatidaro lango.
- **raylib – tik `main.cpp` ir `render.cpp`.** Žaidimo taisyklės (`game.cpp`, nuo M4 `level.cpp`, nuo M5 `scores.cpp`) yra paprastas C++ bibliotekoje `game_core`, be raylib: taip jas galima testuoti be lango, ir CI, kuriame ekrano nėra.
- **Kompiliatorius griežtas:** C++20, `-Wall -Wextra -Werror -pedantic -Wvla`. Įspėjimas yra klaida.
- **CI** (`.github/workflows/ci.yml`) po kiekvieno push ir kiekvienos žymės sukompiliuoja žaidimą ir raylib Linux su AddressSanitizer + UndefinedBehaviorSanitizer ir paleidžia `ctest`. Kas nepavyko ir kodėl, rašo paleidimo **Summary** puslapis. Žalia varnelė prie žymės yra etapo atidavimo dalis.
- **Atiduoti etapą:** `git tag m1` ir `git push origin m1` (m2 … m6 – taip pat).
- **Nekeisk** `checks/`, `CMakePresets.json` ir `.github/`: juos naudoja CI.
- Etapai, skeletai ir užuominos svetainėje: programuoki.lt → Struktūrinio programavimo praktika (C++).

## Vertinimas

| | % |
|---|---|
| Etapai M1–M6 | 50 |
| Kodo kokybė ir testai | 20 |
| Gynimas | 30 |

## Etapai

| Etapas | Tikslas | % |
|---|---|---|
| M1 | Moduliai (`game`, `render`, `main.cpp`), langas, žaidimo ciklas ir tvarkinga pabaiga | 5 |
| M2 | Visa žaidimo būsena vienoje `Game` struktūroje, piešiama viena funkcija | 8 |
| M3 | Klaviatūra ir taisyklės: veiksmai, laimėjimas ir pralaimėjimas | 10 |
| M4 | Lygiai iš tekstinių failų: sugadintas ar dingęs failas – aiškus pranešimas, ne lūžis | 9 |
| M5 | Geriausių rezultatų lentelė faile, išlieka po paleidimo iš naujo | 9 |
| M6 | Taisyklių testai per `ctest` (be lango); tvarkingi moduliai; CI švarus su ASan/UBSan | 9 |
| Gynimas | Paaiškini ir pakeiti savo kodą | 30 |

---

# Structured Programming Practice (C++)

Build your own game in C++ with the graphics library [raylib](https://www.raylib.com/): **Snake, Breakout, Minesweeper, 2048, Pong** or **a Maze with levels** (for something harder: **Tetris**). You work alone, in six milestones, and defend your work at the end.

## How to work

- **Open** the project in CLion (File → Open → this folder). The **Debug** CMake profile (MinGW) is ready in `CMakePresets.json`.
- **Nothing to install for raylib:** the first build downloads and builds it (a minute or two); later builds reuse it.
- **Run:** the **game** configuration → ▶ Run. A window opens; Esc, Q or the window's X closes it. The game switches to the project folder by itself, so `levels/` (M4) and `scores.txt` (M5) are found however you start it.
- **Tests:** the CLion configuration **All CTest** → Run, or in the terminal `ctest --preset debug`. These are the CI checks (`checks/`) and, from M6, your own tests (`tests/`). None of them opens a window.
- **raylib only in `main.cpp` and `render.cpp`.** The game's rules (`game.cpp`, from M4 `level.cpp`, from M5 `scores.cpp`) are plain C++ in the library `game_core`, without raylib: that way they can be tested without a window, also in CI, which has no screen.
- **The compiler is strict:** C++20, `-Wall -Wextra -Werror -pedantic -Wvla`. A warning is an error.
- **CI** (`.github/workflows/ci.yml`) builds the game and raylib on Linux with AddressSanitizer + UndefinedBehaviorSanitizer after every push and every tag, and runs `ctest`. The run's **Summary** page says what failed and why. A green check on the tag is part of handing a milestone in.
- **Hand a milestone in:** `git tag m1` and `git push origin m1` (the same for m2 … m6).
- **Don't change** `checks/`, `CMakePresets.json` or `.github/`: CI uses them.
- Milestones, skeletons and hints are on the site: programuoki.lt → Structured Programming Practice (C++).

## Grading

| | % |
|---|---|
| Milestones M1–M6 | 50 |
| Code quality and tests | 20 |
| Defence | 30 |

## Milestones

| Milestone | Goal | % |
|---|---|---|
| M1 | Modules (`game`, `render`, `main.cpp`), the window, the game loop and a clean exit | 5 |
| M2 | The whole game state in one `Game` struct, drawn by one function | 8 |
| M3 | Keyboard and rules: actions, winning and losing | 10 |
| M4 | Levels from text files: a broken or missing file gives a clear message, not a crash | 9 |
| M5 | A high-score table in a file that survives a restart | 9 |
| M6 | Tests of the rules run by `ctest` (no window); tidy modules; CI clean under ASan/UBSan | 9 |
| Defence | You explain and change your own code | 30 |
