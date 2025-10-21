#include "Graphics.h"
#include "com_pointer.h"

Graphics::Graphics() :
	m_pDirect2DFactory {NULL},
	m_pHWndRenderTarget {NULL},
	window {NULL}
{
	HRESULT hr;
	hr = CoInitialize(NULL);
	
	COMTHROW;
}

Graphics::~Graphics()
{
	SafeRelease(&m_pDirect2DFactory);
	SafeRelease(&m_pDirect2DFactory);
	CoUninitialize();
}

void Graphics::initialise(Window* w)
{
	HRESULT hr;
	window = w;

	// Create D2D Factory
	hr = D2D1CreateFactory(D2D1_FACTORY_TYPE_SINGLE_THREADED, &m_pDirect2DFactory);

	COMTHROW;
}

void Graphics::createHWndRenderTarget()
{
	HRESULT hr;
	RECT rc;
	BOOL eCode;
	HWND hWnd;

	if (!window->getHWnd())
	{
		throw Exception(L"m_hWnd was NULL when trying to create render target.", WFILE, __LINE__, WFUNC);
	}

	// Discard any current render target (if applicable)
	SafeRelease(&m_pHWndRenderTarget);

	hWnd = window->getHWnd();

	// Get size of window in order to create render target
	eCode = GetClientRect(hWnd, &rc);
	if (!eCode)
	{
		WINTHROW
	}

	D2D1_SIZE_U size = D2D1::SizeU(rc.right - rc.left, rc.bottom - rc.top);

	// Create render target
	hr = m_pDirect2DFactory->CreateHwndRenderTarget(
		D2D1::RenderTargetProperties(),
		D2D1::HwndRenderTargetProperties(hWnd, size),
		&m_pHWndRenderTarget
	);

	COMTHROW;
}

void Graphics::resize()
{
	HRESULT hr;
	SIZE s = window->getSize();

	if (m_pHWndRenderTarget)
	{
		hr = m_pHWndRenderTarget->Resize(D2D1::SizeU(s.cx, s.cy));

		COMTHROW;
	}
}

// recreate render target if necessary
void Graphics::prepareToRender(MAUI::Drawable* root)
{
	if (!m_pHWndRenderTarget)
	{
		createHWndRenderTarget();
	}
}

void Graphics::recreateTarget()
{
	SafeRelease(&m_pHWndRenderTarget);
}

// Remember to call release!
ID2D1HwndRenderTarget* Graphics::getTarget()
{
	m_pHWndRenderTarget->AddRef();
	return m_pHWndRenderTarget;
}

void Graphics::setDPI(float dpi)
{
	if (m_pHWndRenderTarget)
	{
		m_pHWndRenderTarget->SetDpi(dpi, dpi);
	}
}

bool operator>(const MAUI::Size& a, const MAUI::Size& b)
{
	return a.width > b.width || a.height > b.height;
}

bool operator>=(const MAUI::Size& a, const MAUI::Size& b)
{
	return a.width >= b.width || a.height >= b.height;
}

bool operator==(const MAUI::Size& a, const MAUI::Size& b)
{
	return a.width == b.width && a.height == b.height;
}