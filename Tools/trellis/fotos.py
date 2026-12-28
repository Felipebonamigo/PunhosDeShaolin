# blender -b --factory-startup -P fotos.py -- a.ply b.ply ... : cada modelo de quatro lados, em <modelo>_N.png
import bpy, sys, math
from mathutils import Vector
import os
arqs = [os.path.abspath(x) for x in sys.argv[sys.argv.index('--') + 1:]]
c = bpy.context.scene
for o in list(bpy.data.objects): bpy.data.objects.remove(o)
c.render.engine = 'BLENDER_EEVEE'
c.render.resolution_x = c.render.resolution_y = 700
c.view_settings.view_transform = 'Standard'
w = bpy.data.worlds.new('m'); c.world = w; w.use_nodes = True
w.node_tree.nodes['Background'].inputs[0].default_value = (.55, .57, .6, 1); w.node_tree.nodes['Background'].inputs[1].default_value = .7
for rot, f in (((.7, .2, .6), 3), ((.9, -.3, 3.6), 1.5)):
    l = bpy.data.objects.new('sol', bpy.data.lights.new('sol', 'SUN')); l.data.energy = f; l.rotation_euler = rot; c.collection.objects.link(l)
m = bpy.data.materials.new('cor'); m.use_nodes = True
a = m.node_tree.nodes.new('ShaderNodeVertexColor'); b = m.node_tree.nodes['Principled BSDF']; b.inputs['Roughness'].default_value = .8
cam = bpy.data.objects.new('cam', bpy.data.cameras.new('cam')); c.collection.objects.link(cam); c.camera = cam; cam.data.type = 'ORTHO'; cam.data.ortho_scale = 1.15
for arq in arqs:
    bpy.ops.wm.ply_import(filepath=arq); o = bpy.context.object
    a.layer_name = o.data.color_attributes[0].name; m.node_tree.links.new(a.outputs[0], b.inputs['Base Color'])
    o.data.materials.clear(); o.data.materials.append(m); o.data.polygons.foreach_set('use_smooth', [True] * len(o.data.polygons))
    print('MEDIDA', arq, tuple(round(x, 3) for x in o.dimensions))
    for i, (az, el) in enumerate(((0, 8), (90, 8), (180, 8), (270, 8), (35, 25))):
        d = Vector((math.cos(math.radians(az)) * math.cos(math.radians(el)), math.sin(math.radians(az)) * math.cos(math.radians(el)), math.sin(math.radians(el))))
        cam.location = d * 4; cam.rotation_euler = d.to_track_quat('Z', 'Y').to_euler()
        c.render.filepath = f'{arq[:-4]}_foto{i}.png'; bpy.ops.render.render(write_still=True)
    bpy.data.objects.remove(o)
