# Ventilated disk experiment

Branch: `test/disk-ventilation`. This experiment changes only the disk mesh; the application and existing normal-map texture are reused.

`disk-ventilated.blend` contains the editable disk and its packed normal-map image. It was made from `a4/assets/brake.blend` in Blender 5.3. The original authoring files were left untouched. The exported runtime mesh is `code/source/assets/meshes/disk.obj`.

The disk keeps its 300 mm diameter, 12 mm thickness and existing drilled holes. Twenty-four radial channels are cut through the middle 4 mm of its thickness, leaving two 4 mm braking plates and radial supporting webs. Channels begin at radius 45 mm and open at the outer edge. This is a geometric ventilation model, not a thermal or airflow simulation; the application's existing approximate disk inertia is unchanged.

The original UV coordinates on both braking faces were checked before and after the Boolean operation: all 1,412 sampled position/UV pairs were preserved. `disk_normal.png` is byte-for-byte unchanged. New channel walls use nondegenerate UVs within a neutral region of that image, so they do not inherit machining grooves. The image is packed into the Blender file for portability.

Validation:

- No non-manifold edges in the modified Blender mesh.
- Radial ray checks confirm 24 open channels and 24 supporting webs.
- Export is a single mesh with the material layout expected by Assimp.
- Release build succeeds.
- The actual application loads the modified mesh and renders both lighting modes and both light directions without OpenGL errors.
- Runtime disk mesh: 20,629 imported vertices and 36,180 indices, versus 15,704 vertices and 25,800 indices before this experiment.

`ventilation-validation.json` records the geometry/UV checks and texture checksum. `ventilation-preview.png` is a side view captured from the running project.

To test interactively, run `code/release/brake_assembly` with `code/release` as the working directory. Select mode 2, orbit towards the edge and inspect the ventilation openings. K switches light direction. The standard mouse interactions remain available.
