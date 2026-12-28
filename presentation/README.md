# A5C video report slideshow

The slideshow uses the standard Beamer Madrid theme. Build from this directory:

```sh
latexmk -pdf slideshow.tex
```

The screenshots in `docs/screenshots/` were rendered from the current scene on 2026-12-28: Engineering and Realistic modes, both light directions, an unscrewed bolt and a disk-groove close-up. The README GIF also uses the current scene. These illustrations complement the live demonstrations required by A5C; the final video is recorded separately.

## Diagram sources

The UML class diagram and assembly hierarchy have editable Mermaid sources in `figures/*.mmd`. The PDFs included for offline TeX compilation are equivalent Graphviz renderings (the `.dot` sources are provided). If Mermaid CLI is available, regenerate the PDF figures directly from the Mermaid sources:

```sh
mmdc -i figures/scenegraph.mmd -o figures/scenegraph.pdf -f
mmdc -i figures/hierarchy.mmd -o figures/hierarchy.pdf -f
```

### UML class diagram

```mermaid
classDiagram
direction TB
class BrakeAssemblyScene
class Scene
class SceneObject
class Camera
class Light
class Mesh
class Shader
class Material
class Texture
class Sampler
Scene <|-- BrakeAssemblyScene
Scene "1" *-- "1..*" SceneObject
Scene "1" o-- "0..1" Camera
Scene "1" o-- "0..1" Light
SceneObject "0..1" -- "0..*" SceneObject : parent / children
SceneObject "0..*" o-- "0..1" Mesh
SceneObject "0..*" o-- "0..1" Shader
SceneObject "0..*" o-- "0..1" Material
Material "0..*" o-- "0..*" Texture
Material "0..*" o-- "0..*" Sampler
```

### Assembly hierarchy

```mermaid
flowchart TD
    Root[BrakeAssembly] --- Hub
    Root --- Caliper
    Hub --- Disk
    Hub --- Group[BoltGroup]
    Group --- B1[Bolt_001]
    Group --- B2[Bolt_002]
    Group --- B3[Bolt_003]
    Group --- B4[Bolt_004]
    Group --- B5[Bolt_005]
    classDef path fill:#e6edf9,stroke:#344e86,stroke-width:2px
    class Root,Hub,Group,B1 path
```

## Recording

Target duration: 19 minutes.

- Introduction: 1 min, including a ten-second montage.
- Mandatory Challenges: 6 min. Demonstrate hierarchical transformations, both shading models with and without lighting, and the light directions.
- Selected Challenges: 9:30 min. Demonstrate mouse interaction and object picking, explain the simplified mechanical models, show the caliper normal map and groove details with oblique light and zoom.
- Post-mortem: 2:30 min.

The brake slide uses a simplified hydraulic schematic based on ISO 1219-1 symbol conventions and a separate mechanical block for rotational inertia. It does not claim that the rotor block is an ISO 1219 symbol or that the simulation integrates piston travel or fluid dynamics. The imposed brake pressure and angular impulse are the modeled inputs.

Before submission, check the identification email and update the separate references and AI declaration as appropriate to the final video production. Diagram tools: Mermaid sources, Graphviz PDF exports, and TikZ.
