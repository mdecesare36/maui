#pragma once

#include "WinHead.h"
#include "wincodec.h"
#include "com_pointer.h"


// Singleton for managing wic factory

namespace MAUI
{
	class WicFactory
	{
		WicFactory(); // private constructor

	public:
		static IWICImagingFactory* get();

	private:
		IWICImagingFactory* pFactory;
	};
}