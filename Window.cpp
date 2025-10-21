#include "Window.h"
#include "Exception.h"

// Set Window Text (a test function)
void Window::setWindowText(LPCTSTR lpString)
{
	BOOL eCode = SetWindowText(hWnd, lpString);
	if (eCode == 0)
	{
		throw Exception(WFILE, __LINE__, WFUNC);
	}
}

// display a message box
void Window::alert(LPCTSTR text)
{
	if (!MessageBox(hWnd, text, TEXT("Alert!"), MB_OK))
	{
		WINTHROW
	}
}

// Gets horizontal and vertical (should be the same) dpi for the hWnd
UINT Window::getDPI()
{
	return GetDpiForWindow(hWnd);
}

SIZE Window::getSize()
{
	RECT rc;
	if (!GetClientRect(hWnd, &rc))
	{
		WINTHROW
	}

	return { rc.right - rc.left, rc.bottom - rc.top };
}

D2D1_SIZE_F Window::getSizeDIP()
{
	SIZE s = getSize();
	float dpi = static_cast<float>(getDPI());
	return { static_cast<float>(s.cx) / (dpi / static_cast<float>(USER_DEFAULT_SCREEN_DPI)), static_cast<float>(s.cy) / (dpi / static_cast<float>(USER_DEFAULT_SCREEN_DPI)) };
}

void Window::invalidateWindow()
{
	if (!InvalidateRect(hWnd, NULL, TRUE))
	{
		WINTHROW
	}
}