# C35 — Aged Bronze UI Kit v0.1

Historical Tactical Elegance: matte dark leather, aged bronze, warm gold icons. This is a procedural implementation of the concept, not pixel-exact extracted artwork.

## Palette
Charcoal #252722; Dark Leather #38332B; Aged Bronze #796443; Antique Gold #C5A66B; Parchment #D9CBA9; Ivory #EDE3CD. Attack #A34D3D; Movement #698C9C; Positive #82965B; Warning #C39549.

## Assets
Round 128x128 (display 48x48), square 128x128 (display 40x40), rectangular 432x120 (display 144x40). Five states: normal, hover, pressed, selected, disabled. Icons 64x64 (display 24–28 px). Center icons independently of bases; tint disabled icons gray and offset pressed icons 1–2 display pixels. Wake is a shield with upward arrow; use for unfortify/reactivate. No font files included; recommended Cinzel and Source Sans 3.

Panel frame is a filled 96x96 nine-slice tile with 16 px borders; background and divider are separate. Padding 12 px, spacing 8 px, section spacing 16 px. Scale all metrics consistently. Health/movement fill sprites are separate from tracks; crop horizontally according to fraction.

## Hex movement
Pointy-top hexagons; screen coordinates y down. E=0, SE=60, SW=120, W=180, NW=240, NE=300 degrees clockwise. Use icons/actions/move.png as the east-facing base or the six pre-rotated movement sprites. Never rotate pre-rotated sprites again. Place controls along the same axes.

```cpp
enum class HexDir { E, SE, SW, W, NW, NE };
constexpr float DirectionAngle(HexDir d) { return 60.f * static_cast<int>(d); }
```

## Atlas
atlas.json contains pixel rectangles (top-left origin), nine-slice insets and movement angles. atlas.png is RGBA with transparent gutters. Load with SFML, set texture rectangle to x,y,w,h, and center the icon origin before rotation. Use separate textures or atlas regions as preferred. Keep texture lifetime longer than sprites. Disable texture repeating; avoid mipmaps without extruded gutters. No game code modified or compiled.
