#pragma once
#include "Widget.h"
#include "Bitmap.h"
#include <memory>

namespace MAUI
{
	class Image : public Widget, public MImagePng_
	{
	public:
		Image(ResourceName rn, ResourceType rt, Size sz);

		virtual void updateAvailableSize(const MAUI::Size&) override;
		virtual ~Image() {};

	private:
		virtual void forEachChild(const std::function<void(Widget*)>& f) override;
		void privDraw(const MAUI::RenderTarget& renderTarget) override;
		std::unique_ptr<Bitmap> pBitmap;
		ResourceName rn;
		ResourceType rt;
	};

	class ImagePng : public Image
	{
	public:
		ImagePng(ResourceName nm, Size sz)
			: Image(nm, L"PNG", sz) {}
	};
}