#pragma once

#include "AccessibleElementAdapter.h"

#if defined(__clang__) || defined(__GNUC__)
	#pragma GCC diagnostic push
	#pragma GCC diagnostic ignored "-Wshadow"
#endif

#include <RmlUi/Core/Elements/ElementFormControlSelect.h>

#if defined(__clang__) || defined(__GNUC__)
	#pragma GCC diagnostic pop
#endif

namespace Rml {

class AccessibleElementFormControlSelect : public AccessibleElementAdapter<ElementFormControlSelect> {
public:
	RMLUI_RTTI_DeclareWithParent(AccessibleElementFormControlSelect, AccessibleElementAdapter<ElementFormControlSelect>)

	using AccessibleElementAdapter<ElementFormControlSelect>::AccessibleElementAdapter;

protected:
	void OnUpdate() override;

private:
	void UpdateAccessibilityState();

	String observed_value;
	int observed_selection = -1;
	bool observed_expanded = false;
	bool state_initialised = false;
};

} // namespace Rml
