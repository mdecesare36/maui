#pragma once

#include "Main.h"
#include "Exception.h"
#include "Graphics.h"
#include "Window.h"
#include <memory>
#include <string>
#include <sstream>
#include <mutex>
#include "Root.h"
#include "UIThread.h"
#include "Mouse.h"
#include "Keyboard.h"

class App : public MApp_
{
	friend class MAUI::UIThread;

public:
	App(HINSTANCE hInstance, PCTSTR szAppName);

	LRESULT start() override;
	void setLayout(MLayout_* layout) override;

	std::mutex& getLock() { return lock; }

	float getDpiScale();
	void setDpi(const float& dpi);
	MAUI::Caret* getCaret() { return root.getCaret(); }
	Widget* getFocussedWidget() { return root.getFocussedWidget(); }

	MAUI::Mouse mouse;
	MAUI::Keyboard keyboard{};

private:
	// Windows API resources
	HINSTANCE hInstance; // hInstance of exe App is running in
	PCTSTR szAppName; // App class name

	// App Resources
	std::unique_ptr<Graphics> graphics;
	std::unique_ptr<Window> window;
	Root root;

	void render();

	static LRESULT CALLBACK WndProc(HWND hWnd, UINT Msg, WPARAM wParam, LPARAM lParam); // WndProc

	// lock for coordination between ui thread and message processing
	std::mutex lock;

	float dpiScale = 0.0f;
};