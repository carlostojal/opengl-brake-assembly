# A5 submission preparation

This branch leaves the graphics implementation untouched. The scripts assemble the required archive layout; the repository itself retains its development layout.

- A5A: code/source/ with build.md and media/user.pdf.
- A5B: code/release/ with executable, assets, install.md.
- A5C: submit the institutional Drive link separately (istID.mp4, 720p30, H.264, AAC stereo, <=20 min).
- A5D: media/demo.mp4 (1080p30, H.264, AAC stereo, <=30 s), media/references.pdf and media/ai_declaration.pdf.

Run `python -m pip install reportlab`, then `python submission/package.py --output dist --release-dir <directory containing brake_assembly.exe and assets>` from the repository root. Omit --release-dir to generate only A5A and the reference draft. A5D is generated only when all three final files exist in submission/final-media/ and --final-media is passed. The script does not check video duration/encoding or PDF contents; verify those before uploading. The official AI declaration must be completed by the author. Never submit the reference draft as final.

The Windows workflow, if enabled, produces downloadable A5A and A5B archive artifacts. A GitHub Release is not required by the assignment; upload the appropriate ZIP files to Fenix. Test the Windows executable on a real machine with a suitable graphics driver before submission. No grading or approval is implied.
