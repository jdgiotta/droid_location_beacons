from PIL import Image

# Transparent background, 10x10 canvas
img = Image.new("RGBA", (10, 10), (0, 0, 0, 0))
px = img.load()

# Palette
OUTLINE = (30, 30, 35, 255)
BODY    = (210, 213, 218, 255)   # light silver
SHADE   = (150, 155, 162, 255)   # shadow side
DOT     = (25, 25, 30, 255)      # photoreceptor
RIM     = (90, 95, 102, 255)     # base rim/collar

# 0=empty 1=outline 2=body 3=shade 4=dot 5=rim
grid = [
    "0000110000",
    "0001221000",
    "0012222100",
    "0122222210",
    "1222222221",
    "1223242221",
    "1222222221",
    "1222222221",
    "0155555510",
    "0055555500",
]

colors = {
    "0": None,
    "1": OUTLINE,
    "2": BODY,
    "3": SHADE,
    "4": DOT,
    "5": RIM,
}

for y, row in enumerate(grid):
    for x, c in enumerate(row):
        col = colors[c]
        if col:
            px[x, y] = col

img.save("images/droid_beacon_10px.png")
print("saved", img.size)