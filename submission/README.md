# A5 submission

The branch now follows the A5 layout directly. CI builds the Windows executable and assembles the A5A and A5B ZIPs. The release executable is an Actions artifact, not tracked in Git. The source archive includes code/source and media/user.pdf; the release archive includes code/release and install.md. The A5D archive requires media/demo.mp4, media/references.pdf and media/ai_declaration.pdf. Review the declaration, including any official course template, and complete the references before submission. The video report link is submitted separately to Fénix.

To regenerate PDF documents locally use ReportLab and the pdf() helper in package.py with the corresponding Markdown sources. To package run `python submission/package.py --output dist --release-dir build/Release`. The `--final-media` flag additionally packages A5D and fails if a required file is absent. Test the Windows application on actual supported hardware.
