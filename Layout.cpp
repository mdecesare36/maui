#include "Layout.h"
#include <algorithm>
#include "Exception.h"

namespace MAUI
{
	void Layout::addChild(MWidget_* c)
	{
		Widget* child = dynamic_cast<Widget*>(c);
		CUSTASSERT(child);
		children.push_back(child);
		child->setApp(getApp());
		child->setParent(this);
	}

	void Layout::forEachChild(const std::function<void(Widget*)>& f)
	{
		for (auto& x : children)
		{
			f(x);
		}
	}

	Widget* Layout::operator[](int i)
	{
		if (i < 0 || i >= children.size())
		{
			CUSTTHROW("Out of bounds exception when trying to access a child in a layout.");
		}
		return children[i];
	}

	void Layout::updateAvailableSize(const MAUI::Size& s)
	{
		setSize(s); // Fill available size
		recalculateLayout();
	}
}