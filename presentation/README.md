# A5C video report slideshow

The slideshow uses the standard Beamer Madrid theme. Build from this directory:

```sh
tectonic slideshow.tex
```

The screenshots in `docs/screenshots/` were rendered from the current scene on 2026-12-28: Engineering and Realistic modes, both light directions, an unscrewed bolt and a disk-groove close-up. The README GIF also uses the current scene. These illustrations complement the live demonstrations required by A5C; the final video is recorded separately.

## Speaker notes

The Beamer source contains `\note{...}` entries for all 14 slides. They are hidden in the audience PDF. [speaker-notes.pdf](speaker-notes.pdf) exports those notes with a short speaking cue for each slide; [speaker-notes.tex](speaker-notes.tex) is the generated source. Keep the notes on a separate screen or printed and record only the slides, application and your camera. Detailed derivations and API arguments are reference material, not a script to read verbatim.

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

Target duration: **16 minutes including all live demos and the opening montage**. This leaves four minutes below the 20-minute limit for transitions and narration.

| Section | Total budget | Included footage |
| --- | --- | --- |
| Introduction | 1:00 | 0:10 opening montage |
| Scenegraph | 2:30 | 0:25 live demo |
| Illumination | 2:30 | 0:40 mode/light comparison + 0:15 silhouette orbit |
| Mouse interaction and animations | 2:40 | 0:40 live demo |
| Caliper normal mapping | 2:30 | 0:25 live close-up |
| Procedural disk surface | 2:50 | 0:35 live close-up |
| Post-mortem and conclusion | 2:00 | No additional live demo |
| **Total** | **16:00** | **3:00 live demos + 0:10 montage, already included** |

Standard Beamer blocks titled `Live demo` in the PDF mark the moments to switch to the application. The opening montage is described only in the recording guide and speaker notes, without an on-slide cue. Detailed narration and actions are in the corresponding LaTeX `\note{...}` entries. Consecutive explanation slides share one demo at the end of their topic; avoid repeating the same footage after every code slide.

### Demo sequence

| Slide | Cue | Actions and result to show |
| --- | --- | --- |
| 2 — Project overview (notes only) | Montage, 10 s | Show recorded highlights of rotation, braking, bolt movement and surface detail. |
| 4 — Brake assembly hierarchy | Live, 25 s | In mode `2`, click one bolt and scroll gently over the disk. Show the hub, disk and bolts rotating together while the caliper stays fixed and the selected bolt also moves locally. Brake and return the bolt before continuing. |
| 5 — Two complementary rendering modes | Live, 40 s | Press `1`, toggle `L` off/on; press `2` and repeat. In mode `2`, toggle `K` twice while keeping the camera still. Compare the models and restore lighting and the default light. |
| 6 — Gooch silhouettes | Live, 15 s | After explaining the angular test, press `1` and orbit with right-drag to show the black silhouette changing with the view. |
| 9 — Physical interaction rules | Live, 40 s | Scroll over the disk to spin; hold the caliper to brake and release. Toggle a bolt out and back, letting its animation continue after the click. Right-drag to orbit and scroll over the background to zoom. |
| 10 — Caliper normal mapping | Live, 25 s | Press `2`, stop the disk and zoom over the background to frame the caliper. Toggle `K` twice and orbit slightly to show the small bumps in the highlights. |
| 12 — Procedural disk surface | Live, 35 s | Keep mode `2` and lighting on. Zoom over the background to frame the braking surface. Toggle `K` twice and orbit slowly; identify circular grooves, constant depth and irregular radial spacing. |

Start with lighting enabled. Return it to the enabled state after each `L` comparison. Stop the disk before the surface-detail close-ups. Scroll over the **background** to zoom: scrolling over the disk changes its rotation instead.

The manipulation section has three slides: picking (40 s), callbacks and per-frame animation updates (60 s), and conceptual physical rules (20 s), followed by its 40-second demo. Physics specifications and equations are omitted. For a bolt click, follow `Application::mouseButtonCallback()` → `pickObject()` → the selected node’s `onClick` → its stored lambda → `BoltAnimation::toggle()`. Each lambda captures the ID of its own bolt, so the selected callback changes the matching animation. Input callbacks change animation state. `SceneObject::onUpdate` is a stored per-frame callback, bound by `BrakeAssemblyScene` to the corresponding animation method. `Scene::updateNode()` invokes that callback, which calls `BoltAnimation::update(dt)` to advance motion and apply transforms before rendering.

The illumination section focuses on why the models suit the project, rather than reteaching course material. The core equations remain visible; implementation details are in the speaker notes. The notes also distinguish the actual shader code from the simplified snippets shown on slides.

## A5C readiness review

Checked against Assignment A5, pages 2--4. The slide content covers the requested report structure; final compliance also depends on the recorded narration, footage, timing and export.

| Requirement | Where it is covered |
| --- | --- |
| Title, author, student number, degree and email | Slide 1, with the official Técnico logo |
| Project concept, overview and approximately ten-second montage | Slide 2 and its recording notes; insert actual application footage |
| Generic scenegraph design, transform composition, diagrams and demonstration | Slides 3--4 |
| Illumination choices, core equations, shader excerpts and lighting variations | Slides 5--6: compact core equations, silhouette shader excerpt and live mode/light/orbit demonstrations |
| Selected challenges: objective, problem, solution rationale, important code and in-engine result | Slides 7--12 and the corresponding notes and live demos |
| Technical and project-management reflection, lessons and outro | Slides 13--14 and their notes |
| Clear section transitions | Introduction subtitle; Mandatory challenges on slide 3; Selected challenges on slide 7; Post-mortem on slide 13. Announce each transition verbally |
| Brief verbal source attribution | Notes for Blinn--Phong, Gooch and the course mapping material; complete references remain in the separate reference document |

Before recording, rehearse the complete sequence with the application and time it: 16 minutes is a plan, not a measured runtime. Show the original interactive application during the live demonstrations, including picking and mouse controls. Use your own narration and appear on camera; AI-generated voices or avatars are not permitted. Include the opening montage and keep the complete report under 20 minutes.

Export the video report as MP4, H.264, 720p30, AAC stereo; recommended bitrates are 4 Mbps video and 128 kbps audio. The report is distinct from the separate 1080p30 `demo.mp4`. Submit the report to Google Drive as `<istID>.mp4`, with sharing set to anyone at Técnico with the link.
