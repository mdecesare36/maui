#include "Keyboard.h"

namespace MAUI
{
	void Keyboard::init(Root* root)
	{
		pRoot = root;
	}

	void Keyboard::keyDown(WPARAM wParam, LPARAM lParam)
	{
		keysDown.insert(wParam);

		if (wParam == VK_ESCAPE)
			pRoot->setFocussedWidget(nullptr);

		const auto f = pRoot->getFocussedWidget();
		if (f)
		{
			f->keyDown(wParam);
		}
	}

	void Keyboard::keyUp(WPARAM wParam, LPARAM lParam)
	{
		keysDown.erase(wParam);
		const auto f = pRoot->getFocussedWidget();
		if (f)
		{
			f->keyUp(wParam);
		}
	}

	bool Keyboard::keyIsPressed(WPARAM keyCode)
	{
		return keysDown.find(keyCode) != keysDown.end();
	}

	void Keyboard::character(WPARAM wParam, LPARAM lParam)
	{
		const auto f = pRoot->getFocussedWidget();
		if (f)
		{
			f->characterInput(static_cast<wchar_t>(wParam));
		}
	}
}