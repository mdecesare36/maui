#include "RowLayout.h"
#include "Graphics.h"

namespace MAUI
{
	void RowLayout::recalculateLayout()
	{
		// Fill the available size
		auto size = getSize();

		// Use hook method to get widths of each child
		// We save this because we also need it when drawing
		cellWidths = getCellWidths();

		// Update each child
		for (int i = 0; i < getNoChildren(); ++i)
		{
			size.width = cellWidths[i];
			(*this)[i]->updateAvailableSize(size);
		}
	}

	bool RowLayout::mouseMove(const Coordinate& c)
	{
		// Assume sizes are up-to-date
		CUSTASSERT(contains(c)); // should be maintained by parent
		float accWidth = 0.0f;
		for (int i = 0; i < getNoChildren(); ++i)
		{
			const auto nextWidth = accWidth + cellWidths[i];
			if (c.dipX <= nextWidth)
			{
				// This widget could need the message
				const auto offset = getOffset(i);
				const auto child = (*this)[i];
				Coordinate translated = c;
				translated.dipX -= offset.width + accWidth;
				translated.dipY -= offset.height;
				if (child->contains(translated))
				{
					return child->mouseMove(translated);
				}
				else
				{
					// falls within padding
					// for now, the rowlayout will do nothing about it
					break;
				}
			}
			accWidth = nextWidth;
		}
		return false;
	}

	void RowLayout::privDraw(const RenderTarget& renderTarget)
	{
		// Since we are querying the size of children, we need to make sure their
		// resources
		const auto prev = renderTarget.getCurrentTransformation();
		for (int i = 0; i < getNoChildren(); ++i)
		{
			const auto child = (*this)[i];
			Transformation oldTransform = renderTarget.getCurrentTransformation();
			// Make sure we are centered
			//if (childSize > cellSize)
			//{
			//	// Need to clip -- TODO
			//	// Might still need to center one of the dimensions
			//}
			const auto offset = getOffset(i);
			oldTransform = renderTarget.addTranslation(offset.width, offset.height);
			child->draw(renderTarget);
			// Move rt back to the start of the cell
			renderTarget.setTransformation(oldTransform);
			// Translate the render target for the next child (this does add a redundant transformation at the end of the loop)
			renderTarget.addTranslation(cellWidths[i], 0);
		}
		// Restore the transformation of our parent
		renderTarget.setTransformation(prev);
	}

	std::vector<float> RowLayout::getCellWidths()
	{
		// Default implementation - even cell sizes
		const auto availableSize = getSize();
		const int nChildren = getNoChildren();
		const float cellWidth = availableSize.width / static_cast<float>(nChildren);
		return std::vector<float>(nChildren, cellWidth);
	}

	Size RowLayout::getOffset(int i)
	{
		const auto child = (*this)[i];
		const auto cellWidth = cellWidths[i];
		const auto childSize = child->getSize();
		Size offset = { 0.0f, 0.0f };
		if (childSize.width < cellWidth)
		{
			// Center by transforming render target
			// TODO -- performance allowing, should clip to child's advertised size
			offset.width = (cellWidth - childSize.width) * 0.5f;
		}
		const auto cellHeight = getSize().height;
		if (childSize.height < cellHeight)
		{
			offset.height = (cellHeight - childSize.height) * 0.5f;
		}
		return offset;
	}

	DynamicRowLayout::DynamicRowLayout(float padding)
		: padding{ padding }
	{
	}

	std::vector<float> DynamicRowLayout::getCellWidths()
	{
		const int noChildren = getNoChildren();
		std::vector<float> widths(noChildren, 0.0f);
		const auto size = getSize();
		auto availableWidth = size.width;
		const auto offset = padding * 2.0f;
		for (int i = 0; i < noChildren; ++i)
		{
			if (availableWidth <= 0.0f) break;
			const int noChildrenLeft = noChildren - i;
			const float targetWidth = availableWidth / static_cast<float>(noChildrenLeft);
			const auto child = (*this)[i];
			child->updateAvailableSize({ targetWidth, size.height });
			const auto actualChildWidth = child->getSize().width;
			const auto consumedWidth = actualChildWidth + offset;
			widths[i] = consumedWidth;
			availableWidth -= consumedWidth;
		}
		if (availableWidth > 0.0f)
		{
			const auto excess = availableWidth / static_cast<float>(noChildren);
			for (auto& x : widths) x += excess;
		}
		return widths;
	}
}