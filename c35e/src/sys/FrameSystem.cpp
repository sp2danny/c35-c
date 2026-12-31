
#include "pch.hpp"

// --------------------------------------------

#include "FrameSystem.h"

std::vector<C35::FramePtr>  C35::Frame::stack;
std::vector<C35::UpdatePtr> C35::Frame::actives;
std::vector<C35::InputPtr>  C35::Frame::listeners;

C35::FramePtr C35::Frame::modal  = nullptr;
C35::FramePtr C35::Frame::system = nullptr;

std::string C35::Frame::title;

void C35::Frame::Init(std::string name)
{
	title = name;
	stack.clear();
	listeners.clear();
	actives.clear();
	modal  = nullptr;
	system = nullptr;
}

void C35::Frame::AddListener(InputPtr it)
{
	listeners.push_back(std::move(it));
}

void C35::Frame::AddActive(UpdatePtr ut)
{
	actives.push_back(std::move(ut));
}

void C35::Frame::AddSubFrame(FramePtr sub)
{
	subFrames.push_back(sub);
}

void C35::Frame::Run(sf::RenderWindow& window)
{
	window.setTitle(title);

	sf::Event::MouseMoved lst_mm_e;

	window.setKeyRepeatEnabled(false);
	//window.setVerticalSyncEnabled(true);

	sf::Clock clock;

	auto last = clock.getElapsedTime().asMilliseconds();

	Frame* old = nullptr;

	while (true)
	{
		if (!window.isOpen())
			break;
		if (stack.empty())
			break;

		while (const std::optional event = window.pollEvent())
		{
			if (event->is<sf::Event::Closed>())
			{
				window.close();
				break;
			}

			if (const auto* e = event->getIf<sf::Event::MouseMoved>())
			{
				lst_mm_e = *e;
			}

			sf::Event e = *event;

			if (system && system->ParseInput(e)) continue;
			if (modal) { modal->ParseInput(e); continue; }
			if (stack.back()->ParseInput(e)) continue;
			for (auto&& it : listeners)
				if (it->ParseInput(e)) break;
		}

		// --- Update ---
		auto now  = clock.getElapsedTime().asMilliseconds();
		auto ticks = now - last;
		if (old != &*stack.back())
		{
			ticks = 0;
			old   = &*stack.back();
		}
		stack.back()->Update(ticks);
		if (modal)
			modal->Update(ticks);
		if (system)
			system->Update(ticks);
		for (auto&& ut : actives)
			ut->Update(ticks);
		last = now;

		// --- Display ---
		window.clear();
		stack.back()->Display(window);
		if (modal)
			modal->Display(window);
		if (system)
			system->Display(window);
		window.display();

		// --- Frame Phase ---
		if (system && system->Done())
			return;
		if (!window.isOpen())
			return;
		if (modal)
		{
			if (modal->Done())
				modal = nullptr;
		} else {
			if (stack.back()->Done())
			{
				stack.pop_back();
				if (!stack.empty()) {
					sf::Event e{lst_mm_e};
					stack.back()->ParseInput(e);
				}
			}
		}
		for (auto iter = listeners.begin(); iter != listeners.end();)
		{
			if ((*iter)->Done())
				iter = listeners.erase(iter);
			else
				++iter;
		}
		for (auto iter = actives.begin(); iter != actives.end();)
		{
			if ((*iter)->Done())
				iter = actives.erase(iter);
			else
				++iter;
		}
	}
}

void C35::Frame::PushUnder(FramePtr f)
{
	assert(!stack.empty());
	auto itr = stack.end();
	stack.insert(--itr, std::move(f));
}

void C35::Frame::Push(FramePtr f)
{
	stack.push_back(std::move(f));
}

void C35::Frame::Replace(FramePtr f)
{
	stack.back() = std::move(f);
}

void C35::Frame::Modal(FramePtr m)
{
	modal = std::move(m);
}

void C35::Frame::System(FramePtr s)
{
	system = std::move(s);
}

void C35::Frame::Shutdown()
{
	stack.clear();
	modal.reset();
	system.reset();
	actives.clear();
	listeners.clear();
}

