#include "AccessibleElementTabSet.h"

#include <RmlUi/Core/PropertyIdSet.h>

namespace Rml {

RMLUI_RTTI_Define(AccessibleElementTabSet)

void AccessibleElementTabSet::OnUpdate()
{
	ElementTabSet::OnUpdate();
	const int current_active_tab = GetActiveTab();
	const int tab_count = GetNumTabs();
	if (current_active_tab != observed_active_tab || tab_count != observed_tab_count)
	{
		observed_active_tab = current_active_tab;
		observed_tab_count = tab_count;
		accessibility_state.MarkDirty(AccessibilityDirtyFlag::Semantics | AccessibilityDirtyFlag::Children |
			AccessibilityDirtyFlag::Subtree);
	}
}

void AccessibleElementTabSet::OnChildAdd(Element* child)
{
	AccessibleElementAdapter::OnChildAdd(child);
	accessibility_state.MarkDirty(AccessibilityDirtyFlag::Children | AccessibilityDirtyFlag::Subtree);
}

void AccessibleElementTabSet::OnChildRemove(Element* child)
{
	AccessibleElementAdapter::OnChildRemove(child);
	accessibility_state.MarkDirty(AccessibilityDirtyFlag::Children | AccessibilityDirtyFlag::Subtree);
}

} // namespace Rml
