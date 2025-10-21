#pragma once

#include "WinHead.h"

namespace MAUI
{
	// Convert from size to rectangle with top-left point at origin
	inline D2D1_RECT_F toRect(const Size& s)
	{
		D2D1_RECT_F r;
		r.top = 0.0f;
		r.bottom = s.height;
		r.left = 0.0f;
		r.right = s.width;
		return r;
	}

	inline D2D1_RECT_F toRect(const Size& s, const Size& offset)
	{
		D2D1_RECT_F r;
		r.top = offset.height;
		r.bottom = s.height + offset.height;
		r.left = offset.width;
		r.right = s.width + offset.width;
		return r;
	}
}