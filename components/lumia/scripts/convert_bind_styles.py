"""Convert legacy LVGL Pro style bindings in project XML."""

import argparse
import re
import sys
from collections import defaultdict
from pathlib import Path
from xml.parsers import expat


TAG_NAME = b"<bind_style"
START_TAG = re.compile(rb"""<(?:[^"'<>]|"[^"]*"|'[^']*')*>""")
ATTRIBUTE = re.compile(rb"""(\s+)([\w:-]+)(\s*=\s*)(["'])(.*?)\4""", re.DOTALL)
IDENTIFIER = re.compile(r"[a-zA-Z_][a-zA-Z_0-9]*")
LINE_END = re.compile(rb"[ \t]*\r?\n")


def parent_style_edit(source, start, attributes):
    tag = START_TAG.match(source, start)
    opening = tag.group()[:-1]
    insertion = start + len(opening.rstrip())
    multiline_attribute = re.search(rb"(\r?\n[ \t]*)[\w:-]+\s*=", opening)
    separator = multiline_attribute[1] if multiline_attribute else b" "
    added = b"".join(separator + attribute for attribute in attributes)
    return insertion, insertion, added


def convert_xml(source):
    parser = expat.ParserCreate()
    edits = []
    parents = []
    parent_styles = defaultdict(list)

    def convert_style_prop(start, attributes, parent):
        tag = START_TAG.match(source, start)
        subject = attributes.get("subject", "")
        prop = attributes.get("prop", "")
        selector = attributes.get("selector")
        selectors = [] if selector is None else [part.strip() for part in selector.split("|")]
        required = {"subject", "prop"}
        if (
            not tag
            or not tag.group().endswith(b"/>")
            or not parent
            or not required <= attributes.keys() <= required | {"selector"}
            or not IDENTIFIER.fullmatch(subject)
            or not IDENTIFIER.fullmatch(prop)
            or any(not IDENTIFIER.fullmatch(part) for part in selectors)
        ):
            raise ValueError(f"line {parser.CurrentLineNumber}: unsupported bind_style_prop")

        parent_start, parent_attributes = parent
        key = "-".join([f"style_{prop}", *selectors])
        if key in parent_attributes:
            raise ValueError(f"line {parser.CurrentLineNumber}: parent already has {key}")
        parent_attributes[key] = subject
        parent_styles[parent_start].append(f'{key}="{{{subject}}}"'.encode("ascii"))

        end = tag.end()
        line_start = source.rfind(b"\n", 0, start) + 1
        line_end = LINE_END.match(source, end)
        if line_end and not source[line_start:start].strip():
            start, end = line_start, line_end.end()
        edits.append((start, end, b""))

    def start_element(name, attributes):
        start = parser.CurrentByteIndex
        parent = parents[-1] if parents else None
        parents.append((start, attributes))

        if name == "bind_style_prop":
            convert_style_prop(start, attributes, parent)
            return
        if name != "bind_style":
            return

        tag = START_TAG.match(source, start)
        subject = attributes.get("subject", "")
        ref_value = attributes.get("ref_value", "")
        required = {"name", "subject", "ref_value"}
        if (
            not tag
            or not tag.group().endswith(b"/>")
            or not required <= attributes.keys() <= required | {"selector"}
            or not IDENTIFIER.fullmatch(subject)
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

    def end_element(_name):
        parents.pop()

    # Expat identifies actual elements and byte offsets without reformatting the XML.
    parser.StartElementHandler = start_element
    parser.EndElementHandler = end_element
    parser.Parse(source, True)
    count = len(edits)
    for start, attributes in parent_styles.items():
        edits.append(parent_style_edit(source, start, attributes))
    pieces = []
    previous_end = 0
    for start, end, replacement in sorted(edits):
        pieces.extend((source[previous_end:start], replacement))
        previous_end = end
    pieces.append(source[previous_end:])
    return b"".join(pieces), count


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
