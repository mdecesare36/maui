#pragma once

#define WIN32_LEAN_AND_MEAN

#include <Windows.h>
#include <d2d1.h>
#include <d2d1helper.h>
#include <windowsx.h>
#include <dwrite_3.h>
#pragma comment(lib, "Dwrite")
#pragma comment(lib, "d2d1")
#pragma comment(lib, "windowscodecs")

namespace MAUI
{
	typedef D2D1_SIZE_F Size;
	typedef Size RelativeSize;
	typedef D2D1_MATRIX_3X2_F Transformation;
}

typedef LPCWSTR ResourceName;
typedef LPCWSTR ResourceType;