# A5C video report slideshow

The slideshow uses the standard Beamer Madrid theme. Build from this directory:

```sh
tectonic slideshow.tex
```

The screenshots in `docs/screenshots/` show Engineering and Realistic modes, both light directions, an unscrewed bolt and a disk-groove close-up. The stills were refreshed after switching the disk to a baked normal map. The README GIF predates that material change. These illustrations complement the live demonstrations required by A5C; the final video is recorded separately.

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

Target duration: **18 minutes 20 seconds including all live demos and the opening montage**. This leaves one minute and 40 seconds below the 20-minute limit for transitions and narration. The texture-filtering slide (45 seconds) and its 5-second addition to the surface-detail demo increase the previous 17:30 plan by 50 seconds.

| Section | Total budget | Included footage |
| --- | --- | --- |
| Introduction | 1:00 | 0:10 opening montage |
| Scenegraph | 2:30 | 0:25 live demo |
| Illumination | 3:30 | 0:40 mode/light comparison + 0:15 silhouette orbit |
| Mouse interaction and animations | 4:00 | 1:05 live demo |
| Normal mapping for surface details | 4:50 | 0:25 caliper close-up + 0:30 disk close-up + 0:05 distant disk rotation |
| Post-mortem and conclusion | 2:30 | No additional live demo |
| **Total** | **18:20** | **3:25 live demos + 0:10 montage, already included** |

Standard Beamer blocks titled `Live demo` in the PDF mark the moments to switch to the application. The opening montage is described only in the recording guide and source annotations, without an on-slide cue. Detailed narration and actions are in the corresponding LaTeX `\note{...}` entries. Consecutive explanation slides share one demo at the end of their topic; avoid repeating the same footage after every code slide.

### Demo sequence

| Slide | Cue | Actions and result to show |
| --- | --- | --- |
| 3 — Project overview (notes only) | Montage, 10 s | Show recorded highlights of rotation, braking, bolt movement and surface detail. |
| 7 — World transform and node callbacks | Live, 25 s | In mode `2`, scroll gently over the disk. Show the hub, disk and bolts rotating together while the caliper stays fixed, then brake. Leave bolt clicks and animations for slides 14–15. |
| 9 — Core shader excerpts | Live, 40 s | Press `1`, toggle `L` off/on; press `2` and repeat. In mode `2`, toggle `K` twice while keeping the camera still. Compare the models and restore lighting and the default light. |
| 10 — Gooch silhouettes | Live, 15 s | After explaining the angular test, press `1` and orbit with right-drag to show the black silhouette changing with the view. |
| 15 — Physical interaction rules | Live, 65 s | Scroll over the disk to spin; hold the caliper to brake and release. Toggle a bolt out and back, letting its animation continue after the click. Right-drag to orbit and scroll over the background to zoom. |
| 18 — Normal mapping: texture filtering (notes only) | Explanation, 45 s | Compare the same native crop of a tilted disk with GL_LINEAR and with GL_LINEAR_MIPMAP_LINEAR. Explain texture upload, mipmap generation and sampler binding. Do not switch to the application here. |
| 19 — Surface detail on the caliper and disk | Live, 60 s | Only the application is shown (`normalFromMap()` is on slide 17). In mode `2` with the disk stopped, inspect the caliper casting detail, then the disk machining marks. For each close-up, toggle `K` twice and orbit slightly to show the detail in the highlights. Then zoom out and rotate the disk at a distance to show there is no shimmer, and brake. |

Start with lighting enabled. Return it to the enabled state after each `L` comparison. Stop the disk before the surface-detail close-ups. Scroll over the **background** to zoom: scrolling over the disk changes its rotation instead.

The manipulation section has four slides: goal and problem (40 s), picking (55 s), callbacks and per-frame animation updates (55 s), and conceptual physical rules (25 s), followed by its 65-second demo. Physics specifications and equations are omitted. For a bolt click, follow `Application::mouseButtonCallback()` → `pickObject()` → the selected node’s `onClick` → its stored lambda → `BoltAnimation::toggle()`. Each lambda captures the ID of its own bolt, so the selected callback changes the matching animation. Input callbacks change animation state. `SceneObject::onUpdate` is a stored per-frame callback, bound by `BrakeAssemblyScene` to the corresponding animation method. `Scene::updateNode()` invokes that callback, which calls `BoltAnimation::update(elapsed)` to advance motion and apply transforms before rendering.

The illumination section focuses on why the models suit the project, rather than reteaching course material. The equations include material RGB coefficients, ambient illumination, light color/intensity and specular highlights. Gooch also shows the cool/warm material colors and their blend. Shader excerpts copy the implemented code, omitting lines where noted. Speaker notes distinguish any omitted guards from the live shader code.

The surface-detail challenge is **Normal mapping for surface details**. Both the caliper and disk use tangent-space normal maps baked in Blender. The source bump materials define casting marks and circular machining marks. At runtime, both materials bind their PNG and use the same `normalFromMap()` shader function. The disk no longer evaluates a height function or analytic slope in GLSL. Slides 16–19 follow problem, technique, texture filtering and results. Slide 16 introduces both surfaces and their common goal. Slide 17 explains the tangent-to-world conversion once with an excerpt of `normalFromMap()` (texture sample, RGB decoding and TBN conversion), a diagram and equation, without an application switch. Slide 18 (45 seconds) compares 1:1 crops of two native 2560×1440 engine frames with the same tilted camera: GL_LINEAR versus GL_LINEAR_MIPMAP_LINEAR. It shows the texture upload and mipmap generation from Texture.cpp, the sampler from BrakeDiskMaterial.hpp and sampler binding from Material.cpp. Slide 19 shows both close-ups side by side and hosts one combined live demonstration; it does not repeat the texture-authoring workflow.

## A5C readiness review

Checked against Assignment A5, pages 2--4. The slide content covers the requested report structure; final compliance also depends on the recorded narration, footage, timing and export.

| Requirement | Where it is covered |
| --- | --- |
| Title, author, student number, degree and email | Slide 1, with the official Técnico logo |
| Project concept, overview and approximately ten-second montage | Slide 3 and its recording notes; insert actual application footage |
| Generic scenegraph design, transform composition, diagrams, key code and demonstration | Slides 5--7 |
| Illumination choices, core equations, shader excerpts and lighting variations | Slides 8--10: compact core equations, Blinn--Phong and Gooch excerpts, silhouette test and live mode/light/orbit demonstrations |
| Selected challenges: objective, problem, solution rationale, important code and in-engine result | Slides 12--19 and the corresponding notes and live demos |
| Technical and project-management reflection, lessons and outro | Slides 21--22 and their notes |
| Clear section transitions | Separator slides: Introduction on slide 2; Mandatory Challenges on slide 4; Selected Challenges on slide 11; Post-mortem on slide 20. Announce each transition verbally |
| Brief verbal source attribution | Notes for Blinn--Phong, Gooch and the course mapping material; complete references remain in the separate reference document |

Before recording, rehearse the complete sequence with the application and time it: 18 minutes 20 seconds is a plan, not a measured runtime. Show the original interactive application during the live demonstrations, including picking and mouse controls. Use your own narration and appear on camera; AI-generated voices or avatars are not permitted. Include the opening montage and keep the complete report under 20 minutes.

Export the video report as MP4, H.264, 720p30, AAC stereo; recommended bitrates are 4 Mbps video and 128 kbps audio. The report is distinct from the separate 1080p30 `demo.mp4`. Submit the report to Google Drive as `<istID>.mp4`, with sharing set to anyone at Técnico with the link.

### Compliance recheck against the submitted proposal

The original proposal selects Gooch with silhouettes (2 credits), Blinn--Phong (1), normal mapping (3), and mouse manipulation (2), plus the mandatory generic scenegraph. All four selected techniques have corresponding implementations. Procedural noise is not one of the proposed challenges. Both the caliper and disk now use loaded normal maps.

The disk mesh is drilled and ventilated: twenty-four radial channels run through the middle 4 mm of its 12 mm thickness, between two braking plates joined by radial webs (see `docs/authoring/README.md`). This matches the proposal's “ventilated and drilled” description as geometry only; there is no thermal or airflow simulation. The other proposed geometry, materials, projection modes, orbit camera and mouse actions have corresponding code and assets.

For the video report, explain the `normalFromMap()` excerpt on slide 17, since A5 requests important code for each selected challenge. The slide 19 live demonstration shows only the application and no code. Explain the TBN coordinate-space difficulty orally; the removed “Difficult parts” bullet is not required as a label. The intro montage, source attribution, personal narration/camera presence, actual engine footage, duration and video export must still be checked in the final recording. This review does not certify the Windows release or submission archive.
