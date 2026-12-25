#include "AccessibleElementFormControlSelect.h"

#if defined(__clang__) || defined(__GNUC__)
	#pragma GCC diagnostic push
	#pragma GCC diagnostic ignored "-Wshadow"
#endif

#include <RmlUi/Core/PropertyIdSet.h>

#if defined(__clang__) || defined(__GNUC__)
	#pragma GCC diagnostic pop
#endif

namespace Rml {

RMLUI_RTTI_Define(AccessibleElementFormControlSelect)

void AccessibleElementFormControlSelect::OnUpdate()
{
	ElementFormControlSelect::OnUpdate();
	UpdateAccessibilityState();
}

void AccessibleElementFormControlSelect::UpdateAccessibilityState()
{
	const int selection = GetSelection();
	const String value = GetValue();
	const bool expanded = IsSelectBoxVisible();
	if (!state_initialised || observed_selection != selection || observed_value != value || observed_expanded != expanded)
	{
		AccessibilityDirtyFlag dirty_flags = AccessibilityDirtyFlag::Semantics;
		if (!state_initialised || observed_expanded != expanded)
			dirty_flags |= AccessibilityDirtyFlag::Children | AccessibilityDirtyFlag::Subtree;

		observed_selection = selection;
		observed_value = value;
		observed_expanded = expanded;
		state_initialised = true;
		accessibility_state.MarkDirty(dirty_flags);
	}
}

} // namespace Rml
