"""Stage the app-only release image and its metadata for hosting."""

import argparse
import hashlib
import json
from pathlib import Path
import shutil
from tempfile import NamedTemporaryFile


def export(image, output, version, build, notes, *,
           filename=None, manifest="metadata.json", include_sha256=False):
    output.mkdir(parents=True, exist_ok=True)
    filename = filename or image.name
    with NamedTemporaryFile(dir=output, delete=False) as staged_image:
        image_path = Path(staged_image.name)
        try:
            with image.open("rb") as source:
                shutil.copyfileobj(source, staged_image)
            size = staged_image.tell()
            staged_image.close()
            digest = hashlib.sha256(image_path.read_bytes()).hexdigest() if include_sha256 else None
            image_path.replace(output / filename)
        finally:
            image_path.unlink(missing_ok=True)

    metadata = {
        "file": filename,
        "size": size,
        "version": version,
        "build": build,
        "notes": notes,
    }
    if digest is not None:
        metadata["sha256"] = digest
    with NamedTemporaryFile(mode="w", encoding="utf-8", dir=output, delete=False) as staged_json:
        json_path = Path(staged_json.name)
        try:
            staged_json.write(json.dumps(metadata, indent=2, ensure_ascii=False) + "\n")
            staged_json.close()
            json_path.replace(output / manifest)
        finally:
            json_path.unlink(missing_ok=True)


if __name__ == "__main__":
    parser = argparse.ArgumentParser()
    parser.add_argument("image", type=Path)
    parser.add_argument("output", type=Path)
    parser.add_argument("version")
    parser.add_argument("build", type=int)
    parser.add_argument("notes")
    args = parser.parse_args()
    export(args.image, args.output, args.version, args.build, args.notes)
