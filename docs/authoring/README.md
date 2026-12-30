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
- Runtime disk mesh: 20,619 imported vertices and 36,180 indices, versus 15,704 vertices and 25,800 indices before this experiment.

`ventilation-validation.json` records the geometry/UV checks and texture checksum. `ventilation-preview.png` is a side view captured from the running project.

To test interactively, run `code/release/brake_assembly` with `code/release` as the working directory. Select mode 2, orbit towards the edge and inspect the ventilation openings. K switches light direction. The standard mouse interactions remain available.

## Fine machining finish

`disk-normal-source.blend` contains the original unventilated mesh with the source material used to bake the new normal map. Its nodes combine circular machining at approximately 0.71 mm spacing and 8 micrometres peak-to-valley, a slow radial phase variation, very shallow wider wear bands, and fine metal grain. The material is masked to the braking faces. These are artistic surface settings, not measured manufacturing data.

`disk-ventilated.blend` packs the same new image for preview. The new channel walls were remapped into a neutral part of the new texture, without changing the UVs of the braking faces. No fragment shader or material-lighting parameter changed. Texture storage and sampling bandwidth increase because the map is 4096×4096 rather than 2048×2048.

`disk-finish-preview.png` shows the new finish in the application's Realistic mode under oblique light. Both modes and both light directions were rendered successfully after the texture change.
