"""Review original C++ OBJ exports with the existing game-asset software rasterizer."""
from pathlib import Path
import argparse
import importlib.util
import os
import numpy as np
from PIL import Image, ImageDraw, ImageFont

# The software rasterizer (render_app_icon.py) lives in another project; point TOY_RENDERER at it.
if 'TOY_RENDERER' not in os.environ:
    raise SystemExit('set TOY_RENDERER to the path of render_app_icon.py (the software rasterizer)')
SOURCE = Path(os.environ['TOY_RENDERER'])
spec = importlib.util.spec_from_file_location('original_icon_renderer', SOURCE)
renderer = importlib.util.module_from_spec(spec)
spec.loader.exec_module(renderer)


def load(path):
    materials = {}
    for line in path.with_suffix('.mtl').read_text().splitlines():
        words = line.split()
        if words[:2] == ['#', 'toy_clamp']:
            current['clamp'] = tuple(bool(int(v)) for v in words[2:4])
        if not words or words[0] == '#':
            continue
        if words[0] == 'newmtl':
            current = materials.setdefault(words[1], {'Kd': [1, 1, 1]})
        elif words[0] in ('Kd', 'Ka', 'Ks'):
            current[words[0]] = list(map(float, words[1:]))
        elif words[0] == 'map_Kd':
            options = words[1:]
            if options[:2] == ['-clamp', 'on']:
                current['clamp'] = (True, True)
                options = options[2:]
            current['texture'] = np.asarray(Image.open(path.parent / ' '.join(options)).convert('RGBA'), np.float32) / 255
    positions, normals, uvs, faces = [], [], [], {}
    for line in path.read_text().splitlines():
        words = line.split()
        if not words:
            continue
        if words[0] == 'v':
            positions.append(list(map(float, words[1:])))
        elif words[0] == 'vn':
            normals.append(list(map(float, words[1:])))
        elif words[0] == 'vt':
            uvs.append([float(words[1]), 1-float(words[2])])
        elif words[0] == 'usemtl':
            current = words[1]
        elif words[0] == 'f':
            faces.setdefault(current, []).append([int(v.split('/')[0])-1 for v in words[1:]])
    points = np.asarray(positions, np.float32)
    center = (points.min(0) + points.max(0)) / 2
    radius = max(float(np.linalg.norm(points-center, axis=1).max()), 0.001)
    points = (points-center) / radius
    return [dict(positions=points, normals=np.asarray(normals, np.float32),
                 uvs=np.asarray(uvs, np.float32), triangles=np.asarray(triangles),
                 colours=np.tile(materials[name]['Kd'], (len(points), 1)).astype(np.float32),
                 texture=materials[name].get('texture'), clamp=materials[name].get('clamp', (False, False)), scale=2.0)
            for name, triangles in faces.items()]


def render(path, size=512, eye=(1.8, 1.2, 2.4), neutral=False, transparent=False):
    renderer.EYE, renderer.TARGET, renderer.FOV = eye, (0, 0, 0), 40
    renderer.AMBIENT = (0.55, 0.55, 0.55)
    renderer.KEY = ((-0.3, 1, 0.6), (0.6, 0.6, 0.6))
    renderer.RIM = ((0.8, 0.4, -0.4), (0, 0, 0))
    raster = renderer.Rasterizer(size)
    for part in load(path):
        if neutral:
            part['texture'] = None
            part['colours'][:] = (0.75, 0.78, 0.8)
        raster.draw(part)
    rgba = np.dstack((np.clip(raster.color, 0, 1), raster.alpha))
    image = Image.fromarray((rgba * 255).round().astype(np.uint8))
    if transparent:
        return image
    background = Image.new('RGBA', (size, size), '#17252E')
    background.alpha_composite(image)
    return background.convert('RGB')


def main():
    parser = argparse.ArgumentParser(description=__doc__)
    parser.add_argument('source', type=Path)
    parser.add_argument('output', type=Path)
    parser.add_argument('--sheet', action='store_true')
    args = parser.parse_args()
    if args.sheet:
        files = sorted(args.source.glob('*.obj'))
        size, columns = 144, 10
        result = Image.new('RGB', (size*columns, (size+20)*((len(files)+columns-1)//columns)), '#17252E')
        draw = ImageDraw.Draw(result)
        for i, path in enumerate(files):
            x, y = i % columns*size, i // columns*(size+20)
            result.paste(render(path, size), (x, y))
            draw.text((x+8, y+size), path.stem, fill='white')
    else:
        result = Image.new('RGB', (1536, 550), '#17252E')
        draw = ImageDraw.Draw(result)
        for i, (label, eye, neutral) in enumerate([
            ('Original textures / front', (1.8, 1.2, 2.4), False),
            ('Original textures / rear', (-1.8, 1.2, -2.4), False),
            ('Geometry / neutral material', (1.8, 1.2, 2.4), True),
        ]):
            result.paste(render(args.source, 512, eye, neutral), (512*i, 0))
            draw.text((512*i+20, 520), label, fill='white', font=ImageFont.truetype('C:/Windows/Fonts/segoeui.ttf', 18))
    result.save(args.output)
    print(args.output)


if __name__ == '__main__':
    main()
