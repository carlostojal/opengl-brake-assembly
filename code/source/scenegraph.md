# Generic scenegraph

`Scene` owns the nodes and traverses the hierarchy. `SceneObject` keeps its local
transform, mesh, shader, material and optional callbacks. Rendering computes the
world matrix automatically and uploads the camera, light and material data.

## Callbacks

Each node exposes `onClick`, `onRelease`, `onScroll` and `onUpdate` as optional
`std::function` members. For example:

```cpp
caliper.onClick = [this]() { this->caliperDynamics_.engage(3000.0); };
caliper.onRelease = [this]() { this->caliperDynamics_.release(); };
disk.onScroll = [this](double offset) {
    this->diskAnimation_->applyAngularImpulse(offset * 0.05);
};
```

`Application` provides `pickObject` and sends left-button events to the picked node. It remembers the
pressed node, so releasing outside it still invokes its `onRelease`. A node with
an `onScroll` callback consumes vertical scrolling. `BrakeAssemblyApplication`
uses the base `dispatchScroll` helper and zooms the camera when it returns false.

`Application::displayCallback` calls `Scene::update` before rendering. The scene
invokes `onUpdate` once per node, in depth-first order, including nodes without
meshes. Callbacks must not change the hierarchy during that traversal. Captured
references must remain valid while the callbacks can be called.

## Textures and samplers

`Texture` uploads a single RGBA8 image from memory and owns the OpenGL texture.
It uses linear filtering by default, without mipmaps. `Sampler`
owns filtering and wrapping settings. Texture uploads assume the default OpenGL
pixel-unpack settings and no pixel-unpack buffer, and unbind the texture afterwards. Both use RAII and must be destroyed before
the OpenGL context closes. Materials share these resources with `shared_ptr`:

```cpp
auto texture = std::make_shared<graphics::Texture>(width, height, rgbaPixels);
auto sampler = std::make_shared<graphics::Sampler>();
material->setTexture({texture, sampler, "surfaceTexture", 0});
```

The shader must sample a `sampler2D` named `surfaceTexture`. Each association has
its own uniform name and texture unit; `setTexture` replaces the same uniform's
association. A null sampler uses the texture's own parameters.

`SceneObject::render` uploads material properties, calls `Material::bindTextures`
and draws the mesh. It then calls `Material::unbindTextures` to clear the texture
and sampler bindings on the units used by the material and activate texture unit 0.
Each draw binds its own resources; previous external bindings are not restored. Empty texture lists and the default material need no special
handling. Existing procedural shaders remain unchanged; no image loader or new
assets are required for in-memory textures. `Texture::load` also loads PNG files
using the stb submodule at `thirdparty/stb`. PNG rows are flipped vertically for
OpenGL, and normal maps are uploaded as linear RGBA8 data, without sRGB conversion.

In realistic mode, the caliper uses `caliper_normal.png` with its existing UVs.
Assimp calculates vertex tangents and bitangent handedness; the normal-map shader
builds a TBN basis in view space and transforms the sampled tangent-space normal
before applying Blinn-Phong lighting.

All realistic objects share `blinn-phong-vs.glsl` and `blinn-phong-fs.glsl`.
The generic `Material` supports mesh normals and normal maps. After common properties
are uploaded, `Shader::setMaterial` invokes the virtual `Material::configureShader`
extension, whose base implementation does nothing.

The application-specific materials live in `brake_assembly/materials`:

- `HubMaterial`: dark steel colors and lighting coefficients.
- `BoltMaterial`: polished steel colors and lighting coefficients, shared by all bolts.
- `CaliperMaterial`: red painted finish and its normal-map texture and sampler.
- `BrakeDiskMaterial`: machined cast iron; overrides `configureShader` to select the
  procedural mode and upload groove parameters when the shader supports them.

The generic material does not know about brake disks or machining parameters.
Every draw first uploads the common normal mode, so a procedural override cannot
leak into the next material. The disk path keeps its color modulation and broadened
unresolved highlights. Engineering and unlit shaders ignore unsupported effects.

## Stencil picking

The window requests an 8-bit stencil buffer. Each frame clears it to zero, meaning
background. During normal rendering, each drawable node sets its ID as the stencil
reference with `glStencilFunc(GL_ALWAYS, id, 0xFF)`. The operation
`glStencilOp(GL_KEEP, GL_KEEP, GL_REPLACE)` records that ID only for fragments that
pass the depth test, so the nearest visible object wins.

Input events are processed after drawing and before swapping buffers. Picking
converts window coordinates to framebuffer pixels, including Retina scaling, and
reads the back buffer's stencil with `glReadPixels`. The value is already the scene
node ID. No second rendering pass, picking shader or offscreen buffer is needed.
Drawable IDs must fit in the range 0 to 255; an overflow is reported explicitly.
