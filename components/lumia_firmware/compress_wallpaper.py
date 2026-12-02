"""Convert a generated RGB565 C image to LVGL's RLE format."""

import itertools
import re
import struct
import sys
from pathlib import Path


def encode_pixels(pixels):
    encoded = bytearray()
    literal = bytearray()

    def flush_literal():
        if literal:
            encoded.append(0x80 | (len(literal) // 2))
            encoded.extend(literal)
            literal.clear()

    for (pixel,), run in itertools.groupby(struct.iter_unpack("<H", pixels)):
        count = sum(1 for _ in run)
        value = struct.pack("<H", pixel)
        if count < 2:
            literal.extend(value)
            if len(literal) == 254:
                flush_literal()
        else:
            flush_literal()
            while count:
                chunk = min(count, 127)
                encoded.append(chunk)
                encoded.extend(value)
                count -= chunk
    flush_literal()
    return encoded


def compress_wallpaper(source, output):
    original = source.read_text()
    match = re.search(r"\b\w+_map\[\s*\]\s*=\s*\{([^}]*)\}", original)
    if not match or ".cf = LV_COLOR_FORMAT_RGB565," not in original:
        raise ValueError(f"{source}: expected an LVGL RGB565 C image")

    pixels = bytes.fromhex(" ".join(re.findall(r"0x([0-9a-fA-F]{2})\b", match[1])))
    compressed = encode_pixels(pixels)
    # LVGL stores method (1 = RLE), compressed size and pixel size before the payload.
    data = struct.pack("<III", 1, len(compressed), len(pixels)) + compressed
    array = "\n".join(
        "    " + ", ".join(f"0x{byte:02x}" for byte in data[i:i + 16]) + ","
        for i in range(0, len(data), 16)
    )
    start, end = match.span(1)
    converted, flags = re.subn(r"(\.flags\s*=\s*)0\b", r"\g<1>LV_IMAGE_FLAGS_COMPRESSED",
                               original[:start] + "\n" + array + "\n" + original[end:])
    if flags != 1:
        raise ValueError(f"{source}: expected one uncompressed image descriptor")
    output.write_text(converted)


if __name__ == "__main__":
    compress_wallpaper(Path(sys.argv[1]), Path(sys.argv[2]))
