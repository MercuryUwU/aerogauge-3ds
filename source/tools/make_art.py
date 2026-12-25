# make_art.py <cover.png> <machine frame> <same frame without the machine> <title frame> <out dir>
# The HOME Menu icon (the box cover) and banner (the game's logo over its Interceptor).
import sys
import numpy as np
from PIL import Image, ImageEnhance, ImageFilter
from scipy import ndimage as nd
cover, car, empty, title, out = sys.argv[1:]

c = Image.open(cover).convert('RGB')
icon = c.crop((22, 0, 392, 370)).resize((48, 48), Image.LANCZOS)
icon = icon.filter(ImageFilter.UnsharpMask(0.6, 70, 0))
icon = ImageEnhance.Color(ImageEnhance.Brightness(icon).enhance(1.12)).enhance(1.25)
icon.save(out + '/icon.png')

def biggest(m):
    l, n = nd.label(m)
    return l == 1 + np.argmax(nd.sum(m, l, range(1, n + 1)))

a = np.asarray(Image.open(car).convert('RGB')).astype(int)
b = np.asarray(Image.open(empty).convert('RGB')).astype(int)
m = np.abs(a - b).sum(2) > 24
m = nd.binary_fill_holes(biggest(nd.binary_closing(m, iterations=3)))
alpha = nd.gaussian_filter(m.astype(float), 0.8)
machine = Image.fromarray(np.dstack([a, np.clip(alpha * 2 - 1, 0, 1) * 255]).astype(np.uint8), 'RGBA')
machine = machine.crop(machine.getbbox())

t = np.asarray(Image.open(title).convert('RGB')).astype(int)[118:304, 100:620]
fill = ((t[:, :, 1] > 95) & (t[:, :, 1] > 0.62 * t[:, :, 2]) & (t[:, :, 2] > 120)) | ((t[:, :, 0] > 45) & (t[:, :, 2] > 75))        # the letters: cyan to purple
fill = nd.binary_opening(fill)
l, n = nd.label(nd.binary_dilation(fill, iterations=5))
fill &= l == 1 + np.argmax(nd.sum(fill, l, range(1, n + 1)))
rim = nd.distance_transform_edt(~fill)
body = nd.binary_fill_holes(rim <= 6)
edge = nd.distance_transform_edt(~body)
rgb = np.where(body[:, :, None], np.where((rim <= 1.5)[:, :, None], t, np.array([4, 6, 24])), np.array([235, 245, 255]))
red = (t[:, :, 0] > 120) & (t[:, :, 2] < 90) & body     # the dot in the R
rgb = np.where(red[:, :, None], t, rgb)
logo = Image.fromarray(np.dstack([rgb, np.clip(4 - edge, 0, 1) * 255]).astype(np.uint8), 'RGBA')
logo = logo.crop(logo.getbbox())

W, H = 1024, 512
art = Image.new('RGBA', (W, H))
def put(im, h, cx, y):
    w = round(im.width * h / im.height)
    art.alpha_composite(im.resize((w, h), Image.LANCZOS), (cx - w // 2, y))
put(machine, 372, 730, 134)
put(logo, 270, 400, 8)
art = art.resize((256, 128), Image.LANCZOS)
art.save(out + '/banner.png')
