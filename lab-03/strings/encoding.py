def show_unicode_encodings():
    for text in ("Hello", "Привет", "ёж", "大学", "😳"):
        print(f"{text}: {len(text)} кодовых точек")
        for encoding in ("utf-8", "utf-32-le", "utf-32-be"):
            data = text.encode(encoding)
            print(f"  {encoding:<9} {len(data):2} байт  {data.hex(' ')}")

    print("\n大学 в UTF-32 с BOM:", "大学".encode("utf-32").hex(" "))


def show_yo():
    single_byte = bytes([0xB8])
    print("\nB8 в Windows-1251:", single_byte.decode("cp1251"))
    try:
        single_byte.decode("utf-8")
    except UnicodeDecodeError as error:
        print("B8 в UTF-8: ошибка декодирования (" + error.reason + ")")
    for encoding in ("cp1251", "utf-8", "utf-32-le"):
        print(f"ё в {encoding}: {'ё'.encode(encoding).hex(' ')}")


def show_identifiers():
    actual = "М3О-304БВ-26"
    lookalike = "M3O-304БВ-26"
    print()
    for group in (actual, lookalike):
        points = " ".join(f"U+{ord(letter):04X}" for letter in group[:3])
        print(f"{group}: {points}")
    print("Строки равны:", actual == lookalike)
    студент = 19
    学生 = 304
    print(f"Python: студент={студент}, 学生={学生}")


if __name__ == "__main__":
    show_unicode_encodings()
    show_yo()
    show_identifiers()
