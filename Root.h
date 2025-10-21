#pragma once
#include "Widget.h"
#include "Colour.h"
#include <memory>
#include "Animation.h"
#include "Layout.h"
#include "Window.h"
#include "RowLayout.h"
#include "Caret.h"
#include "Bitmap.h"

class Root : public Widget
{
public:
	Root(Window* pWindow, const Colour& bgColour, App* pApp);
	void invalidateResources();
	void setLayout(MAUI::Layout* child);
	virtual void updateAvailableSize(const MAUI::Size&) override;
	virtual void forEachChild(const std::function<void(Widget*)>& f) override;
	virtual bool mouseMove(const Coordinate& c) override;
	virtual void mouseEnter() override;
	void setFocussedWidget(Widget* w);
	Widget* getFocussedWidget() { return focussed; }
	MAUI::Caret* getCaret() { return &caret; }
	
private:
	void privDraw(const MAUI::RenderTarget& renderTarget) override;

	Colour bgColour;
	Window* pWindow = nullptr;
	Widget* focussed = nullptr;
	MAUI::Caret caret;
	MAUI::Layout* child = nullptr;
};