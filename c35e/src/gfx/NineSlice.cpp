
#include "pch.hpp"

#include "NineSlice.h"



C35::NineSlice::NineSlice() = default;

C35::NineSlice::~NineSlice() = default;

void C35::NineSlice::LoadImage(sf::Image i)
{
	img = i;
}

//void C35::NineSlice::LoadImage(alib::CIS){}

void C35::NineSlice::LoadImage(std::string_view fn)
{
	(void)img.loadFromFile(fn);
}

void C35::NineSlice::SetSlice(Atlas::Slice sl)
{
	left   = sl.x1;
	top    = sl.y1;
	right  = sl.x2;
	bottom = sl.y2;
}

void C35::NineSlice::SetSlice(int l, int t, int r, int b)
{
	left   = l;
	top    = t;
	right  = r;
	bottom = b;
}

sf::RenderTexture C35::NineSlice::generate(int w, int h, [[maybe_unused]] float scale)
{

    // 1. Upload the source image to a GPU texture (SFML 3 constructor)
    sf::Texture sourceTex(img);
    const auto texSize = sourceTex.getSize();
    const float texW = static_cast<float>(texSize.x);
    const float texH = static_cast<float>(texSize.y);

    //// 2. Scale the source
    //const int scaledW = int(texW * scale);
    //const int scaledH = int(texH * scale);


    // 2. Clamp target dimensions so corners don't overlap if w/h is smaller than the borders
    const float targetW = std::max(static_cast<float>(w), static_cast<float>(left + right));
    const float targetH = std::max(static_cast<float>(h), static_cast<float>(top + bottom));

    // 3. Define the 4 X and Y breakpoints in destination (screen/target) space
    const std::array<float, 4> dstX = {
        0.f,
        static_cast<float>(left),
        targetW - static_cast<float>(right),
        targetW
    };
    const std::array<float, 4> dstY = {
        0.f,
        static_cast<float>(top),
        targetH - static_cast<float>(bottom),
        targetH
    };

    // 4. Define the 4 U and V breakpoints in source texture (pixel) space
    const std::array<float, 4> srcU = {
        0.f,
        static_cast<float>(left),
        texW - static_cast<float>(right),
        texW
    };
    const std::array<float, 4> srcV = {
        0.f,
        static_cast<float>(top),
        texH - static_cast<float>(bottom),
        texH
    };

    // 5. Build the 9 patches (3x3 grid * 2 triangles * 3 vertices = 54 vertices)
    sf::VertexArray vertices(sf::PrimitiveType::Triangles, 54);
    std::size_t idx = 0;

    for (int row = 0; row < 3; ++row) {
        for (int col = 0; col < 3; ++col) {
            // Destination quad corners
            const sf::Vector2f p00{dstX[col],     dstY[row]};
            const sf::Vector2f p10{dstX[col + 1], dstY[row]};
            const sf::Vector2f p11{dstX[col + 1], dstY[row + 1]};
            const sf::Vector2f p01{dstX[col],     dstY[row + 1]};

            // Source UV corners
            const sf::Vector2f t00{srcU[col],     srcV[row]};
            const sf::Vector2f t10{srcU[col + 1], srcV[row]};
            const sf::Vector2f t11{srcU[col + 1], srcV[row + 1]};
            const sf::Vector2f t01{srcU[col],     srcV[row + 1]};

            // Triangle 1 (Top-Left, Top-Right, Bottom-Right)
            vertices[idx++] = sf::Vertex{p00, sf::Color::White, t00};
            vertices[idx++] = sf::Vertex{p10, sf::Color::White, t10};
            vertices[idx++] = sf::Vertex{p11, sf::Color::White, t11};

            // Triangle 2 (Top-Left, Bottom-Right, Bottom-Left)
            vertices[idx++] = sf::Vertex{p00, sf::Color::White, t00};
            vertices[idx++] = sf::Vertex{p11, sf::Color::White, t11};
            vertices[idx++] = sf::Vertex{p01, sf::Color::White, t01};
        }
    }

    // 6. Render the vertex array onto a transparent RenderTexture
    sf::RenderTexture target({
        static_cast<unsigned int>(targetW),
        static_cast<unsigned int>(targetH)
    });
    target.clear(sf::Color::Transparent);
    target.draw(vertices, &sourceTex);
    target.display();

    // sf::RenderTexture is movable in SFML 3, so returning by value works cleanly
    return target;
}







