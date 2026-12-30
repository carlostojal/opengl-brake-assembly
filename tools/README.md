# Disk normal map

`code/source/assets/textures/disk_normal.png` is a 2048×2048 RGB tangent-space normal map baked in Blender 5.3 from the `BrakeDisk` object's existing `BrushedSteel` material in `a4/assets/brake.blend` (in the parent workspace). It uses OpenGL +X/+Y/+Z, Non-Color data and a 16-pixel bake margin. Both disk faces and the remaining UV islands use the existing mesh UVs; no mesh re-export is required.

The original Wave Texture → Bump nodes remain disconnected in the Blender material for rebaking. The active normal path is Image Texture → Normal Map → Principled BSDF. The image is packed into the saved blend and also exported as the PNG consumed by `BrakeDiskMaterial`. The application uses the same normal-map shader path as the caliper; the former procedural disk GLSL branch has been removed. The baked appearance follows the Blender material's settings, rather than the old GLSL groove frequency/depth.

To regenerate from this repository root:

```sh
/Applications/Blender.app/Contents/MacOS/Blender -b ../a4/assets/brake.blend --python tools/bake_disk_normal.py
cmake --build build
```

The script exports the PNG and installs its nodes in the current Blender session; it does not save the blend automatically. Save the project in Blender after running it interactively if you want to retain further changes. `a4/assets/brake-before-disk-normal.blend` preserves the open project's state before this change.
