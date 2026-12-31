# Ventilated disk experiment

Branch: `test/disk-ventilation`. This experiment changes only the disk mesh; the application and existing normal-map texture are reused.

`disk-ventilated.blend` contains the editable disk and its packed normal-map image. It was made from `a4/assets/brake.blend` in Blender 5.3. The original authoring files were left untouched. The exported runtime mesh is `code/source/assets/meshes/disk.obj`.

The disk keeps its 300 mm diameter, 12 mm thickness and existing drilled holes. Twenty-four radial channels are cut through the middle 4 mm of its thickness, leaving two 4 mm braking plates and radial supporting webs. Channels begin at radius 45 mm and open at the outer edge. This is a geometric ventilation model, not a thermal or airflow simulation; the application's existing approximate disk inertia is unchanged.

The original UV coordinates on both braking faces were checked before and after the Boolean operation: all 1,412 sampled position/UV pairs were preserved. The first ventilation experiment reused the original image. The subsequent surface-finish experiment replaces it with a new 4096×4096 Blender-baked normal map; the face UV layout remains unchanged. New channel walls use nondegenerate UVs within a neutral region of that image, so they do not inherit machining grooves. The image is packed into the Blender file for portability.

Validation:

- No non-manifold edges in the modified Blender mesh.
- Radial ray checks confirm 24 open channels and 24 supporting webs.
- Export is a single mesh with the material layout expected by Assimp.
- Release build succeeds.
- The actual application loads the modified mesh and renders both lighting modes and both light directions without OpenGL errors.
- Runtime disk mesh: 20,631 imported vertices and 36,180 indices, versus 15,704 vertices and 25,800 indices before this experiment.

`ventilation-validation.json` records the geometry/UV checks and texture checksum. `ventilation-preview.png` is a side view captured from the running project.

To test interactively, run `code/release/brake_assembly` with `code/release` as the working directory. Select mode 2, orbit towards the edge and inspect the ventilation openings. K switches light direction. The standard mouse interactions remain available.

## Reference-based surface finish

`disk-normal-source.blend` contains the unventilated mesh and editable source material used to bake the 4096×4096 tangent-space normal map. The material uses irregular one-dimensional radial noise for uneven concentric striations, eighteen sparse shallow circular scores of different widths and depths, slow variation of track intensity around the circumference, and fine nondirectional grain. The earlier uniform cosine pattern has been removed. The detail is masked to the braking faces.

### Anti-aliased re-bake (current `disk_normal.png`)

An earlier bake set the radial striation W-scale to 1900 and fine grain to 5200. At 4096² those rings landed near ~3.5–4.6 texels per period, so the Cartesian bake encoded a baked-in 90° cross and wavy beat pattern that mipmapping could not remove at close-up magnification.

The current map is re-baked from the same node graph with wider, deeper tracks so circular machining marks stay clearly visible without Nyquist beats:

| Parameter | Previous | Current |
| --- | ---: | ---: |
| Radial W scale (`MULTIPLY.002`) | 1900 | 850 |
| Fine nondirectional grain scale | 5200 | 600 |
| Wear-track amplitude (`MULTIPLY.003`) | 2.4e-5 | 9.0e-5 |
| Broad contact amplitude (`MULTIPLY.005`) | 3.0e-6 | 8.0e-6 |
| Bump strength | 1.0 | 1.4 |
| Bump filter width | default | 1.25 |

Bake procedure: Cycles tangent-space normals at 8192² (4 samples, CPU), Lanczos downsample to 4096² in linear normal space, renormalize \(\vec{n}/\|\vec{n}\|\), encode to 8-bit PNG as `code/source/assets/textures/disk_normal.png`, and pack the same image into `disk-ventilated.blend`. After encode, rows 0–2047 (UV \(v > 0.5\): rim, drilled-hole walls, ventilation channel walls) are forced to the flat tangent normal \((128,128,255)\) so non-braking UVs stay perfectly neutral; only the lower half keeps the braking-face bake. Runtime sampling still uses `glGenerateMipmap` with `GL_LINEAR_MIPMAP_LINEAR` for minification.

Visual references inspected:

- Brembo, *The Brembo Guide to Brake Disc Assembly and Maintenance*: photographs of new drilled disks on printed pages 6–7 and close-ups of circular scoring on printed page 24. The scoring examples show damage and were used to understand the direction and irregular distribution of tracks; the generated finish intentionally uses much shallower marks. https://www.bremboparts.com/en/media/page/documents/8b6fd884-e07b-4e99-96b2-16c493862e44
- Bendix, *Disc/Drum Machining & Cleaning*: guidance to minimize cutting grooves and produce a smooth nondirectional finish. https://www.bendix.com.au/faqs/disc-drum-machining-cleaning

This is an original material inspired by visual references, not a scan of a photographed rotor or a measured surface reconstruction. No external photograph is embedded in the texture. Rust, deposits, color changes and roughness differences visible in photographs are not represented by this normal-only map.

`disk-ventilated.blend` packs the same image. The channel walls were remapped into a neutral part of the new texture, without changing the UVs of the braking faces. No fragment shader or material-lighting parameter changed. Texture storage and sampling bandwidth increase relative to the original 2048×2048 texture.

`disk-finish-preview.png` shows the new finish in the application's Realistic mode under oblique light. Both modes and both light directions were rendered successfully after the texture change. Runtime mesh after this UV remap: 20,631 imported vertices and 36,180 indices.
