#pragma once
#include <vector>
#include "State.h"
#include "WinHead.h"
#include "Messages.h"
#include "Drawable.h"
#include "DeviceDependentResource.h"
#include <memory>
#include <functional>
#include "Exception.h"
#include "Main.h"

class App;
namespace MAUI
{
	class Layout;
}

class Widget : public MAUI::Drawable, public MWidget_
{
public:
	virtual ~Widget() {}
	virtual void privCreateDeviceDependentResources(const MAUI::RenderTarget& renderTarget) override;
	bool contains(const Coordinate&);
	MAUI::Size getSize();
	virtual void updateAvailableSize(const MAUI::Size&) = 0;
	void setApp(App* a);
	void setParent(MAUI::Layout* l) { pParent = l; }
	App* getApp() { return pApp; }
	MAUI::Layout* getParent() { CUSTASSERT(pParent); return pParent; }
	virtual void invalidateResources() override;

	// Called if c is within this widget, returns true if this widget responds
	virtual bool mouseMove(const Coordinate& c);
	virtual void mouseMoveOutside() {}
	virtual void leftMouseUpOutside() {}
	virtual void mouseEnter() {}
	virtual void mouseLeave() {}
	virtual void leftMouseDown(const Coordinate& coord) {}
	virtual void leftMouseUp(const Coordinate& coords) {}
	virtual void beginFocus() { }
	virtual void endFocus() { }
	virtual void keyDown(WPARAM keyCode) {}
	virtual void keyUp(WPARAM keyCode) {}
	virtual void characterInput(wchar_t c) {}

protected:
	virtual void forEachChild(const std::function<void(Widget*)>& f) = 0;

	virtual void privDraw(const MAUI::RenderTarget& renderTarget) override;

	bool hovering = false;
	void setSize(const MAUI::Size & s) { size = s; }

private:
	MAUI::Size size = {0.0f, 0.0f};

	App* pApp = nullptr;
	MAUI::Layout* pParent = nullptr;
};