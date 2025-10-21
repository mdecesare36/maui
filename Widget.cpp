#include "Widget.h"
#include <assert.h>
#include "Exception.h"
#include "App.h"

void Widget::privCreateDeviceDependentResources(const MAUI::RenderTarget& target)
{
	forEachChild([&target](Widget* w)
	{
		w->createDeviceDependentResources(target);
	});
}

void Widget::invalidateResources()
{
	DeviceDependentResource::invalidateResources();
	forEachChild(
		[](Widget* w)
		{
			w->invalidateResources();
		}
	);
}

bool Widget::mouseMove(const Coordinate& c)
{
	// parent should ensure c is within widget
	// by default, respond to the message
	getApp()->mouse.setCurrentWidget(this, c);
	return true;
}

void Widget::privDraw(const MAUI::RenderTarget& renderTarget)
{
	forEachChild([&renderTarget](Widget* w) { w->draw(renderTarget); });
}

// assumes coordinate is in this widget's space
bool Widget::contains(const Coordinate& c)
{
	return (c.dipX >= 0.0f && c.dipX <= size.width && c.dipY >= 0.0f && c.dipY <= size.height);
}

MAUI::Size Widget::getSize()
{
	/*if (!resourcesValid())
	{
		CUSTTHROW("Widget's size was queried with invalid resources.");
	}*/
	return size;
}

void Widget::setApp(App* a)
{
	pApp = a;
	forEachChild([a](Widget* w) { w->setApp(a); });
}
