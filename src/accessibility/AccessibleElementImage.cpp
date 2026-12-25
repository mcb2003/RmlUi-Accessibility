#include "AccessibleElementImage.h"

#if defined(__clang__) || defined(__GNUC__)
	#pragma GCC diagnostic push
	#pragma GCC diagnostic ignored "-Wshadow"
#endif

#include <RmlUi/Core/PropertyIdSet.h>

#if defined(__clang__) || defined(__GNUC__)
	#pragma GCC diagnostic pop
#endif

namespace Rml {

RMLUI_RTTI_Define(AccessibleElementImage)

void AccessibleElementImage::OnAttributeChange(const ElementAttributes& changed_attributes)
{
	AccessibleElementAdapter::OnAttributeChange(changed_attributes);
	if (changed_attributes.find("src") != changed_attributes.end() ||
		changed_attributes.find("sprite") != changed_attributes.end() ||
		changed_attributes.find("width") != changed_attributes.end() ||
		changed_attributes.find("height") != changed_attributes.end() ||
		changed_attributes.find("rect") != changed_attributes.end())
	{
		accessibility_state.MarkDirty(AccessibilityDirtyFlag::Geometry);
	}
}

void AccessibleElementImage::OnStyleSheetChange()
{
	ElementImage::OnStyleSheetChange();
	accessibility_state.MarkDirty(AccessibilityDirtyFlag::Geometry);
}

void AccessibleElementImage::OnDpRatioChange()
{
	ElementImage::OnDpRatioChange();
	accessibility_state.MarkDirty(AccessibilityDirtyFlag::Geometry);
}

} // namespace Rml
