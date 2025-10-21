#include "ColumnLayout.h"
#include "Graphics.h"

namespace MAUI
{
	void ColumnLayout::recalculateLayout()
	{
		// Fill the available size
		auto size = getSize();

		// Use hook method to get Heights of each child
		// We save this because we also need it when drawing
		cellHeights = getCellHeights();

		// Update each child
		for (int i = 0; i < getNoChildren(); ++i)
		{
			size.height = cellHeights[i];
			(*this)[i]->updateAvailableSize(size);
		}
	}

	bool ColumnLayout::mouseMove(const Coordinate& c)
	{
		// Assume sizes are up-to-date
		CUSTASSERT(contains(c)); // should be maintained by parent
		float accHeight = 0.0f;
		for (int i = 0; i < getNoChildren(); ++i)
		{
			const auto nextHeight = accHeight + cellHeights[i];
			if (c.dipY <= nextHeight)
			{
				// This widget could need the message
				const auto offset = getOffset(i);
				const auto child = (*this)[i];
				Coordinate translated = c;
				translated.dipX -= offset.width;
				translated.dipY -= offset.height + accHeight;
				if (child->contains(translated))
				{
					return child->mouseMove(translated);
				}
				else
				{
					// falls within padding
					// for now, the Columnlayout will do nothing about it
					break;
				}
			}
			accHeight = nextHeight;
		}
		return false;
	}

	void ColumnLayout::privDraw(const RenderTarget& renderTarget)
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
			renderTarget.addTranslation(0, cellHeights[i]);
		}
		// Restore the transformation of our parent
		renderTarget.setTransformation(prev);
	}

	std::vector<float> ColumnLayout::getCellHeights()
	{
		// Default implementation - even cell sizes
		const auto availableSize = getSize();
		const int nChildren = getNoChildren();
		const float cellHeight = availableSize.height / static_cast<float>(nChildren);
		return std::vector<float>(nChildren, cellHeight);
	}

	Size ColumnLayout::getOffset(int i)
	{
		const auto child = (*this)[i];
		const auto cellHeight = cellHeights[i];
		const auto childSize = child->getSize();
		Size offset = { 0.0f, 0.0f };
		if (childSize.height < cellHeight)
		{
			// Center by transforming render target
			// TODO -- performance allowing, should clip to child's advertised size
			offset.height = (cellHeight - childSize.height) * 0.5f;
		}
		const auto cellWidth = getSize().width;
		if (childSize.width < cellWidth)
		{
			offset.width = (cellWidth - childSize.width) * 0.5f;
		}
		return offset;
	}

	DynamicColumnLayout::DynamicColumnLayout(float padding)
		: padding{ padding }
	{
	}

	std::vector<float> DynamicColumnLayout::getCellHeights()
	{
		const int noChildren = getNoChildren();
		std::vector<float> heights(noChildren, 0.0f);
		const auto size = getSize();
		auto availableHeight = size.height;
		const auto offset = padding * 2.0f;
		for (int i = 0; i < noChildren; ++i)
		{
			if (availableHeight <= 0.0f) break;
			const int noChildrenLeft = noChildren - i;
			const float targetHeight = availableHeight / static_cast<float>(noChildrenLeft);
			const auto child = (*this)[i];
			child->updateAvailableSize({ size.width, targetHeight });
			const auto actualChildHeight = child->getSize().width;
			const auto consumedHeight = actualChildHeight + offset;
			heights[i] = consumedHeight;
			availableHeight -= consumedHeight;
		}
		if (availableHeight > 0.0f)
		{
			const auto excess = availableHeight / static_cast<float>(noChildren);
			for (auto& x : heights) x += excess;
		}
		return heights;
	}
}