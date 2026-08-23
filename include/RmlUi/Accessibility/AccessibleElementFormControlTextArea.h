/**
 * @file AccessibleElementFormControlTextArea.h
 * @brief Public API declarations for AccessibleElementFormControlTextArea.
 */

#pragma once

#include "AccessibleElementAdapter.h"

#if defined(__clang__) || defined(__GNUC__)
	#pragma GCC diagnostic push
	#pragma GCC diagnostic ignored "-Wshadow"
#endif

#include <RmlUi/Core/Elements/ElementFormControlTextArea.h>

#if defined(__clang__) || defined(__GNUC__)
	#pragma GCC diagnostic pop
#endif

namespace Rml {

class AccessibleElementFormControlTextArea : public AccessibleElementAdapter<ElementFormControlTextArea> {
public:
	RMLUI_RTTI_DefineWithParent(AccessibleElementFormControlTextArea, AccessibleElementAdapter<ElementFormControlTextArea>)

	using AccessibleElementAdapter<ElementFormControlTextArea>::AccessibleElementAdapter;

	/// Apply logical vertical caret movement to the textarea's canonical value.
	/// Hosts should call this from their native key handler when RmlUi's widget
	/// cannot navigate short explicit-newline layouts correctly.
/** @brief HandleVerticalNavigation. */
	bool HandleVerticalNavigation(int direction, bool extend_selection);
	/// Apply line-local or document-wide Home/End movement for the same fallback.
/** @brief HandleLineBoundaryNavigation. */
	bool HandleLineBoundaryNavigation(bool to_end, bool extend_selection, bool whole_document);

protected:
	void OnUpdate() override;

private:
	String observed_value;
	int observed_selection_start = 0;
	int observed_selection_end = 0;
	bool state_initialised = false;
};

} // namespace Rml
