# Лабораторная работа № 2 по ВПД

Панаитов Павел Ильич, группа М3О-104БВ-26, № 19 в списке.

В этой работе разбираю типы и массивы в C, проверяю макросы и стандарты и сравниваю время работы двух сборок. За основу C-части взят [rraild/laba-2-vpd](https://github.com/rraild/laba-2-vpd).

## Как запустить

[Основная программа](#основная-программа-лр2) · [Примеры через GCC](#отдельные-примеры-через-gcc) · [Все 13 языков ЛР1](#пункт-3-запуск-лр1) · [Стандарты C](#как-повторить-опыты-со-стандартами) · [Примеры с ошибками](#примеры-с-ошибками) · [Сборка по шагам](#сборка-gcc-по-шагам)

Запускаю в терминале Ubuntu (WSL). Из PowerShell в него можно перейти командой `wsl`. В Ubuntu из корня репозитория открываю папку лабораторной:

```bash
cd lab-02
```

Дальше все команды идут из этой папки. Если нужен VS Code, здесь же выполняю `code .`.

### Основная программа ЛР2

**Make.** Для быстрой проверки беру 100 000 значений на этап. Без `VALUES` запускается полная нагрузка.

```bash
make run VALUES=100000
make run
make release && ./build/release/vpd_lab2  # полная нагрузка с -O2
```

**GCC вручную.** `main.c` вызывает функции из других файлов, поэтому передаю их все одной команде. `-o` задаёт путь к готовой программе. Расширение `.exe` здесь просто часть имени. Сборку из WSL запускаю там же, через `./`.

```bash
mkdir -p build/manual
gcc -std=c17 -O0 main.c device.c timer.c types.c experiments/arrays.c -o build/manual/vpd_lab2.exe && ./build/manual/vpd_lab2.exe 100000
```

**CMake.** Сначала готовлю папку сборки, потом собираю и запускаю.

```bash
cmake -S . -B build/cmake -DCMAKE_BUILD_TYPE=Debug && cmake --build build/cmake && ./build/cmake/vpd_lab2 100000
```

### Отдельные примеры через GCC

Сначала создаю папку для готовых файлов:

```bash
mkdir -p build/manual
```

Между сборкой и запуском ставлю `&&`: программа запустится, только если GCC собрал её без ошибок. Можно копировать по одной строке.

```bash
# ASCII, ввод (ввести -7 19 3.04) и операторы
gcc -std=c17 experiments/ascii.c -o build/manual/ascii.exe && ./build/manual/ascii.exe
gcc -std=c17 experiments/io.c -o build/manual/io.exe && ./build/manual/io.exe
gcc -std=c17 experiments/operators.c -o build/manual/operators.exe && ./build/manual/operators.exe

# Макросы: обычная сборка и сборка с DEBUG
gcc -std=c17 experiments/macros.c -o build/manual/macros.exe && ./build/manual/macros.exe
gcc -std=c17 -DDEBUG experiments/macros.c -o build/manual/macros_debug.exe && ./build/manual/macros_debug.exe

# Типы и массивы: -DSTANDALONE включает свой main() в каждом файле
gcc -std=c17 -DSTANDALONE types.c -o build/manual/types.exe && ./build/manual/types.exe
gcc -std=c17 -DSTANDALONE experiments/arrays.c -o build/manual/arrays.exe && ./build/manual/arrays.exe

# Обход массива на C и на C++
gcc -std=c17 experiments/foreach.c -o build/manual/foreach_c.exe && ./build/manual/foreach_c.exe
g++ -std=c++11 foreach.cpp -o build/manual/foreach_cpp.exe && ./build/manual/foreach_cpp.exe
```

Для `io.exe` ввожу `-7 19 3.04` и нажимаю Enter. Проверка неверного ввода: `printf '%s\n' 'nope' | ./build/manual/io.exe`. Программа пишет ошибку и возвращает код 1.

Эти же примеры можно собрать разом командой `make experiments`. Потом, например, запустить `./build/experiments/ascii`.

### Пункт 3. Запуск ЛР1

`lab01` хранит копию исходников из `laba1_for_VPD` для пункта 3. В копии указана архитектура ассемблера `Linux x86-64` и поправлен формат идентификатора C++ (`/19`). [Makefile](lab01/Makefile) запускает все 13 программ по очереди.

```bash
cat laba1_all.txt                                  # весь сохранённый вывод
make -C lab01 --no-print-directory run-all           # запустить все 13 заново
make -C lab01 --no-print-directory c                 # запустить только C
```

В `laba1_all.txt` 55 строк. `head -n 12` показывает только начало файла, где помещаются C, C++ и Python. Для одного языка в последней команде вместо `c` можно подставить `cpp`, `python`, `js`, `ts`, `java`, `csharp`, `fsharp`, `go`, `rust`, `bash`, `prolog` или `asm`.

Чтобы повторить опыты с перенаправлением, пишу в новые файлы внутри `build`:

```bash
mkdir -p build
make -C lab01 --no-print-directory run-all > build/lab01.txt
make -C lab01 --no-print-directory run-all >> build/lab01.txt
make -C lab01 --no-print-directory run-all 2> build/lab01_errors.txt
make -C lab01 --no-print-directory run-all > build/lab01_combined.txt 2>&1
```

`>` записывает вывод с начала файла, `>>` добавляет к нему, `2>` отправляет сообщения об ошибках в файл, `2>&1` кладёт их туда же, куда идёт обычный вывод. Примеры результатов: [один запуск, 55 строк](laba1_all.txt), [два запуска, 110 строк](evidence/lab01_append.txt), [файл для ошибок](evidence/lab01_errors.txt), [общий вывод](evidence/lab01_combined.txt). Файл для ошибок пуст, потому что сборка и запуск прошли без ошибок.

## Среда

| Компонент | Проверенное значение |
|---|---|
| ОС | Windows с Ubuntu 26.04.1 LTS в WSL2 |
| Linux | 6.18.58.1-microsoft-standard-WSL2, x86_64 |
| GCC | 15.2.0 |
| GNU Make | 4.4.1 |
| CMake | 4.2.3, generator `Unix Makefiles` |
| Основной стандарт | C17 |
| Исходники и терминал | UTF-8 |

Полный вывод команд: [evidence/environment.txt](evidence/environment.txt).

## Файлы проекта

```text
main.c                 управление стадиями, progress bar, checksum
device.c / device.h    8-битный регистр, global/static/extern
timer.c / timer.h      три таймера одного участка вычислений
types.c / demos.h      типы, диапазоны, степени двойки
experiments/           массивы, ASCII, ввод/вывод, операторы, макросы
experiments/standards/ мини-пробы C90/C99/C11/C17/C23
experiments/unsafe/    намеренные учебные ошибки, запускаются отдельно
foreach.cpp            range-based for в C++
lab01/                 копия исходников ЛР1 только для пункта 3
evidence/              реальные результаты и диагностика компилятора
Makefile               непосредственные правила сборки
CMakeLists.txt         описание проекта для CMake
```

Основная программа вызывает `show_types`, `show_arrays`, `show_register`, затем обрабатывает три стадии нагрузки. Все исходные тексты находятся в перечисленных файлах. Примеры с неопределённым поведением не входят в основную программу.

## Типы и числа

| Размер, байт | Типы в проверенной среде |
|---:|---|
| 1 | `char`, `signed char`, `unsigned char`, `uint8_t` |
| 2 | `short`, `unsigned short`, `uint16_t` |
| 4 | `int`, `unsigned int`, `float`, `uint32_t` |
| 8 | `long`, `unsigned long`, `long long`, `unsigned long long`, `double`, `void *`, `uint64_t` |
| 16 | `long double` |

`CHAR_BIT=8`. Диапазон `int`: от -2147483648 до 2147483647; `UINT_MAX=UINT32_MAX=4294967295`, `UINT8_MAX=255`, `UINT64_MAX=18446744073709551615`.
`sizeof` возвращает `size_t`, поэтому используется `%zu`. Размеры получены экспериментально; язык гарантирует `sizeof(char)==1`, но не универсальную таблицу размеров всех типов.

Числа `304`, `0460` и `0x130` равны. При выводе: decimal `304`, octal `460`, hex `130`.
В [types.c](types.c) формируются `2^0..2^20`, `2^32=4294967296`, `2^48=281474976710656`.
`2^64=18446744073709551616` показано как `long double`, поскольку это значение больше максимума `uint64_t`.
У N битов есть `2^N` различных состояний. В данной среде 8 бит = 1 байт, 1 КиБ = 1024 Б, 1 МиБ = 1048576 Б, 1 ГиБ = 1073741824 Б. Десятичный кБ равен 1000 Б и отличается от КиБ.
Полная таблица: [evidence/types.txt](evidence/types.txt).

## Массивы и ASCII

| Массив | Размер массива | Размер элемента | Число элементов |
|---|---:|---:|---:|
| `char chars[304]` | 304 Б | 1 Б | 304 |
| `int integers[25]` | 100 Б | 4 Б | 25 |
| `double reals[25]` | 200 Б | 8 Б | 25 |

Число элементов получается как `sizeof(array)/sizeof(array[0])`. Указатель `char (*whole_array)[304]` указывает на целый массив; `sizeof(*whole_array)=304`.
После `{0}` первые элементы равны нулю. Затем char-массив печатается таблицей шириной 10, числовые массивы по одному элементу в строке. Вывод: [evidence/arrays.txt](evidence/arrays.txt).

В отдельной ошибочной пробе неинициализированные элементы при `-O0` и `-O2` в этих запусках тоже напечатались нулями. GCC предупредил о чтении неинициализированных объектов. Это не означает, что локальные массивы автоматически обнуляются: значения indeterminate, чтение может приводить к undefined behavior (UB), и на наблюдаемый результат нельзя полагаться. [Диагностика](evidence/unsafe_uninitialized_O0_compile.txt).

| Элемент массива | `sizeof` для 6 элементов | Поэлементный вывод `%c` |
|---|---:|---|
| `char` | 6 Б | MAI304 |
| `short` | 12 Б | MAI304 |
| `int` | 24 Б | MAI304 |
| `unsigned long long` | 48 Б | MAI304 |

ASCII-коды одинаковы, но место под каждый элемент различается. [Результат](evidence/ascii.txt).
С добавленным `\0` массив `char[]` становится C-строкой. Передача `short*`, `int*`, `unsigned long long*` в `%s` нарушает требования формата; GCC выдаёт предупреждения. В отдельной ошибочной пробе видна только `M` для широких элементов. Это наблюдение данной реализации, а не гарантированный способ печати строк. [Проба](experiments/unsafe/as_string.c).

## printf, scanf, управляющие символы

В [experiments/io.c](experiments/io.c) показаны `%d`, `%u`, `%o`, `%x/%X`, `%c`, `%s`, `%f`, `%p`, `%zu`.
Для адреса используется `(void *)&number`. При `scanf` для `double*` нужен `%lf`, а при `printf` для значения double используется `%f`.
`\n` начинает новую строку; `\t` вставляет табуляцию; `\r` возвращает курсор в начало строки; `\0` завершает C-строку, поэтому из `one\0two` через `%s` видно только `one`. `\\` и `\"` выводят обратный слеш и кавычку. Эффект `\v` и `\a` зависит от терминала.

Ввод `-7 19 3.04` успешно прочитан как int, unsigned int, double. Неверное `nope` вместо любого из трёх чисел даёт сообщение в stderr и код завершения 1. Проверяется результат каждого `scanf`.
В [keywords.c](experiments/unsafe/keywords.c) слово `switch` нельзя объявить именем переменной: это зарезервированное ключевое слово. `void main(void)` отклонён строгой проверкой; обычная программа использует `int main(...)`.

## Операторы и макросы

При начальных `a=3, b=7`: `a+++b` разбирается как `a++ + b`, результат 10, после него `a=4`. Следующее `b---a` разбирается как `b-- - a`, результат 3, после него `b=6`.
У `a=b++ + ++b` нет определённого стандартом результата: два изменения `b` не упорядочены относительно друг друга.

| Безопасное выражение | Результат |
|---|---:|
| `2 + 3 * 4` | 14 |
| `(2 + 3) * 4` | 20 |
| `1u << (1 + 1)` | 4 |
| `(1u << 1) + 1` | 3 |
| `(3 < 7) == 1` | 1 |
| `(6u & 3u) ^ 1u` | 3 |
| `1 || (0 && 0)` | 1 |

`const` задаёт типизированный объект; `#define` заменяет токены до компиляции. Не следует утверждать, что const-объект обязательно занимает место в оптимизированном бинарнике.
`BAD_SQUARE(2+3)` раскрывается в `2+3*2+3` и даёт 11. `GOOD_SQUARE(2+3)` со скобками даёт 25. Однако `GOOD_SQUARE(i++)` всё ещё дважды изменяет `i` без упорядочивания и имеет UB.
`#` превращает аргумент в строку `MAI304`, `##` формирует имя `item304`. С `-DDEBUG` появляется сообщение в stderr; без него код отладки исключается препроцессором. Обычный `if` является конструкцией выполнения программы. [Вывод макросов](evidence/macros.txt), [DEBUG stderr](evidence/macros_debug.txt.stderr).

## Регистр и области видимости

В `device.c` регистр имеет тип `uint8_t`. Маска формируется `1u << n`. Установка: `reg |= mask`; сброс: `reg &= (uint8_t)~mask`; переключение: `reg ^= mask`; проверка: `(reg & mask)!=0`.
После установки POWER/READY/ERROR регистр равен `0x07`, после сброса ERROR `0x03`, после переключения TX/RX `0x1B`. Он выводится десятично, шестнадцатерично и двоично.

`global_runs` определяется ровно один раз в `device.c`, а `extern` в `device.h` объявляет его другим модулям. File-scope `static internal` виден только в `device.c`; попытка обратиться к нему из другого файла закончилась ошибкой линковки [undefined reference](evidence/unsafe_private_state_compile.txt).
Локальный `static calls` сохраняется между вызовами. После трёх стадий: `global_runs=3`, `internal_calls=3`. Обычные локальные переменные имеют автоматическое время жизни.
`auto int` в C17 задаёт автоматический локальный объект. В C23 `auto x=304` дополнительно позволяет вывести тип по инициализатору. `register` является исторической подсказкой и не гарантирует физическое размещение в регистре CPU.

## Нагрузка, циклы и время

Каждая из трёх стадий обрабатывает **240 000 000** значений `uint64_t`; это больше требуемых 100 000. Переходы `STAGE_FOR -> STAGE_WHILE -> STAGE_DO_WHILE -> STAGE_DONE` задаются внутри `switch`. На стадиях используются соответственно `for`, `while`, `do...while`. Выполняются реальные сдвиги, XOR, сложение и умножение по модулю `2^64`; sleep не применяется.
Progress bar обновляется примерно раз на 1% с `\r` и `fflush(stdout)`. В конце стадии печатается новая строка. При перенаправлении в файл сохраняются сами символы `\r`, а не анимация.

```text
for          [##############################] 100%
while        [##############################] 100%
do...while   [##############################] 100%
Checksum: 0xFD8C84E7C534E794
Completed: 0x3F (00111111), all flags: yes
global_runs=3, internal_calls=3
```

Маска `0x3F` подтверждает шесть завершённых частей: types, arrays, bits, for, while, do...while.

| Сборка | time/difftime, с | clock, с | gettimeofday, с | Размер, Б |
|---|---:|---:|---:|---:|
| `-O0` | 11 | 10.728265 | 10.737266 | 21432 |
| `-O2` | 3 | 2.762312 | 2.763318 | 21400 |

Все три таймера охватывают один и тот же участок одной нагрузки. `time/difftime` показывает прошедшее время с секундной дискретностью, `clock/CLOCKS_PER_SEC` время CPU, `gettimeofday` прошедшее время с дробной частью. Здесь `CLOCKS_PER_SEC=1000000`; это коэффициент перевода, а не частота процессора.
Целевой интервал 8-15 секунд достигнут для основной сборки `-O0`. При том же количестве значений `-O2` работает быстрее и даёт тот же checksum. На другом компьютере и при другой загрузке время изменится; объём можно задать аргументом.
[Исходный вывод -O0](evidence/workload_O0.txt), [вывод -O2](evidence/workload_O2.txt), [данные измерений](evidence/measurements.json).

## Стандарты C

Опыты выполнены с `-pedantic-errors`, чтобы расширения GCC не скрывали различия стандартов.

| Возможность | C90 | C99 | C11 | C17 | C23 |
|---|---|---|---|---|---|
| `// comment` | ошибка | да | да | да | да |
| `for (int i=0; ...)` | ошибка | да | да | да | да |
| `_Static_assert` | ошибка | ошибка | да | да | да |
| `0b100110000` | ошибка | ошибка | ошибка | ошибка | да |
| `auto x=304` | ошибка | ошибка | ошибка | ошибка | да |

`__STDC_VERSION__`: в C90 не определён, C99=199901, C11=201112, C17=201710, C23=202311. У установленного GCC без `-std` получено 202311.
[Полная матрица](evidence/standards.tsv), [стандарт по умолчанию](evidence/standard_default.txt). Диагностика отклонённых программ находится в `evidence/standard_*.stderr`.

### Как повторить опыты со стандартами

Создаю `build/manual`, если её ещё нет. Здесь в каждой команде выбран стандарт, с которым пример собирается:

```bash
mkdir -p build/manual
gcc -std=c17 experiments/standards/standard_probe.c -o build/manual/probe.exe && ./build/manual/probe.exe
gcc -std=c17 experiments/standards/storage.c -o build/manual/storage.exe && ./build/manual/storage.exe
gcc -std=c99 -pedantic-errors experiments/standards/c99_for.c -o build/manual/c99_for.exe && ./build/manual/c99_for.exe
gcc -std=c99 -pedantic-errors experiments/standards/c99_comment.c -o build/manual/c99_comment.exe && ./build/manual/c99_comment.exe
gcc -std=c11 -pedantic-errors experiments/standards/c11_assert.c -o build/manual/c11_assert.exe && ./build/manual/c11_assert.exe
gcc -std=c23 -pedantic-errors experiments/standards/c23_binary.c -o build/manual/c23_binary.exe && ./build/manual/c23_binary.exe
gcc -std=c23 -pedantic-errors experiments/standards/c23_auto.c -o build/manual/c23_auto.exe && ./build/manual/c23_auto.exe
```

Для сравнения меняю `-std`. Например, `gcc -std=c17 -pedantic-errors -fsyntax-only experiments/standards/c23_binary.c` должен выдать ошибку. Так можно повторить сравнение из таблицы.

### Примеры с ошибками

В `experiments/unsafe` проверяю сообщения GCC. В первых трёх примерах жду предупреждения, в последних трёх — ошибки. Команды выполняю по одной.

```bash
mkdir -p build/manual
gcc -std=c17 -Wall -Wextra -O2 -c experiments/unsafe/uninitialized.c -o build/manual/uninitialized.o
gcc -std=c17 -Wall -Wextra -c experiments/unsafe/unsequenced.c -o build/manual/unsequenced.o
gcc -std=c17 -Wall -Wextra -c experiments/unsafe/as_string.c -o build/manual/as_string.o
gcc -std=c17 -Wall -Wextra -pedantic-errors -fsyntax-only experiments/unsafe/keywords.c
gcc -std=c17 -Wall -Wextra -pedantic-errors -fsyntax-only experiments/unsafe/void_main.c
gcc -std=c17 -Wall -Wextra -pedantic-errors experiments/unsafe/private_state.c device.c -o build/manual/private_state.exe
```

У `private_state.c` ошибка возникает при линковке, поэтому в команде есть `device.c` и нет `-c`. Полные команды опытов с `-O0` и `-O2` и их вывод — в [журнале](evidence/commands.txt).

## Сборка GCC по шагам

```bash
mkdir -p build/manual
gcc -std=c17 -E main.c -o build/manual/main.i
gcc -std=c17 -E -P main.c -o build/manual/main_no_lines.i
gcc -std=c17 -O0 -S main.c -o build/manual/main.s
for module in main device timer types experiments/arrays; do
    gcc -std=c17 -Wall -Wextra -Wpedantic -O0 -c "$module.c" -o "build/manual/${module##*/}.o"
done
gcc build/manual/{main,device,timer,types,arrays}.o -o build/manual/vpd_lab2_steps.exe
./build/manual/vpd_lab2_steps.exe 100000
```

Путь сборки: `.c -> .i -> .s -> .o -> executable`.
`-E` выполняет препроцессор, `-S` выдаёт assembly, `-c` создаёт объектный файл, заключительная команда GCC линкует объекты. В `.i` раскрыты `#include` и макросы; `-P` убирает line markers и не исключает объявления из заголовков библиотек.

В полученном `main.i` есть `extern unsigned long global_runs;`. В x86-64 файле `main.s` после метки `main:` находятся `endbr64`, `pushq %rbp`, `movq %rsp,%rbp`, `subq $112,%rsp`. [Проверенные фрагменты](evidence/build_stages.txt).

`-Wall`, `-Wextra`, `-Wpedantic` включают предупреждения; `-g` добавляет отладочную информацию; `-O0` отключает основные оптимизации, `-O2` включает обычные оптимизации производительности. Изменение поведения ошибочных программ с UB при оптимизации не является надёжным экспериментом о содержимом памяти.

В [Makefile](Makefile) используется правило `$(OBJDIR)/%.o: %.c`: `$@` обозначает создаваемый объектный файл, `$<` первый исходник. В правиле линковки `$^` обозначает все объектные файлы. `-MMD -MP` создаёт зависимости от заголовков. Повторная сборка пересобирает только затронутые модули. `make clean` удаляет результаты основных Make-целей; `make -C lab01 clean` очищает копию первой лабораторной.

В [CMakeLists.txt](CMakeLists.txt) перечислены те же модули и установлен C17. `cmake -S . -B build/cmake` конфигурирует отдельную папку сборки, `cmake --build build/cmake` запускает созданные правила. Файлы в build вручную не редактируются.
Ручная сборка требует явно вызвать каждый шаг GCC. Make исполняет правила из Makefile и отслеживает зависимости. CMake описывает проект и генерирует систему сборки. Ни Make, ни CMake не заменяют компилятор. Все три проверенных способа дали одинаковый checksum на 100 000 значений.

## foreach и проверка комплекта

[C](experiments/foreach.c) обходит массив по индексам через обычный `for`. [C++](foreach.cpp) использует range-based `for`: «foreach» обозначает идею обхода коллекции, а синтаксис зависит от языка. Оба примера выводят 3, 0, 4.

```bash
git status
git log --oneline -5
```

Итоги: [проверки ЛР2](evidence/verification.txt), [проверки пункта 3](evidence/lab01_verification.txt), [команды и диагностика](evidence/commands.txt).

В пунктах 1–7 идут отдельные опыты, в пунктах 8–12 основная программа с замерами времени. Дальше проверяю стандарты и макросы (13–15), собираю вручную через GCC (16), затем через Make и CMake (17–18). Последний опыт — обход массива на C++ (19).
В Git лежат исходники и результаты опытов. Новые файлы сборки складываю в `build`, эту папку Git пропускает.

Главный вывод: размеры типов зависят от реализации, синтаксис языка от выбранного стандарта, таймеры и команды запуска от ОС. Явная инициализация и корректные типы нужны независимо от того, какие числа однажды напечатала ошибочная программа.
