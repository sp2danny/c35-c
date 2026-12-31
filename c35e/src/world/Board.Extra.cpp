
#include "pch.hpp"

#include "Board.h"

#include <cassert>

auto C35::Board::At(int x, int y) -> NOP<HexCore>
{
	assert(x >= 0 && x < w && y >= 0 && y < h);
	int idx = y * w + x;
	assert((idx >= 0) && (idx < ssize(map)));
	return map.data() + idx;
}

auto C35::Board::Pix(int px, int py) -> NOP<HexCore>
{
	NOP<HexCore> bsf = nullptr;
	float    dst = 0.0f;
	for (auto&& h : map)
	{
		float d = (float)std::hypot((py + 11) - h.py, px - h.px);
		if (!bsf || d < dst)
		{
			bsf = &h;
			dst = d;
		}
	}
	if (dst < 25.0f)
		return bsf;
	else
		return nullptr;
}

void C35::Board::Randomize(int ww, int hh)
{
	w = ww;
	h = hh;
	map.resize(w * h);

	auto dfe = [ww, hh](int x, int y) -> int {
		int xd, yd;
		if (x > (ww / 2))
			xd = (ww - 1) - x;
		else
			xd = x;
		if (y > (hh / 2))
			yd = (hh - 1) - y;
		else
			yd = y;
		return std::min(xd, yd);
	};

	for (int y = 0; y < h; ++y)
	{
		for (int x = 0; x < w; ++x)
		{
			auto& h = *At(x, y);
			h.Clr();
			h.x    = x;
			h.y    = y;
			auto d = dfe(h.x, h.y);
			if (d < 3)
			{
				h.tile = sea;
				continue;
			}
			if (d < 5)
			{
				h.tile = coast;
				continue;
			}
			auto r = rng.Get(100);
			if (r < 40)
				h.tile = grass;
			else if (r < 80)
				h.tile = plains;
			else
				h.tile = hill;
		}
	}

	MapN();
}

#include "Binary.hpp"

void C35::Board::Load(std::istream& in)
{
	ReadBinary(in, w);
	ReadBinary(in, h);
	map.resize(w * h);

	for (int y = 0; y < h; ++y)
	{
		for (int x = 0; x < w; ++x)
		{
			auto& h = *At(x, y);
			h.Clr();
			ReadBinary(in, h.tile);
			ReadBinary(in, h.cover);
			ReadBinary(in, h.mask);
			ReadBinary(in, h.flavor);
			ReadBinary(in, h.resource);
			h.x = x;
			h.y = y;
		}
	}
	MapN();
}

void C35::Board::Save(std::ostream& out) const
{
	WriteBinary(out, w);
	WriteBinary(out, h);

	for (int y = 0; y < h; ++y)
	{
		for (int x = 0; x < w; ++x)
		{
			const auto& h = *At(x, y);
			WriteBinary(out, h.tile);
			WriteBinary(out, h.cover);
			WriteBinary(out, h.mask);
			WriteBinary(out, h.flavor);
			WriteBinary(out, h.resource);
		}
	}
}

void C35::Board::MapN(bool wrap)
{
	auto add_n = [&](C35::HexCore& hex, Dir6 d, int x, int y) {
		hex.neigh[d] = nullptr;
		if (y < 0 || y >= h) return;
		if (x < 0)
		{
			if (wrap)
				x += w;
			else
				return;
		}
		if (x >= w)
		{
			if (wrap)
				x -= w;
			else
				return;
		}
		hex.neigh[d] = At(x, y);
	};

	for (int y = 0; y < h; ++y)
	{
		for (int x = 0; x < w; ++x)
		{
			HexCore& h = *At(x, y);

			h.x = x;
			h.y = y;
			if (y % 2)
			{
				// odd
				add_n(h, d6_upleft, x, y - 1);
				add_n(h, d6_upright, x + 1, y - 1);
				add_n(h, d6_downleft, x, y + 1);
				add_n(h, d6_downright, x + 1, y + 1);
				h.px = SZ + SZ * x;
				h.py = YSZ * y;
			}
			else
			{
				// even
				add_n(h, d6_upleft, x - 1, y - 1);
				add_n(h, d6_upright, x, y - 1);
				add_n(h, d6_downleft, x - 1, y + 1);
				add_n(h, d6_downright, x, y + 1);
				h.px = (SZ / 2) + SZ * x;
				h.py = YSZ * y;
			}
			add_n(h, d6_right, x + 1, y);
			add_n(h, d6_left, x - 1, y);
		}
	}
}

