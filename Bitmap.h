#pragma once

#include "Drawable.h"
#include "WinHead.h"
#include "Res.h"
#include "com_pointer.h"

namespace MAUI
{
	enum class BitmapFit
	{
		Centre, // Retain aspect ratio, but centre image on the shortest dimension within the bounds
	};

	class Bitmap : public Drawable
	{
	public:
		Bitmap(ResourceName res, ResourceType type, Size bounds, BitmapFit fit = BitmapFit::Centre);

	private:
		Resource resource;
		com_pointer<ID2D1Bitmap> pBitmap;
		Size size;
		BitmapFit fit;

		virtual void privCreateDeviceDependentResources(const RenderTarget& target) override;
		virtual void privDraw(const RenderTarget& target) override;

		void drawCentre(const RenderTarget& target);
	};
}