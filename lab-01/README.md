# Лабораторная работа № 1 по ВПД

Панаитов Павел Ильич, группа М3О-104БВ-26, № 19 в списке.

Цель работы — посмотреть как собираются и запускаются программы на разных языках. Во всех примерах данные одинаковые. Мой ID — `М3О-104БВ-26/19`, контрольное значение — `304 × 19 = 5776`.

## окружение и версии

Работа в Windows через WSL, команды запускал из терминала Ubuntu в VS Code. Исходники в UTF-8.

| Инструмент | Версия |
|---|---|
| Ubuntu (WSL) | `Ubuntu 26.04.1 LTS` |
| Архитектура | `x86_64` |
| C — GCC | `gcc (Ubuntu 15.2.0-16ubuntu1) 15.2.0` |
| C++ — G++ | `g++ (Ubuntu 15.2.0-16ubuntu1) 15.2.0` |
| Python | `Python 3.14.4` |
| JavaScript — Node.js | `v22.22.1` |
| TypeScript — tsc | `Version 5.2.2` |
| Java — компилятор | `javac 21.0.13.0.3` |
| Java — JVM | `openjdk version "21.0.13.0.3" 2026-10-24` |
| C# и F# — .NET SDK | `10.0.115` |
| F# — FSI | `Microsoft (R) F# Interactive version 14.0.115.0 for F# 10.0` |
| Go | `go version go1.26.8 linux/amd64` |
| Rust | `rustc 1.93.1 (01f6ddf75 2026-02-11) (built from a source tarball)` |
| Bash | `GNU bash, version 5.3.9(1)-release (x86_64-pc-linux-gnu)` |
| Prolog — SWI-Prolog | `SWI-Prolog version 9.2.9 for x86_64-linux` |
| Assembler — GNU as | `GNU assembler (GNU Binutils for Ubuntu) 2.46` |
| GNU Make | `GNU Make 4.4.1` |
| Git | `git version 2.53.0` |

## программы

Полные команды по одному языку лежат в [RUN.md](RUN.md). Ассемблер собран для x86-64 через GNU as и GCC. Для него в задании требуется английская строка. Для остальных проверяются оба приветствия, ID и контрольное число.

| Язык | Файл | Сборка и запуск | Результат | Вывод проверен |
|---|---|---|---|---|
| C | `c/main.c` | `gcc c/main.c -o c/main` → `./c/main` | исполняемый файл | да, EN и RU |
| C++ | `cpp/main.cpp` | `g++ cpp/main.cpp -o cpp/main` → `./cpp/main` | исполняемый файл | да, EN и RU |
| Python | `python/main.py` | `python3 python/main.py` | скрипт | да, EN и RU |
| JavaScript | `javascript/main.js` | `node javascript/main.js` | скрипт под Node.js | да, EN и RU |
| TypeScript | `typescript/main.ts` | `tsc --target ES2017 --outDir typescript/dist typescript/main.ts` → `node typescript/dist/main.js` | файл JavaScript | да, EN и RU |
| Java | `java/Main.java` | `javac -encoding UTF-8 java/Main.java` → `java -cp java Main` | байткод .class | да, EN и RU |
| C# | `csharp/Program.cs` | `dotnet run --project csharp/Lab.csproj` | сборка .NET | да, EN и RU |
| F# | `fsharp/Program.fs` | `dotnet run --project fsharp/Lab.fsproj` | сборка .NET | да, EN и RU |
| Go | `go/main.go` | `go run go/main.go` | временный исполняемый файл | да, EN и RU |
| Rust | `rust/main.rs` | `rustc rust/main.rs -o rust/main` → `./rust/main` | исполняемый файл | да, EN и RU |
| Bash | `bash/main.sh` | `bash bash/main.sh` | скрипт | да, EN и RU |
| Prolog | `prolog/main.pl` | `swipl -s prolog/main.pl -g main -t halt` | исходник выполняет SWI-Prolog | да, EN и RU |
| Assembler | `asm/assembler.s` | `as asm/assembler.s -o asm/assembler.o` → `gcc asm/assembler.o -o asm/assembler` → `./asm/assembler` | объектный файл и ELF x86-64 | да, EN |

## кириллица и примеры вывода

В C и C++ строки записаны в UTF-8. В терминале Ubuntu тоже используется UTF-8, поэтому `printf` и `std::cout` выводят русские буквы как в исходниках. Кодировка терминала при проверке:

`UTF-8`.

### `make c`

```text
Hello to 304 from Pavel, number 19, group М3О-104БВ-26!
Привет, 304! Это Панаитов Павел Ильич, номер 19, группа М3О-104БВ-26!
Student ID: М3О-104БВ-26/19 | Language: C | Control: 5776
```

### `make cpp`

```text
Hello to 304 from Pavel, number 19, group М3О-104БВ-26!
Привет, 304! Это Панаитов Павел Ильич, номер 19, группа М3О-104БВ-26!
Student ID: М3О-104БВ-26/19 | Language: C++ | Control: 5776
```

### `make python`

```text
Hello to 304 from Pavel, number 19, group М3О-104БВ-26!
Привет, 304! Это Панаитов Павел Ильич, номер 19, группа М3О-104БВ-26!
Student ID: М3О-104БВ-26/19 | Language: Python | Control: 5776
```

### `make js`

```text
Hello to 304 from Pavel, number 19, group М3О-104БВ-26!
Привет, 304! Это Панаитов Павел Ильич, номер 19, группа М3О-104БВ-26!
Student ID: М3О-104БВ-26/19 | Language: JavaScript | Control: 5776
```

### `make ts`

```text
Hello to 304 from Pavel, number 19, group М3О-104БВ-26!
Привет, 304! Это Панаитов Павел Ильич, номер 19, группа М3О-104БВ-26!
Student ID: М3О-104БВ-26/19 | Language: TypeScript | Control: 5776
```

### `make java`

```text
Hello to 304 from Pavel, number 19, group М3О-104БВ-26!
Привет, 304! Это Панаитов Павел Ильич, номер 19, группа М3О-104БВ-26!
Student ID: М3О-104БВ-26/19 | Language: Java | Control: 5776
```

### `make csharp`

```text
Hello to 304 from Pavel, number 19, group М3О-104БВ-26!
Привет, 304! Это Панаитов Павел Ильич, номер 19, группа М3О-104БВ-26!
Student ID: М3О-104БВ-26/19 | Language: C# | Control: 5776
```

### `make fsharp`

```text
Hello to 304 from Pavel, number 19, group М3О-104БВ-26!
Привет, 304! Это Панаитов Павел Ильич, номер 19, группа М3О-104БВ-26!
Student ID: М3О-104БВ-26/19 | Language: F# | Control: 5776
```

### `make go`

```text
Hello to 304 from Pavel, number 19, group М3О-104БВ-26!
Привет, 304! Это Панаитов Павел Ильич, номер 19, группа М3О-104БВ-26!
Student ID: М3О-104БВ-26/19 | Language: Go | Control: 5776
```

### `make rust`

```text
Hello to 304 from Pavel, number 19, group М3О-104БВ-26!
Привет, 304! Это Панаитов Павел Ильич, номер 19, группа М3О-104БВ-26!
Student ID: М3О-104БВ-26/19 | Language: Rust | Control: 5776
```

### `make bash`

```text
Hello to 304 from Pavel, number 19, group М3О-104БВ-26!
Привет, 304! Это Панаитов Павел Ильич, номер 19, группа М3О-104БВ-26!
Student ID: М3О-104БВ-26/19 | Language: Bash | Control: 5776
```

### `make prolog`

```text
Hello to 304 from Pavel, number 19, group М3О-104БВ-26!
Привет, 304! Это Панаитов Павел Ильич, номер 19, группа М3О-104БВ-26!
Student ID: М3О-104БВ-26/19 | Language: Prolog | Control: 5776
```

### `make asm`

```text
Hello to 304 from Pavel, number 19, group М3О-104БВ-26!
```

## git

Для номера 19 остаток от деления на 5 равен 4, поэтому по заданию в отдельной ветке должна быть реализация Assembler. Ниже сохранён вывод из отдельного репозитория ЛР1 на момент подготовки отчёта.

### `git log --oneline --graph --all --decorate`

```text
*   6783520 (HEAD -> main) Слил ветку update
|\
| * f446aff (update) Обновил инструкции
|/
* 5729c7c Добавил файлы лабы
```

### `git status`

```text
On branch main
Changes not staged for commit:
  (use "git add <file>..." to update what will be committed)
  (use "git restore <file>..." to discard changes in working directory)
	modified:   RUN.md
	modified:   asm/assembler.s

Untracked files:
  (use "git add <file>..." to include in what will be committed)
	~$README.md

no changes added to commit (use "git add" and/or "git commit -a")
```

`git tag` — пока пусто.

`git remote -v` — пока пусто.

`CHANGELOG.md` пока не добавлен.

В отчёт к сдаче нужно вставить фрагмент реального конфликта в README и строку после его разрешения.
