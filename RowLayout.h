#pragma once

#include "Layout.h"

namespace MAUI
{
	// Distributes widgets in a row according to some hook
	// and centres them in their cells
	// Fills the available size given by parent
	class RowLayout : public Layout
	{
	public:
		virtual void recalculateLayout() override;
		virtual bool mouseMove(const Coordinate& c) override;

	private:
		virtual void privDraw(const RenderTarget& renderTarget) override;
		virtual std::vector<float> getCellWidths();
		Size getOffset(int i);

		std::vector<float> cellWidths;
	};

	// Goes in order of children and gives each child as much space as it likes
	// If a widget scales arbitrarily, this probably means anything after it will
	// not get much
	class DynamicRowLayout : public RowLayout
	{
	public:
		DynamicRowLayout(float padding);

	private:
		float padding;

		virtual std::vector<float> getCellWidths() override;
	};
}