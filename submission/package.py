"""Stage the A5 archives without including development-only files."""
import argparse
import shutil
import tempfile
import zipfile
from pathlib import Path

ROOT = Path(__file__).resolve().parents[1]
DOCS = ROOT / "media"
SOURCE = ROOT / "code/source"

def archive(folder, target):
    with zipfile.ZipFile(target, "w", zipfile.ZIP_DEFLATED) as z:
        for path in sorted(folder.rglob("*")):
            if path.is_file():
                z.write(path, path.relative_to(folder).as_posix())

def main():
    parser = argparse.ArgumentParser()
    parser.add_argument("--output", type=Path, default=ROOT / "dist")
    parser.add_argument("--release-dir", type=Path)
    parser.add_argument("--final-media", action="store_true")
    args = parser.parse_args()
    output = args.output.resolve()
    output.mkdir(parents=True, exist_ok=True)
    with tempfile.TemporaryDirectory() as tmp:
        stage = Path(tmp)
        a = stage / "a"
        src = a / "code/source"
        src.mkdir(parents=True)
        shutil.copytree(SOURCE, src, dirs_exist_ok=True, ignore=shutil.ignore_patterns("build", "build-*", ".DS_Store", "__pycache__"))
        (a / "media").mkdir()
        shutil.copy2(DOCS / "user.pdf", a / "media/user.pdf")
        archive(a, output / "A5A-project-code.zip")
        shutil.copy2(DOCS / "references-draft.pdf", output / "references-draft.pdf")

        if args.release_dir:
            b = stage / "b"
            release = b / "code/release"
            release.mkdir(parents=True)
            built = args.release_dir.resolve()
            exe = built / "brake_assembly.exe"
            if not exe.is_file():
                raise SystemExit(f"Missing Windows executable: {exe}")
            shutil.copy2(exe, release)
            shutil.copytree(built / "assets", release / "assets")
            for dll in built.glob("*.dll"):
                shutil.copy2(dll, release)
            shutil.copy2(ROOT / "code/release/install.md", release)
            archive(b, output / "A5B-project-release.zip")

        if args.final_media:
            d = stage / "d"
            media = d / "media"
            media.mkdir(parents=True)
            for name in ("demo.mp4", "references.pdf", "ai_declaration.pdf"):
                shutil.copy2(DOCS / name, media / name)
            archive(d, output / "A5D-demo-and-references.zip")

if __name__ == "__main__":
    main()
