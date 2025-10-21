#include "Root.h"
#include "Exception.h"
#include "Mouse.h"
#include "App.h"
#include "resource.h"

Root::Root(Window* pWindow, const Colour& bgColour, App* pApp)
	: bgColour{ bgColour },
	pWindow{ pWindow }
{
	setApp(pApp);
	addChildResource(&caret);
}

void Root::invalidateResources()
{
	CUSTASSERT(child);
	child->invalidateResources();
}

void Root::setLayout(MAUI::Layout* child)
{
	this->child = child;
	child->setApp(getApp());
	invalidateResources();
}

// IN DIPS
void Root::updateAvailableSize(const MAUI::Size& s)
{
	CUSTASSERT(child);
	child->updateAvailableSize(s);
}

void Root::forEachChild(const std::function<void(Widget*)>& f)
{
	if (child) child->forEachChild(f);
}

bool Root::mouseMove(const Coordinate& c)
{
	CUSTASSERT(child);
	if (!child->mouseMove(c))
		getApp()->mouse.setCurrentWidget(this, c);
	return true;
}

void Root::mouseEnter()
{
	getApp()->mouse.setCursor(MAUI::Mouse::Type::Arrow);
}

void Root::setFocussedWidget(Widget* w)
{
	if (w != focussed)
	{
		if (focussed) focussed->endFocus();
		focussed = w;
		if (w)
			w->beginFocus();
	}
}

void Root::privDraw(const MAUI::RenderTarget& renderTarget)
{
	CUSTASSERT(child);
	HRESULT hr = E_FAIL;

	renderTarget->BeginDraw();
	renderTarget->Clear(bgColour.getD2D1Colour());
	
	// Draw children
	child->draw(renderTarget);

	hr = renderTarget->EndDraw();

	COMTHROW;
}