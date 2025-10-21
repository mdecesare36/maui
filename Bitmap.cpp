#include "Bitmap.h"
#include "Exception.h"
#include "Wic.h"
#include "utility.h"
#include "Rectangle.h"

using namespace MAUI;

namespace
{
	Resource toResource(ResourceName res, ResourceType type)
	{
		HMODULE currentHM;
		BOOL result = GetModuleHandleExW
		(
			GET_MODULE_HANDLE_EX_FLAG_UNCHANGED_REFCOUNT | GET_MODULE_HANDLE_EX_FLAG_FROM_ADDRESS,
			(LPWSTR)&toResource,
			&currentHM
		);

		if (!result) WINTHROW;

		return Resource{ currentHM, res, type};
	}
}

Bitmap::Bitmap(ResourceName res, ResourceType type, Size outputSize, BitmapFit fit)
	: resource{ toResource(res, type) }, size{ outputSize }, fit{ fit }
{
}

void MAUI::Bitmap::privCreateDeviceDependentResources(const RenderTarget& target)
{
	com_pointer<IWICStream> pStream;
	com_pointer<IWICBitmapDecoder> pDecoder;
	com_pointer<IWICBitmapFrameDecode> pFrameDecode;
	com_pointer<IWICFormatConverter> pFormatConverter;

	HRESULT hr = S_OK;

	// Create a wic stream to map onto the resource memory
	hr = WicFactory::get()->CreateStream(&pStream);
	COMTHROW;

	hr = pStream->InitializeFromMemory(
		reinterpret_cast<BYTE*>(resource.getData()),
		resource.getSize()
	);
	COMTHROW;

	// Create a decoder for the stream
	hr = WicFactory::get()->CreateDecoderFromStream(
		pStream.get(),
		NULL,
		WICDecodeMetadataCacheOnLoad,
		&pDecoder
	);
	COMTHROW;

	// Create the image frame
	hr = pDecoder->GetFrame(0, &pFrameDecode);
	COMTHROW;

	// Direct2D needs the image to be in 32bppPBGRA format
	hr = WicFactory::get()->CreateFormatConverter(&pFormatConverter);
	COMTHROW;

	hr = pFormatConverter->Initialize(
		pFrameDecode,
		GUID_WICPixelFormat32bppPBGRA,
		WICBitmapDitherTypeNone,
		NULL,
		0.0f,
		WICBitmapPaletteTypeMedianCut
	);
	COMTHROW;

	pBitmap.reset();

	// Make into a direct2d bitmap
	hr = target->CreateBitmapFromWicBitmap(pFormatConverter, &pBitmap);
	COMTHROW;
}

void MAUI::Bitmap::privDraw(const RenderTarget& target)
{
	// Drawing black rectangle for debugging purposes only
	/*SolidFillRectangle rect{ D2D1::ColorF::Black, toRect(size) };
	rect.draw(target);*/

	switch (fit)
	{
	case BitmapFit::Centre:
		drawCentre(target);
		break;
	default:
		CUSTTHROW("Undefined fit value passed to bitmap");
	}
}

void MAUI::Bitmap::drawCentre(const RenderTarget& target)
{
	D2D1_SIZE_F s = pBitmap->GetSize();
	D2D1_SIZE_F toDraw = size;
	D2D1_SIZE_F offset { 0.0f, 0.0f };

	float ar_img = s.width / s.height;
	float ar_cont = size.width / size.height;

	if (ar_img > ar_cont)
	{
		// scale so that width spans container
		toDraw.height = size.width / ar_img;
		// centre the height
		offset.height = (size.height - toDraw.height) * 0.5f;
	}
	else
	{
		// scale so that height spans container
		toDraw.width = size.height * ar_img;
		// centre the width
		offset.width = (size.width - toDraw.width) * 0.5f;
	}

	target->DrawBitmap(
		pBitmap,
		toRect(toDraw, offset),
		1.0f,
		D2D1_BITMAP_INTERPOLATION_MODE_LINEAR
	);
}
