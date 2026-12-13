# Лабораторна робота 5

Волошин Роман, ІО-44 · Архітектура комп'ютерів 2. Процесори

Модуль з лабораторної 4 розбито на два. `hello1` тримає список і експортує `print_hello()`. `hello2` має параметр `howmany` і викликає `print_hello()`. Заголовок лежить у `inc/hello1.h`, підключається як `#include "hello1.h"` через `ccflags-y`. Привітання йде через `pr_info`, попередження через `pr_warn`, помилка через `pr_err`.

`print_hello()` запам'ятовує час до і після друку. Під час вивантаження `hello1` друкує, скільки наносекунд тривав кожен друк.

## hello2 без hello1

![невідомий символ print_hello](screenshots/01-missing.png)

`insmod hello2.ko` без `hello1.ko` падає: `Unknown symbol print_hello`. Символ експортує перший модуль, тому другий сам не завантажується.

## Обидва модулі

![hello1, потім hello2, sysfs і rmmod](screenshots/02-load.png)

Порядок: спочатку `hello1.ko`, потім `hello2.ko`. Параметр у sysfs дорівнює 1. Після `rmmod hello2` і `rmmod hello1` журнал показує тривалість друку.

## 0 і 6

![howmany=0 і howmany=6](screenshots/03-warn.png)

Обидва значення дають попередження, модуль лишається завантаженим. Для 6 є шість привітань і шість тривалостей під час вивантаження `hello1`.

## Більше за 10

![howmany=11](screenshots/04-invalid.png)

`hello1` завантажений, `hello2` з `howmany=11` повертає `Invalid argument` і в список модулів не потрапляє.

## modinfo

![опис параметра howmany](screenshots/05-modinfo.png)

У `hello2` параметр `howmany` з описом для `modinfo`. Модуль залежить від `hello1`.
