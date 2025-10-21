#include "Rectangle.h"
#include "Exception.h"

namespace MAUI
{
	Rectangle::Rectangle(const D2D1_RECT_F& rect, const OutlineFormat& format)
		: rect{ rect }, format{ format }, outlineBrush{ format.colour }
	{
		addChildResource(&outlineBrush);
	}
	
	Rectangle::Rectangle(const D2D1_RECT_F& rect)
		: Rectangle{ rect, OutlineFormat::defaultFormat() }
	{}

	void Rectangle::privDraw(const RenderTarget& renderTarget)
	{
		fillRect(renderTarget);
		outlineRect(renderTarget);
	}

	void Rectangle::fillRect(const MAUI::RenderTarget& renderTarget)
	{
		renderTarget->FillRectangle(
			&rect,
			getBrush().get()
		);
	}

	void Rectangle::outlineRect(const MAUI::RenderTarget& renderTarget)
	{
		renderTarget->DrawRectangle(
			&rect,
			outlineBrush.get(),
			format.width
		);
	}

	SolidFillRectangle::SolidFillRectangle(const Colour& c, const D2D1_RECT_F& rect)
		: Rectangle{ rect }, brush{ c }
	{
		addChildResource(&brush);
	}

	SolidFillRectangle::SolidFillRectangle(const Colour& c, const D2D1_RECT_F& rect, const OutlineFormat& format)
		: Rectangle{ rect, format }, brush{ c }
	{
		addChildResource(&brush);
	}

	Brush& SolidFillRectangle::getBrush()
	{
		return brush;
	}

	GradientFillRectangle::GradientFillRectangle(const Colour& first, const Colour& last, D2D1_RECT_F rect)
		: Rectangle{ rect }, brush { first, last }
	{
		addChildResource(&brush);
	}

	Brush& GradientFillRectangle::getBrush()
	{
		return brush;
	}

	void GradientFillRectangle::setRect(const D2D1_RECT_F& rect)
	{
		Rectangle::setRect(rect);
		brush.setEndPoints({ rect.left, rect.top }, { rect.left, rect.bottom }); // downwards gradient
		// brush resource needs to be recreated now
		invalidateResources();
	}

	RoundedSolidFillRectangle::RoundedSolidFillRectangle(
		const Colour& c, const D2D1_RECT_F& rect, float xRad, float yRad
	)
		: SolidFillRectangle{ c, rect }, xRad{ xRad }, yRad{ yRad }
	{
		addChildResource(&brush);
	}

	void RoundedSolidFillRectangle::setXYRad(float x, float y)
	{
		xRad = x;
		yRad = y;
	}

	void RoundedSolidFillRectangle::setRadPerc(float per)
	{
		const auto rad = calculateRadii(per, Rectangle::getSize());
		setXYRad(rad, rad);
	}

	float RoundedSolidFillRectangle::calculateRadii(float percent, const Size& s)
	{
		// find limiting dimension
		float limiting = min(s.width, s.height);
		// 100% is when radii * 2 = limiting
		return (limiting / 2) * percent;
	}

	void RoundedSolidFillRectangle::fillRect(const MAUI::RenderTarget& renderTarget)
	{
		D2D1_ROUNDED_RECT roundRect = D2D1::RoundedRect(
			Rectangle::rect,
			xRad,
			yRad
		);

		renderTarget->FillRoundedRectangle(
			roundRect,
			SolidFillRectangle::brush.get()
		);
	}

	void RoundedSolidFillRectangle::outlineRect(const MAUI::RenderTarget& renderTarget)
	{
		D2D1_ROUNDED_RECT roundRect = D2D1::RoundedRect(
			Rectangle::rect,
			xRad,
			yRad
		);

		renderTarget->DrawRoundedRectangle(
			roundRect,
			getOutlineBrush().get(),
			getOutlineFormat().width
		);
	}

	bool Rectangle::contains(const Coordinate& c)
	{
		return rectContains(rect, c);
	}

	bool Rectangle::rectContains(const D2D1_RECT_F& r, const Coordinate& c)
	{
		const auto x = c.dipX;
		const auto y = c.dipY;

		return (x <= r.right && x >= r.left && y <= r.bottom && y >= r.top);
	}

	void Rectangle::setOutline(const OutlineFormat& format)
	{
		outlineBrush.setColour(format.colour);
		this->format = format;
	}

	D2D1_RECT_F Rectangle::getPaddedRect(const D2D1_RECT_F& original, const float& padding)
	{
		auto copy = original;
		copy.left -= padding;
		copy.right += padding;
		copy.top -= padding;
		copy.bottom += padding;
		return copy;
	}

	D2D1_RECT_F Rectangle::getTranslatedRect(const D2D1_RECT_F& rect, const D2D1_POINT_2F& vector)
	{
		auto copy = rect;
		copy.left += vector.x;
		copy.right += vector.x;
		copy.top += vector.y;
		copy.bottom += vector.y;
		return copy;
	}

	D2D1_RECT_F Rectangle::rectFromSize(const Size& s)
	{
		D2D1_RECT_F r;
		r.top = 0.0f;
		r.left = 0.0f;
		r.right = s.width;
		r.bottom = s.height;
		return r;
	}
}