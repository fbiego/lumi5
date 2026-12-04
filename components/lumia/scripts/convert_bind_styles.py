"""Convert LVGL Pro bind_style elements to conditional styles in project XML."""

import argparse
import re
import sys
from pathlib import Path
from xml.parsers import expat


TAG_NAME = b"<bind_style"
START_TAG = re.compile(rb"""<bind_style(?:[^"'<>]|"[^"]*"|'[^']*')*?/>""")
ATTRIBUTE = re.compile(rb"""(\s+)([\w:-]+)(\s*=\s*)(["'])(.*?)\4""", re.DOTALL)


def convert_xml(source):
    parser = expat.ParserCreate()
    edits = []

    def start_element(name, attributes):
        if name != "bind_style":
            return

        start = parser.CurrentByteIndex
        tag = START_TAG.match(source, start)
        subject = attributes.get("subject", "")
        ref_value = attributes.get("ref_value", "")
        required = {"name", "subject", "ref_value"}
        if (
            not tag
            or not required <= attributes.keys() <= required | {"selector"}
            or not re.fullmatch(r"[a-zA-Z_][a-zA-Z_0-9]*", subject)
            or not re.fullmatch(r"[+-]?[0-9]+", ref_value)
        ):
            raise ValueError(f"line {parser.CurrentLineNumber}: unsupported bind_style")

        enabled = f"{{{subject} == {int(ref_value)}}}".encode("ascii")

        def replace_attribute(match):
            space, key, equals, quote, _ = match.groups()
            if key == b"subject":
                return b""
            if key == b"ref_value":
                return space + b"enabled" + equals + quote + enabled + quote
            return match.group()

        new_tag = b"<style" + ATTRIBUTE.sub(replace_attribute, tag.group()[len(TAG_NAME):])
        edits.append((start, tag.end(), new_tag))

    # Expat identifies actual elements and byte offsets without reformatting the XML.
    parser.StartElementHandler = start_element
    parser.Parse(source, True)
    pieces = []
    previous_end = 0
    for start, end, replacement in edits:
        pieces.extend((source[previous_end:start], replacement))
        previous_end = end
    pieces.append(source[previous_end:])
    return b"".join(pieces), len(edits)


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument("root", type=Path, nargs="?", default=Path(__file__).resolve().parents[1])
    parser.add_argument("--dry-run", action="store_true", help="Report conversions without writing files")
    args = parser.parse_args()
    if not args.root.is_dir():
        parser.error(f"directory does not exist: {args.root}")

    changes = []
    for path in sorted(args.root.rglob("*.xml")):
        if not path.is_file():
            continue
        try:
            converted, count = convert_xml(path.read_bytes())
        except (OSError, ValueError, expat.ExpatError) as error:
            print(f"{path}: {error}", file=sys.stderr)
            return 1
        if count:
            changes.append((path, converted, count))

    for path, converted, count in changes:
        if not args.dry_run:
            path.write_bytes(converted)
        print(f"{path.relative_to(args.root)}: {count}")
    action = "Would convert" if args.dry_run else "Converted"
    print(f"{action} {sum(count for _, _, count in changes)} bindings in {len(changes)} XML files.")
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
