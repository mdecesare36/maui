#include "RenderTarget.h"
#include "Exception.h"

namespace MAUI
{
	MAUI::RenderTarget::RenderTarget(ID2D1RenderTarget* pTarget)
		: pTarget{pTarget}
	{
		CUSTASSERT(pTarget);
	}

	RenderTarget::~RenderTarget()
	{
		pTarget->Release();
	}

	Transformation RenderTarget::setTransformation(const Transformation& t) const
	{
		Transformation old;
		pTarget->GetTransform(&old);
		pTarget->SetTransform(t);
		return old;
	}

	Transformation RenderTarget::addTransformation(const Transformation& next) const
	{
		Transformation old;
		pTarget->GetTransform(&old);
		pTarget->SetTransform(old * next);
		return old;
	}

	Transformation RenderTarget::addTranslation(const float& x, const float& y) const
	{
		const auto translation = D2D1::Matrix3x2F::Translation({ x, y });
		return addTransformation(translation);
	}

	Transformation RenderTarget::getCurrentTransformation() const
	{
		Transformation t;
		pTarget->GetTransform(&t);
		return t;
	}

	void RenderTarget::addClip(const D2D1_RECT_F& rect) const
	{
		pTarget->PushAxisAlignedClip(
			rect, D2D1_ANTIALIAS_MODE_PER_PRIMITIVE
		);
	}

	void RenderTarget::removeClip() const
	{
		pTarget->PopAxisAlignedClip();
	}
}