#include "Brush.h"
#include "Exception.h"

namespace MAUI
{
	SolidBrush::SolidBrush(const Colour& c)
		: c{ c }
	{

	}

	void SolidBrush::privCreateDeviceDependentResources(const RenderTarget& renderTarget)
	{
		pBrush.reset();

		HRESULT hr = E_FAIL;

		hr = renderTarget->CreateSolidColorBrush(
			c.getD2D1Colour(),
			&pBrush
		);
		COMTHROW;
	}

	ID2D1SolidColorBrush* SolidBrush::get()
	{
		if (!pBrush.get())
		{
			CUSTTHROW("Tried to use a brush that wasn't yet created.");
		}
		return pBrush.get();
	}

	void SolidBrush::setColour(const Colour& c)
	{
		this->c = c;
		if (resourcesValid())
			pBrush->SetColor(c);
	}

	GradientBrush::GradientBrush(
		const Colour& first, const Colour& last,
		D2D1_POINT_2F start, D2D1_POINT_2F end
	)
		: start{ start }, end{ end }
	{
		gradientStops[0].color = first.getD2D1Colour();
		gradientStops[0].position = 0.0f;
		gradientStops[1].color = last.getD2D1Colour();
		gradientStops[1].position = 1.0f;
	}

	void GradientBrush::privCreateDeviceDependentResources(const RenderTarget& renderTarget)
	{
		pGradStopColl.reset();
		pBrush.reset();

		HRESULT hr = renderTarget->CreateGradientStopCollection
		(
			gradientStops,
			2,
			D2D1_GAMMA_2_2,
			D2D1_EXTEND_MODE_CLAMP,
			&pGradStopColl
		);
		COMTHROW;
		hr = renderTarget->CreateLinearGradientBrush
		(
			D2D1::LinearGradientBrushProperties(start, end),
			pGradStopColl,
			&pBrush
		);
		COMTHROW;
	}

	ID2D1LinearGradientBrush* GradientBrush::get()
	{
		if (!pBrush.get())
		{
			CUSTTHROW("Tried to use a brush that wasn't yet created.");
		}
		return pBrush.get();
	}

	void GradientBrush::setEndPoints(D2D1_POINT_2F start, D2D1_POINT_2F end)
	{
		this->start = start;
		this->end = end;
		// resources now need to be recreated by caller 
	}
}