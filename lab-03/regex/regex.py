import argparse
from pathlib import Path
import re


def main():
    parser = argparse.ArgumentParser(description="Поиск и удаление десятичных степеней двойки")
    parser.add_argument("--control", help="контрольная строка из generator --control")
    args = parser.parse_args()
    folder = Path(__file__).resolve().parent
    source = folder / "VPD_Lab3.txt"
    target = folder / "VPD_Lab3_final.txt"
    text = source.read_text(encoding="ascii")

    if not re.fullmatch(r"[0-9]{100000,}", text):
        parser.exit(1, "Нужна одна строка из минимум 100000 цифр без переноса.\n")
    if args.control is not None:
        positions = [match.start() for match in re.finditer(re.escape(args.control), text)]
        size = len(args.control)
        expected = [0, 50000 + size, len(text) - size]
        if not size or positions != expected or len(text) != 100000 + 3 * size:
            parser.exit(1, f"Контрольные вставки не совпали с ожидаемыми: {positions}\n")
        print(f"Контроль: {size} цифр, позиции с нуля: {positions}")

    patterns = [re.escape(str(2**exponent)) for exponent in range(65)]
    print("n\t2^n\tСовпадений")
    total = 0
    for exponent, pattern in enumerate(patterns):
        count = len(re.findall(pattern, text))
        print(f"{exponent}\t{2**exponent}\t{count}")
        total += count

    filtered = text
    for pattern in reversed(patterns):
        filtered = re.sub(pattern, "", filtered)
    target.write_text(filtered, encoding="ascii")
    print(f"Исходный файл: {source.stat().st_size} байт")
    print(f"Итоговый файл: {target.stat().st_size} байт")
    print(f"Сумма по 65 поискам: {total}")

    normal = re.findall("101", "10101")
    overlapping = re.findall(r"(?=(101))", "10101")
    print(f"Перекрытия в примере 10101: обычный поиск {len(normal)}, с lookahead {len(overlapping)}")


if __name__ == "__main__":
    main()
