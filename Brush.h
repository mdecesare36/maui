#pragma once

#include "Colour.h"
#include "com_pointer.h"
#include "DeviceDependentResource.h"

namespace MAUI
{
	class Brush : public DeviceDependentResource
	{
	public:
		virtual ID2D1Brush* get() = 0;
	};

	class SolidBrush : public Brush
	{
	public:
		SolidBrush(const Colour& c);

		void privCreateDeviceDependentResources(const RenderTarget& renderTarget) override;
		void setColour(const Colour& c);
		Colour getColour() { return c; }
		ID2D1SolidColorBrush* get() override;

	private:
		Colour c;
		com_pointer<ID2D1SolidColorBrush> pBrush;
	};

	class GradientBrush : public Brush
	{
	public:
		GradientBrush(const Colour& first, const Colour& last, D2D1_POINT_2F start = {0, 0}, D2D1_POINT_2F end = {0, 0});

		void privCreateDeviceDependentResources(const RenderTarget& renderTarget) override;
		ID2D1LinearGradientBrush* get() override;

		void setEndPoints(D2D1_POINT_2F start, D2D1_POINT_2F end);

	private:
		D2D1_GRADIENT_STOP gradientStops[2];
		com_pointer<ID2D1GradientStopCollection> pGradStopColl;
		com_pointer<ID2D1LinearGradientBrush> pBrush;
		D2D1_POINT_2F start, end;
	};
}