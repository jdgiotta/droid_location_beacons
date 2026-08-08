
from PIL import Image
 
# Transparent background, 10x10 canvas
img = Image.new("RGBA", (10, 10), (0, 0, 0, 0))
px = img.load()
 
WHITE = (255, 255, 255, 255)
BLACK = (0, 0, 0, 255)
 
# Full astromech body silhouette (not just the dome head)
# 0=empty(transparent) 1=white 2=black (lens, offset to suggest a turned dome)
grid = [
    "0011111100",  # rounded top of head
    "0111121110",
    "1111121111",  # head/shoulder line, corner notches = shoulder joints
    "1101111011",
    "1111111111",
    "0111111110",
    "0101111010",  # body vents (side dots)
    "0111111110",
    "0101111010",
    "1100000011",  # base/feet
]
 
colors = {"0": None, "1": WHITE, "2": BLACK}
 
for y, row in enumerate(grid):
    for x, c in enumerate(row):
        col = colors[c]
        if col:
            px[x, y] = col
 
img.save("images/droid_beacon_10px.png")
print("saved", img.size)