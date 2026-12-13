# Лабораторна робота 6

Волошин Роман, ІО-44 · Архітектура комп'ютерів 2. Процесори

Завдання 1. Замість друку помилки і `-EINVAL`, коли `howmany` більше за 10, стоїть `BUG_ON(howmany > 10)` у `hello2.c`. П'яте виділення елемента списку примусово стає `NULL`: `kmalloc` викликається, покажчик звільняється і обнуляється, далі `BUG_ON(!item)` у `hello1.c`. У `Makefile` додано `-g`, щоб за адресою з oops знайти рядок.

Звичайне завантаження з `howmany=1` лишається робочим.

![hello1 і hello2 без аварії](screenshots/01-load.png)

## howmany=11

`BUG_ON` спрацьовує в `hello2_init` ще до друку.

![oops, hello2_init](screenshots/02-bug.png)

![kernel BUG at hello2.c:22](screenshots/02-bug-line.png)

Рядок 22 — це `BUG_ON(howmany > 10)`.

## П'яте виділення

`howmany=5` дає попередження і чотири привітання, на п'ятому елементі покажчик нульовий.

![oops, print_hello](screenshots/03-null.png)

![kernel BUG at hello1.c:35](screenshots/03-null-line.png)

Рядок 35 — це `BUG_ON(!item)`.

## Де саме впало

Адреси з oops: `hello2_init+0x8c` і `print_hello+0x98`. `scripts/faddr2line` на модулях із `-g` дає ті самі рядки.

![faddr2line](screenshots/04-where.png)

Після `BUG_ON` модуль лишається в ядрі, звичайний `rmmod` його вже не знімає. Тому ці два запуски зроблені останніми, кожен у своєму завантаженні QEMU.
