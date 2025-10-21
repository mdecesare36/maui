#pragma once
#include "Drawable.h"
#include "Colour.h"
#include "Brush.h"
#include "DeviceDependentResource.h"
#include "Coordinate.h"

namespace MAUI
{
	class Rectangle : public Drawable
	{
	public:
		struct OutlineFormat
		{
			Colour colour;
			float width;
			static OutlineFormat defaultFormat() { return OutlineFormat{ {0.0f, 0.0f, 0.0f, 0.0f}, 0.0f }; }
			static OutlineFormat defaultFormat(const Colour& c) { return OutlineFormat{ c, 2.0f }; }
		};

		Rectangle(const D2D1_RECT_F& rect, const OutlineFormat& format);
		Rectangle(const D2D1_RECT_F& rect);
		Rectangle(const Rectangle&) = delete;
		Rectangle operator=(const Rectangle&) = delete;
		void privCreateDeviceDependentResources(const MAUI::RenderTarget& renderTarget) override {}
		virtual void setRect(const D2D1_RECT_F& rect)
		{
			this->rect = rect;
		}
		D2D1_RECT_F getRect() { return rect; }
		Size getSize() { return { rect.right - rect.left, rect.bottom - rect.top }; }
		bool contains(const Coordinate&);
		static bool rectContains(const D2D1_RECT_F&, const Coordinate&);
		void setOutline(const OutlineFormat& format);

		static D2D1_RECT_F getPaddedRect(const D2D1_RECT_F& original, const float& padding);
		static D2D1_RECT_F getTranslatedRect(const D2D1_RECT_F& rect, const D2D1_POINT_2F& vector);
		static D2D1_RECT_F rectFromSize(const Size& s);		

	protected:
		D2D1_RECT_F rect;
		SolidBrush& getOutlineBrush() { return outlineBrush; }
		const OutlineFormat& getOutlineFormat() { return format; }

	private:
		virtual Brush& getBrush() = 0;		

		void privDraw(const MAUI::RenderTarget& renderTarget) override;
		virtual void fillRect(const MAUI::RenderTarget& renderTarget);
		virtual void outlineRect(const MAUI::RenderTarget& renderTarget);

		OutlineFormat format;
		SolidBrush outlineBrush;
	};

	class SolidFillRectangle : public Rectangle
	{
	public:
		SolidFillRectangle(const Colour& c, const D2D1_RECT_F& rect);
		SolidFillRectangle(const Colour& c, const D2D1_RECT_F& rect, const OutlineFormat& format);
		void setColour(const Colour& c) { brush.setColour(c); }
		Colour getColour() { return brush.getColour(); }

	protected:
		SolidBrush brush;

	private:
		Brush& getBrush() override;		
	};

	class GradientFillRectangle : public Rectangle
	{
	public:
		GradientFillRectangle(const Colour& first, const Colour& last, D2D1_RECT_F rect);
		virtual void setRect(const D2D1_RECT_F& rect) override;
	private:
		Brush& getBrush() override;
		GradientBrush brush;
	};

	class RoundedSolidFillRectangle : public SolidFillRectangle
	{
	public:
		RoundedSolidFillRectangle(const Colour& c, const D2D1_RECT_F& rect = {0.0f, 0.0f}, float xRad = 0.0f, float yRad = 0.0f);
		void setXYRad(float x, float y);
		void setRadPerc(float per);
		static float calculateRadii(float perc, const Size& rect);

	private:
		float xRad, yRad;
		virtual void fillRect(const MAUI::RenderTarget& renderTarget) override;
		virtual void outlineRect(const MAUI::RenderTarget& renderTarget) override;
	};
}