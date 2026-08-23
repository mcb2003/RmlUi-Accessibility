/**
 * @file AccessibleElementImage.h
 * @brief Public API declarations for AccessibleElementImage.
 */

#pragma once

#include "AccessibleElementAdapter.h"

// ElementImage is currently an internal RmlUi header rather than an installed
// public header. Source builds include it through the pinned RmlUi source tree;
// this header is excluded from installation until ElementImage is public.
#include <Core/Elements/ElementImage.h>

namespace Rml {

class AccessibleElementImage : public AccessibleElementAdapter<ElementImage> {
public:
	RMLUI_RTTI_DefineWithParent(AccessibleElementImage, AccessibleElementAdapter<ElementImage>)

	using AccessibleElementAdapter<ElementImage>::AccessibleElementAdapter;

protected:
	void OnAttributeChange(const ElementAttributes& changed_attributes) override;
	void OnStyleSheetChange() override;
	void OnDpRatioChange() override;
};

} // namespace Rml
