#include "AccessibleElementFormControlInput.h"

#if defined(__clang__) || defined(__GNUC__)
	#pragma GCC diagnostic push
	#pragma GCC diagnostic ignored "-Wshadow"
#endif

#include <RmlUi/Core/PropertyIdSet.h>

#if defined(__clang__) || defined(__GNUC__)
	#pragma GCC diagnostic pop
#endif

namespace Rml {

RMLUI_RTTI_Define(AccessibleElementFormControlInput)

void AccessibleElementFormControlInput::OnUpdate()
{
	ElementFormControlInput::OnUpdate();

	const String input_type = GetAttribute<String>("type", "text");
	if (input_type == "range")
	{
		selection_initialised = false;
		const String value = GetValue();
		if (!range_value_initialised || observed_range_value != value)
		{
			observed_range_value = value;
			range_value_initialised = true;
			accessibility_state.MarkDirty(AccessibilityDirtyFlag::Semantics);
		}
		return;
	}

	range_value_initialised = false;
	if (input_type != "text" && input_type != "password")
	{
		selection_initialised = false;
		return;
	}

	int selection_start = 0;
	int selection_end = 0;
	GetSelection(&selection_start, &selection_end, nullptr);
	const bool selection_changed = !selection_initialised || observed_selection_start != selection_start ||
		observed_selection_end != selection_end;
	// An accessibility selection action may temporarily disagree with the native
	// widget while RmlUi processes its next update. Reapply only when the native
	// value is still the pre-action selection; otherwise accept the new native
	// selection as the authoritative user-driven change.
	const bool reapply_selection = accessibility_state.ReapplyTextSelectionOverride(selection_start, selection_end);
	if (selection_changed || reapply_selection)
	{
		observed_selection_start = selection_start;
		observed_selection_end = selection_end;
		selection_initialised = true;
		if (!reapply_selection)
			accessibility_state.SetNativeTextSelection(selection_start, selection_end);
		if (reapply_selection)
			SetSelectionRange(accessibility_state.GetTextSelectionAnchor(), accessibility_state.GetTextSelectionFocus());
		accessibility_state.MarkDirty(AccessibilityDirtyFlag::Semantics);
	}
}

void AccessibleElementFormControlInput::OnAttributeChange(const ElementAttributes& changed_attributes)
{
	AccessibleElementAdapter::OnAttributeChange(changed_attributes);
	if (changed_attributes.count("type") || changed_attributes.count("name"))
	{
		accessibility_state.InvalidateRadioGroupMembership();
	}
}

} // namespace Rml
