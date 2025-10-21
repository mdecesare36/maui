#pragma once
#include "WinHead.h"

namespace MAUI
{
	// Just a simple wrapper around id2d1rendertarget
	class RenderTarget
	{
	public:
		RenderTarget(ID2D1RenderTarget* pTarget);
		~RenderTarget();

		RenderTarget(RenderTarget&) = delete;
		RenderTarget operator=(RenderTarget&) = delete;

		ID2D1RenderTarget* operator->() const { return pTarget; }

		Transformation setTransformation(const Transformation& t) const;

		Transformation addTransformation(const Transformation& next) const;

		Transformation addTranslation(const float& x, const float& y) const;

		Transformation getCurrentTransformation() const;

		void addClip(const D2D1_RECT_F&) const;

		void removeClip() const;
		
	private:
		ID2D1RenderTarget* pTarget = nullptr;
	};
}