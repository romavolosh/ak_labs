# Лабораторна робота 2

Волошин Роман, ІО-44 · Архітектура комп'ютерів 2. Процесори

Проєкт — невеликий калькулятор: заголовок `calculator.h` і два файли з кодом `calculator.cpp` та `main.cpp`. Збірка дає статичну бібліотеку `libcalculator.a` і виконуваний файл. Команди прогнані в Ubuntu, користувач `voloshyn`.

Вихідні тексти взято з прикладу [SergiiPiatakov/calculator](https://github.com/SergiiPiatakov/calculator). `Add` повертає суму з округленням, `Sub` віднімає через `Add`. `main` друкує `Add(2, 3)` і `Sub(7, 4)`.

## Makefile

`Makefile` збирає `libcalculator.a` і програму `calculator`. Є секція `clean`.

![make і запуск](screenshots/01-make.png)

`whoami` — voloshyn. `Add(2, 3) = 5`, `Sub(7, 4) = 3`.

## CMake і Ninja

`CMakeLists.txt` описує ту саму статичну бібліотеку і виконуваний файл `calc`. З нього згенеровано збірку Ninja: `build/build.ninja` і `build/CMakeFiles/rules.ninja`. Копії лежать у `ninja/`.

![make clean, cmake -G Ninja і запуск calc](screenshots/02-ninja.png)

`make clean` прибирає об’єкти Makefile. Далі `cmake -S . -B build -G Ninja`, `ninja -C build` і `./build/calc` з тим самим результатом.

## Що здавати

Каталог `calculator/` (вихідні файли, `Makefile`, `CMakeLists.txt`) і каталог `ninja/` (`build.ninja`, `rules.ninja`).
