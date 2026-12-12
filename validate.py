"""Build and run the CIS 277 public dictionary checks from the repository root."""

import os
from pathlib import Path
import subprocess
import tempfile


def main():
    root = Path(__file__).resolve().parent
    compiler = os.environ.get("CXX", "g++")
    with tempfile.TemporaryDirectory(prefix="cis277-dictionary-check-") as directory:
        executable = Path(directory) / "public_tests.exe"
        sources = [str(root / "tests/public_tests.cpp"), str(root / "RoomDictionary.cpp")]
        if Path(compiler).stem.lower() == "cl":
            command = [compiler, "/nologo", "/std:c++latest", "/EHsc", "/W4",
                       f"/I{root}", f"/Fe:{executable}", *sources]
        else:
            command = [compiler, "-std=c++23", "-Wall", "-Wextra", "-pedantic",
                       "-I", str(root), *sources, "-o", str(executable)]
        try:
            subprocess.run(command, cwd=directory, check=True, timeout=60)
            subprocess.run([str(executable)], cwd=root, check=True, timeout=10)
        except FileNotFoundError:
            print(f"Compiler not found: {compiler}. Set CXX to a C++23 compiler.")
            return 1
        except subprocess.CalledProcessError as error:
            return error.returncode
        except subprocess.TimeoutExpired:
            print("Validation timed out. Check the bucket-search and deletion loops.")
            return 1
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
