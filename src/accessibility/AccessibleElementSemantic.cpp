#include "AccessibleElementSemantic.h"

namespace Rml {

RMLUI_RTTI_Define(AccessibleElementForm)

AccessibleElementForm::AccessibleElementForm(const String& element_tag) : AccessibleElementAdapter(element_tag)
{
	SetDefaultRole("form");
}

} // namespace Rml
