
#include "pch.hpp"

#include "Board.h"
#include "DLog.h"


void C35::Board::Clear()
{
	mouseover = nullptr;
	map.clear();

	tiles.Clear();
	roads.Clear();

	mo.Clear();
	mor.Clear();
}

void C35::Board::Update(int ms)
{
	mor.Update(ms);
	for (auto&& hx : map)
	{
		hx.Update(ms);
	}

	iox += dx * (ms/1000.0f);
	ioy += dy * (ms/1000.0f);
	board.ox = (int)iox;
	board.oy = (int)ioy;

}

bool C35::Board::ParseInput(sf::Event& e)
{
	if (const auto* mouseMoved = e.getIf<sf::Event::MouseMoved>())
	{
		int mx = mouseMoved->position.x;
		int my = mouseMoved->position.y;

		mouseover = Pix(mx + ox, my + oy);
	}

	static struct
	{
		bool dn, up, lf, rg;
	} down = {0, 0, 0, 0};

	bool ate = false;

	if (const auto* keyPressed = e.getIf<sf::Event::KeyPressed>())    
	{
		if (keyPressed->scancode == sf::Keyboard::Scancode::Left)  { down.lf = true; ate = true; }
		if (keyPressed->scancode == sf::Keyboard::Scancode::Right) { down.rg = true; ate = true; }
		if (keyPressed->scancode == sf::Keyboard::Scancode::Up)    { down.up = true; ate = true; }
		if (keyPressed->scancode == sf::Keyboard::Scancode::Down)  { down.dn = true; ate = true; }
	}

	if (const auto* keyReleased = e.getIf<sf::Event::KeyReleased>())    
	{
		if (keyReleased->scancode == sf::Keyboard::Scancode::Left)  { down.lf = false; ate = true; }
		if (keyReleased->scancode == sf::Keyboard::Scancode::Right) { down.rg = false; ate = true; }
		if (keyReleased->scancode == sf::Keyboard::Scancode::Up)    { down.up = false; ate = true; }
		if (keyReleased->scancode == sf::Keyboard::Scancode::Down)  { down.dn = false; ate = true; }
	}

	float s = 350.0f;
	dx = dy = 0;
	if (down.dn) dy += s;
	if (down.up) dy -= s;
	if (down.rg) dx += s;
	if (down.lf) dx -= s;


	if (const auto* mousePressed = e.getIf<sf::Event::MouseButtonPressed>())
	{

		if (mousePressed->button != sf::Mouse::Button::Left) {

			int mx = mousePressed->position.x;
			int my = mousePressed->position.y;

			auto hex = Pix(mx + ox, my + oy);

			if (hex) {
				hex->mask ^= road;
				ate = true;
			}
		}
	}

	return ate;
}

void C35::Board::Instance()
{
	mo.LoadBMP("img/map/circ_b.bmp", {255, 0, 255}, 32, 42);
	mo.Instance(0);
	mor = mo.Refl(0);

	tiles.Load("img/map/tiles.ad");
	tiles.Instance(0);
	roads.Load("img/map/roads.ad");
	roads.Instance(0);
}

void C35::Board::Display(sf::RenderWindow& rw)
{
	for (int y = 0; y < h; ++y)
	{
		int yy = At(0, y)->py - oy;
		if (yy < -MRG) continue;
		if (yy > (HH + MRG)) break;
		for (int x = 0; x < w; ++x)
		{
			HexCore& hx = *At(x, y);
			int      xx = hx.px - ox;
			if (xx < -MRG) continue;
			if (xx > (WW + MRG)) break;
			alib::Refl refl = tiles.Refl(hx.tile, 0);
			refl.setPosition({(float)xx, (float)yy});
			rw.draw(refl);
			if (mouseover == &hx)
			{
				if (!mor) mor = mo.Refl(0);
				mor.setPosition({(float)xx, (float)yy});
				rw.draw(mor);
				//mouseover = nullptr;
			}
			if (hx.mask & road)
			{
				short r = 0;
				for (Dir6 d = d6_beg; d != d6_end; ++d)
				{
					auto n = hx.neigh[d];
					if (!n) continue;
					if (n->mask & road) r |= 1 << d;
				}
				assert(r >= 0 && r < 64);
				alib::Refl refl = roads.Refl(r, 0);
				refl.setPosition({(float)xx - 32, (float)yy - 32});
				rw.draw(refl);
			}
		}
	}

	for (int y = 0; y < h; ++y)
	{
		int yy = At(0, y)->py - oy;
		if (yy < -MRG) continue;
		if (yy > (HH + MRG)) break;
		for (int x = 0; x < w; ++x)
		{
			HexCore& hx = *At(x, y);
			if (hx.units.empty()) continue;
			int xx = hx.px - ox;
			if (xx < -MRG) continue;
			if (xx > (WW + MRG)) break;
			auto& u = hx.units.front();
			if (u->handled) continue;
			auto r = u->refl;
			r.setPosition({(float)xx, (float)yy});
			rw.draw(r);
		}
	}
}



