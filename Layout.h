#pragma once

#include "Widget.h"
#include <memory>

namespace MAUI
{
	class Layout : public Widget, public MLayout_
	{
	public:
		virtual void addChild(MWidget_* child) override;
		virtual void forEachChild(const std::function<void(Widget*)>& f) override;
		int getNoChildren() { return static_cast<int>(children.size()); }
		Widget* operator[](int i);
		virtual void recalculateLayout() = 0;
		virtual void updateAvailableSize(const MAUI::Size& s) override;

	protected:


	private:
		std::vector<Widget*> children;
	};
}