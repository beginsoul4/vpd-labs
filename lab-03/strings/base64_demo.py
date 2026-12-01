from base64 import b64decode, b64encode, urlsafe_b64encode


def main():
    text = "大学"
    raw = text.encode("utf-8")
    encoded = b64encode(raw).decode("ascii")
    decoded_bytes = b64decode(encoded, validate=True)
    decoded_text = decoded_bytes.decode("utf-8")
    print(f"{text} → {raw.hex(' ')} → {encoded} → {decoded_bytes.hex(' ')} → {decoded_text}")
    print(f"Длина UTF-8: {len(raw)} байт. Длина Base64: {len(encoded)} знаков ASCII.")
    assert decoded_bytes == raw and decoded_text == text

    for sample in (b"A", b"AB", b"ABC"):
        print(sample, "→", b64encode(sample).decode("ascii"))

    sample = bytes.fromhex("FB FF EF 01 02")
    print("Base64:   ", b64encode(sample).decode("ascii"))
    print("Base64URL:", urlsafe_b64encode(sample).decode("ascii"))


if __name__ == "__main__":
    main()
