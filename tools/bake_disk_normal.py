"""Run in Blender with brake.blend open, or with blender -b brake.blend --python this_file.
Bakes the existing BrushedSteel bump into an OpenGL (+Y) tangent normal map.
Keeps the source nodes disconnected so the map can be baked again.
"""
from pathlib import Path
import bpy

ROOT = Path(__file__).resolve().parents[1]
OUTPUT = ROOT / 'code/source/assets/textures/disk_normal.png'

def install(image):
    obj = bpy.data.objects['BrakeDisk']
    material = obj.active_material
    nodes, links = material.node_tree.nodes, material.node_tree.links
    tex = nodes.get('Disk Baked Normal') or nodes.new('ShaderNodeTexImage')
    tex.name = 'Disk Baked Normal'
    tex.label = 'Baked disk normal / Non-Color / OpenGL +Y'
    tex.image = image
    tex.image.colorspace_settings.name = 'Non-Color'
    tex.location = (-360, -280)
    normal = nodes.get('Disk Normal Map') or nodes.new('ShaderNodeNormalMap')
    normal.name = 'Disk Normal Map'
    normal.space = 'TANGENT'
    normal.uv_map = obj.data.uv_layers.active.name
    normal.inputs['Strength'].default_value = 1.0
    normal.location = (-40, -180)
    links.new(tex.outputs['Color'], normal.inputs['Color'])
    links.new(normal.outputs['Normal'], nodes.get('Principled BSDF').inputs['Normal'])
    for node in nodes:
        node.select = node == tex
    nodes.active = tex
    for selected in bpy.context.selected_objects:
        selected.select_set(False)
    obj.select_set(True)
    bpy.context.view_layer.objects.active = obj
    for screen in bpy.data.screens:
        for area in screen.areas:
            if area.type == 'IMAGE_EDITOR':
                area.spaces.active.image = image
    return obj

def bake():
    obj = bpy.data.objects['BrakeDisk']
    assert obj.data.uv_layers.active, 'Disk requires UVs'
    material = obj.active_material
    nodes, links = material.node_tree.nodes, material.node_tree.links
    # Always bake the original bump, never the previously baked texture.
    links.new(nodes['Bump'].outputs['Normal'], nodes['Principled BSDF'].inputs['Normal'])
    image = bpy.data.images.new('disk_normal', width=2048, height=2048, alpha=False)
    image.colorspace_settings.name = 'Non-Color'
    obj = install(image)
    links.new(nodes['Bump'].outputs['Normal'], nodes['Principled BSDF'].inputs['Normal'])
    scene = bpy.context.scene
    engine = scene.render.engine
    scene.render.engine = 'CYCLES'
    scene.cycles.device = 'CPU'
    scene.cycles.samples = 16
    scene.render.bake.use_selected_to_active = False
    scene.render.bake.normal_space = 'TANGENT'
    scene.render.bake.normal_r = 'POS_X'
    scene.render.bake.normal_g = 'POS_Y'
    scene.render.bake.normal_b = 'POS_Z'
    scene.render.bake.margin = 16
    scene.render.bake.use_clear = True
    bpy.ops.object.bake(type='NORMAL')
    OUTPUT.parent.mkdir(parents=True, exist_ok=True)
    image.filepath_raw = str(OUTPUT)
    image.file_format = 'PNG'
    image.save()
    install(image)
    scene.render.engine = engine
    print('DISK_NORMAL_SAVED', OUTPUT)

if __name__ == '__main__':
    bake()
