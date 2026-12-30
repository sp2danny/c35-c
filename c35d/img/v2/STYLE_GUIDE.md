# C35 Aged Bronze UI Kit v0.2
Approved graphical masters retained in masters/. Assets extracted and resized, not redrawn. RGBA PNG; atlas rects are x,y,width,height in pixels. Eight pixel spacing; use clamped sampling, no mipmaps unless padded appropriately.

## Rendering
Round buttons: uniform scale. Square and rectangular buttons and panels: 9-slice, margins in atlas.json (left,top,right,bottom), provisional pending in-game visual testing. Scale margins with UI scale; minimum target dimensions must fit opposing margins. Plain dividers: 3-slice; ornate divider: preserve center ornament separately (5-slice). Leather sample is not verified seamless.

Movement directions: E, SE, SW, W, NW, NE, clockwise 0/60/120/180/240/300 degrees. Use icons/move and rotate in SFML, or use supplied rotations. Movement tokens represent integer thirds, with fixed Y geometry and upper-left, upper-right, bottom fill order. Health: one borderless segment per HP inside shared frame.

Palette: charcoal #252722, leather #38332B, bronze #796443, gold #C5A66B, ivory #EDE3CD. Fonts: Cinzel and Source Sans 3 (not included). Existing oval unit selection remains unchanged; no selection animation included.

Not tested in SFML. Nine-slice margins and texture tiling require visual validation.
