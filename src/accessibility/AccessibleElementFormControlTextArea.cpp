#include "AccessibleElementFormControlTextArea.h"

#if defined(__clang__) || defined(__GNUC__)
	#pragma GCC diagnostic push
	#pragma GCC diagnostic ignored "-Wshadow"
#endif

#include <RmlUi/Core/Context.h>
#include <RmlUi/Core/PropertyIdSet.h>
#include <RmlUi/Core/StringUtilities.h>

#include <algorithm>
#include <vector>

#if defined(__clang__) || defined(__GNUC__)
	#pragma GCC diagnostic pop
#endif

namespace Rml {

RMLUI_RTTI_Define(AccessibleElementFormControlTextArea)

void AccessibleElementFormControlTextArea::OnUpdate()
{
	ElementFormControlTextArea::OnUpdate();

	int selection_start = 0;
	int selection_end = 0;
	GetSelection(&selection_start, &selection_end, nullptr);
	const String value = GetValue();
	const bool value_changed = !state_initialised || observed_value != value;
	const bool selection_changed = !state_initialised || observed_selection_start != selection_start ||
		observed_selection_end != selection_end;
	bool reapply_selection = !value_changed && accessibility_state.ReapplyTextSelectionOverride(selection_start, selection_end);
	bool restore_inferred_selection = false;
	// RmlUi can transiently report an empty selection while committing the last
	// text-input update. Preserve the canonical end-of-document caret, but only
	// when this element is already focused; reconciliation must never create focus.
	const bool focused = GetContext() && GetContext()->GetFocusElement() == this;
	if (!value_changed && focused && selection_start == 0 && selection_end == 0 &&
		accessibility_state.HasTextSelection() &&
		accessibility_state.GetTextSelectionAnchor() == static_cast<int>(StringUtilities::LengthUTF8(value)) &&
		accessibility_state.GetTextSelectionFocus() == static_cast<int>(StringUtilities::LengthUTF8(value)))
	{
		selection_start = accessibility_state.GetTextSelectionAnchor();
		selection_end = accessibility_state.GetTextSelectionFocus();
		reapply_selection = true;
	}
	if (value_changed || selection_changed || reapply_selection)
	{
		if (value_changed && selection_start == 0 && selection_end == 0 &&
			accessibility_state.HasTextSelection() &&
			accessibility_state.GetTextSelectionAnchor() == static_cast<int>(StringUtilities::LengthUTF8(observed_value)) &&
			accessibility_state.GetTextSelectionFocus() == static_cast<int>(StringUtilities::LengthUTF8(observed_value)) &&
			value.size() >= observed_value.size() && value.compare(0, observed_value.size(), observed_value) == 0)
		{
			selection_start = selection_end = static_cast<int>(StringUtilities::LengthUTF8(value));
			restore_inferred_selection = true;
		}
		observed_value = value;
		observed_selection_start = selection_start;
		observed_selection_end = selection_end;
		state_initialised = true;
		if (value_changed)
			accessibility_state.SetNativeTextSelection(selection_start, selection_end);
		else if (selection_changed && !reapply_selection)
		{
			if (!accessibility_state.ReapplyTextSelectionOverride(selection_start, selection_end))
				accessibility_state.SetNativeTextSelection(selection_start, selection_end);
		}
		if (reapply_selection)
		{
			Focus(true);
			SetSelectionRange(accessibility_state.GetTextSelectionAnchor(), accessibility_state.GetTextSelectionFocus());
		}
		else if (restore_inferred_selection)
		{
			Focus(true);
			SetSelectionRange(selection_start, selection_end);
		}
		accessibility_state.MarkDirty(AccessibilityDirtyFlag::Semantics);
	}
}

bool AccessibleElementFormControlTextArea::HandleVerticalNavigation(int direction, bool extend_selection)
{
	if (direction == 0)
		return false;

	int anchor = 0;
	int caret_focus = 0;
	GetSelection(&anchor, &caret_focus, nullptr);
	if (accessibility_state.HasTextSelection())
	{
		anchor = accessibility_state.GetTextSelectionAnchor();
		caret_focus = accessibility_state.GetTextSelectionFocus();
	}
	const String& value = GetValue();
	const int character_count = static_cast<int>(StringUtilities::LengthUTF8(value));
	anchor = std::clamp(anchor, 0, character_count);
	caret_focus = std::clamp(caret_focus, 0, character_count);

	const int caret = caret_focus;
	int line = 0;
	int column = caret;
	int line_start = 0;
	for (int index = 0; index < caret; ++index)
	{
		const int byte_index = StringUtilities::ConvertCharacterOffsetToByteOffset(value, index);
		if (value[static_cast<std::size_t>(byte_index)] == '\n')
		{
			++line;
			line_start = index + 1;
		}
	}
	column = caret - line_start;

	Vector<int> line_starts{0};
	for (int index = 0; index < character_count; ++index)
	{
		const int byte_index = StringUtilities::ConvertCharacterOffsetToByteOffset(value, index);
		if (value[static_cast<std::size_t>(byte_index)] == '\n')
			line_starts.push_back(index + 1);
	}
	const int line_count = static_cast<int>(line_starts.size());
	const int target_line = std::clamp(line + direction, 0, line_count - 1);
	if (target_line == line)
	{
		SetSelectionRange(extend_selection ? anchor : caret_focus, caret_focus);
		return true;
	}

	const int target_start = line_starts[static_cast<std::size_t>(target_line)];
	const int target_end = target_line + 1 < line_count
		? line_starts[static_cast<std::size_t>(target_line + 1)] - 1
		: character_count;
	const int target_focus = std::clamp(target_start + column, target_start, target_end);
	SetSelectionRange(extend_selection ? anchor : target_focus, target_focus);
	return true;
}

bool AccessibleElementFormControlTextArea::HandleLineBoundaryNavigation(bool to_end, bool extend_selection,
	bool whole_document)
{
	int anchor = 0;
	int caret_focus = 0;
	GetSelection(&anchor, &caret_focus, nullptr);
	if (accessibility_state.HasTextSelection())
	{
		anchor = accessibility_state.GetTextSelectionAnchor();
		caret_focus = accessibility_state.GetTextSelectionFocus();
	}
	const String& value = GetValue();
	const int character_count = static_cast<int>(StringUtilities::LengthUTF8(value));
	caret_focus = std::clamp(caret_focus, 0, character_count);
	int target = to_end ? character_count : 0;
	if (!whole_document)
	{
		target = caret_focus;
		while (target > 0)
		{
			const int byte_index = StringUtilities::ConvertCharacterOffsetToByteOffset(value, target - 1);
			if (value[static_cast<std::size_t>(byte_index)] == '\n')
				break;
			--target;
		}
		if (to_end)
		{
			while (target < character_count)
			{
				const int byte_index = StringUtilities::ConvertCharacterOffsetToByteOffset(value, target);
				if (value[static_cast<std::size_t>(byte_index)] == '\n')
					break;
				++target;
			}
		}
	}
	SetSelectionRange(extend_selection ? anchor : target, target);
	return true;
}

} // namespace Rml
