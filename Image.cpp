#include "Image.h"

using namespace MAUI;

Image::Image(ResourceName rn, ResourceType rt, Size sz)
	: rn{ rn }, rt{ rt }
{
	pBitmap.reset(new Bitmap(rn, rt, sz));
	Widget::addChildResource(pBitmap.get());
}

void Image::forEachChild(const std::function<void(Widget*)>& f)
{
	// there are no children lol
}

void MAUI::Image::privDraw(const MAUI::RenderTarget& renderTarget)
{
	pBitmap->draw(renderTarget);
}

void Image::updateAvailableSize(const MAUI::Size& s)
{
	// destroy and recreate the bitmap
	pBitmap.reset(new Bitmap(rn, rt, s));
}