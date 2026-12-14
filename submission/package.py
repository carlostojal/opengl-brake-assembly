"""Stage the A5 archives without including development-only files."""
import argparse
import shutil
import tempfile
import zipfile
from pathlib import Path
from xml.sax.saxutils import escape

from reportlab.lib import colors
from reportlab.lib.pagesizes import A4
from reportlab.lib.styles import getSampleStyleSheet, ParagraphStyle
from reportlab.platypus import SimpleDocTemplate, Paragraph, Spacer

ROOT = Path(__file__).resolve().parents[1]
DOCS = ROOT / "submission"

def pdf(src, dest):
    styles = getSampleStyleSheet()
    styles.add(ParagraphStyle(name="ManualBody", parent=styles["BodyText"],
        fontSize=11, leading=15, spaceAfter=8, textColor=colors.HexColor("#253347")))
    story = []
    for line in src.read_text(encoding="utf-8").splitlines():
        if line.startswith("# "):
            story.append(Paragraph(escape(line[2:]), styles["Title"]))
        elif line.startswith("## "):
            story.append(Paragraph(escape(line[3:]), styles["Heading2"]))
        elif line.startswith("- "):
            story.append(Paragraph(escape(line[2:]), styles["ManualBody"], bulletText="•"))
        elif line.strip():
            story.append(Paragraph(escape(line), styles["ManualBody"]))
        else:
            story.append(Spacer(1, 4))
    dest.parent.mkdir(parents=True, exist_ok=True)
    SimpleDocTemplate(str(dest), pagesize=A4, leftMargin=48, rightMargin=48,
        topMargin=46, bottomMargin=46).build(story)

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
        for directory in ("src", "assets"):
            shutil.copytree(ROOT / directory, src / directory)
        shutil.copy2(ROOT / "CMakeLists.txt", src)
        shutil.copy2(DOCS / "build.md", src)
        pdf(DOCS / "user.md", a / "media/user.pdf")
        archive(a, output / "A5A-project-code.zip")
        pdf(DOCS / "references-draft.md", output / "references-draft.pdf")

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
            shutil.copy2(DOCS / "install.md", release)
            archive(b, output / "A5B-project-release.zip")

        if args.final_media:
            d = stage / "d"
            media = d / "media"
            media.mkdir(parents=True)
            for name in ("demo.mp4", "references.pdf", "ai_declaration.pdf"):
                shutil.copy2(DOCS / "final-media" / name, media / name)
            archive(d, output / "A5D-demo-and-references.zip")

if __name__ == "__main__":
    main()
