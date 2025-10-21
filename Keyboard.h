#pragma once

#include "WinHead.h"
#include "Root.h"
#include <set>

namespace MAUI
{
	class Keyboard
	{
	public:
		Keyboard() {}
		void init(Root* root);
		void keyDown(WPARAM wParam, LPARAM lParam);
		void keyUp(WPARAM wParam, LPARAM lParam);
		bool keyIsPressed(WPARAM keyCode);
		void character(WPARAM wParam, LPARAM lParam);

		Keyboard(const Keyboard&) = delete;
		Keyboard operator=(const Keyboard&) = delete;

	private:
		Root* pRoot = nullptr;
		std::set<WPARAM> keysDown;

	};
}