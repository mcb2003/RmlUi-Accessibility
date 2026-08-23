/**
 * @file AccessibleElementFormControlInput.h
 * @brief Public API declarations for AccessibleElementFormControlInput.
 */

#pragma once

#include "AccessibleElementAdapter.h"

#if defined(__clang__) || defined(__GNUC__)
	#pragma GCC diagnostic push
	#pragma GCC diagnostic ignored "-Wshadow"
#endif

#include <RmlUi/Core/Elements/ElementFormControlInput.h>

#if defined(__clang__) || defined(__GNUC__)
	#pragma GCC diagnostic pop
#endif

namespace Rml {

class AccessibleElementFormControlInput : public AccessibleElementAdapter<ElementFormControlInput> {
public:
	RMLUI_RTTI_DefineWithParent(AccessibleElementFormControlInput, AccessibleElementAdapter<ElementFormControlInput>)

	using AccessibleElementAdapter<ElementFormControlInput>::AccessibleElementAdapter;

protected:
	void OnUpdate() override;
	void OnAttributeChange(const ElementAttributes& changed_attributes) override;

private:
	String observed_range_value;
	int observed_selection_start = 0;
	int observed_selection_end = 0;
	bool selection_initialised = false;
	bool range_value_initialised = false;
};

} // namespace Rml
