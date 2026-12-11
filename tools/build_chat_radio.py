#!/usr/bin/env python3
"""Build the Tab5 ESP32-C6 chat firmware from the installed ESP-Hosted sources."""
import os
from pathlib import Path
import shutil
import subprocess
import sys


def main():
    root = Path(__file__).resolve().parents[1]
    hosted = root / "managed_components" / "espressif__esp_hosted"
    build_root = root / "build" / "chat-radio"
    project = build_root / "project"
    if not (hosted / "slave" / "main" / "CMakeLists.txt").is_file():
        sys.exit("Build Lumi5 first to download its ESP-Hosted dependency.")
    idf = Path(os.environ["IDF_PATH"]) / "tools" / "idf.py"

    shutil.copytree(hosted / "slave", project, dirs_exist_ok=True,
                    ignore=shutil.ignore_patterns("build", "managed_components", "sdkconfig",
                                                 "sdkconfig.old", "dependencies.lock"))
    shutil.copytree(hosted / "common", build_root / "common", dirs_exist_ok=True)
    for filename in ("chat_radio.c", "chat_wire.h"):
        shutil.copyfile(root / "radio" / filename, project / "main" / filename)
    cmake = project / "main" / "CMakeLists.txt"
    source = cmake.read_text()
    if source.count("\nregister_component()") != 1:
        sys.exit("The installed ESP-Hosted slave has an unexpected CMake layout.")
    cmake.write_text(source.replace("\nregister_component()",
                                   '\nlist(APPEND COMPONENT_SRCS "chat_radio.c")\nregister_component()'))
    manifest = project / "main" / "idf_component.yml"
    with manifest.open("a") as file:
        file.write('\n  espressif/esp-now: "2.5.4"\n')

    # Load feature choices last while retaining the ESP32-C6-specific defaults.
    defaults = project / "sdkconfig.defaults.esp32c6"
    with defaults.open("a") as file:
        file.write("\n" + (root / "radio" / "sdkconfig.chat").read_text())
    output = build_root / "build"
    subprocess.run([sys.executable, str(idf), "-C", str(project), "-B", str(output),
                    "-D", "IDF_TARGET=esp32c6", "build"], check=True)
    subprocess.run([sys.executable, str(idf), "-C", str(project), "-B", str(output),
                    "merge-bin"], check=True)
    print(f"ESP32-C6 full image: {output / 'merged-binary.bin'}")


if __name__ == "__main__":
    main()
