/**
 * @file AccessibleElementTabSet.h
 * @brief Public API declarations for AccessibleElementTabSet.
 */

#pragma once

#include "AccessibleElementAdapter.h"

#include <RmlUi/Core/Elements/ElementTabSet.h>

namespace Rml {

class AccessibleElementTabSet : public AccessibleElementAdapter<ElementTabSet> {
public:
	RMLUI_RTTI_DefineWithParent(AccessibleElementTabSet, AccessibleElementAdapter<ElementTabSet>)

	using AccessibleElementAdapter<ElementTabSet>::AccessibleElementAdapter;

protected:
	void OnUpdate() override;
	void OnChildAdd(Element* child) override;
	void OnChildRemove(Element* child) override;

private:
	int observed_active_tab = -1;
	int observed_tab_count = -1;
};

} // namespace Rml
