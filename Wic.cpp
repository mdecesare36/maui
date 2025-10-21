#include "Wic.h"
#include "Exception.h"

using namespace MAUI;

IWICImagingFactory* WicFactory::get()
{
	static WicFactory fac{};

	return fac.pFactory;
}

WicFactory::WicFactory()
{
	HRESULT hr = S_OK;

	hr = CoCreateInstance
	(
		CLSID_WICImagingFactory,
		NULL,
		CLSCTX_INPROC_SERVER,
		IID_IWICImagingFactory,
		(LPVOID*) (& pFactory)
	);

	COMTHROW;
}