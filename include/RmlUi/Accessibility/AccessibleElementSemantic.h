#pragma once

#include "AccessibleElement.h"

#include <RmlUi/Core/Elements/ElementForm.h>

namespace Rml {

/// Accessible semantic element types registered by
/// AccessibilityBridge::RegisterStandardElementSemantics().
///
/// RmlUi treats most of these tags as generic elements. Applications can
/// register these classes under standard or application-specific tag names,
/// and may derive from them to add widget behavior while retaining semantics.
class AccessibleElementForm : public AccessibleElementAdapter<ElementForm> {
public:
	RMLUI_RTTI_DeclareWithParent(AccessibleElementForm, AccessibleElementAdapter<ElementForm>)
	explicit AccessibleElementForm(const String& element_tag);
};

namespace Detail {

template <AccessibilityRole Role>
class AccessibleSemanticElement : public AccessibleElement {
public:
	RMLUI_RTTI_DeclareWithParent(AccessibleSemanticElement<Role>, AccessibleElement)

	explicit AccessibleSemanticElement(const String& element_tag) : AccessibleElement(element_tag)
	{
		SetDefaultRole(String(GetAccessibilityRoleName(Role)));
	}
};

// RMLUI_RTTI_Define only supports non-template classes. Each specialization
// needs its own identifier and must retain its parent's cast chain.
template <AccessibilityRole Role>
ClassId AccessibleSemanticElement<Role>::GetStaticClassIdentifier()
{
	static int id;
	return &id;
}

template <AccessibilityRole Role>
ClassId AccessibleSemanticElement<Role>::GetClassIdentifier() const
{
	return GetStaticClassIdentifier();
}

template <AccessibilityRole Role>
bool AccessibleSemanticElement<Role>::IsClass(ClassId type_identifier) const
{
	return type_identifier == GetStaticClassIdentifier() || RttiParentClassType::IsClass(type_identifier);
}

} // namespace Detail

using AccessibleElementLink = Detail::AccessibleSemanticElement<Detail::AccessibilityRole::Link>;
using AccessibleElementList = Detail::AccessibleSemanticElement<Detail::AccessibilityRole::List>;
using AccessibleElementListItem = Detail::AccessibleSemanticElement<Detail::AccessibilityRole::ListItem>;
using AccessibleElementSeparator = Detail::AccessibleSemanticElement<Detail::AccessibilityRole::Separator>;
using AccessibleElementFieldSet = Detail::AccessibleSemanticElement<Detail::AccessibilityRole::Group>;
using AccessibleElementLegend = Detail::AccessibleSemanticElement<Detail::AccessibilityRole::Legend>;
using AccessibleElementTable = Detail::AccessibleSemanticElement<Detail::AccessibilityRole::Table>;
using AccessibleElementTableCaption = Detail::AccessibleSemanticElement<Detail::AccessibilityRole::Caption>;
using AccessibleElementTableRow = Detail::AccessibleSemanticElement<Detail::AccessibilityRole::Row>;
using AccessibleElementTableCell = Detail::AccessibleSemanticElement<Detail::AccessibilityRole::Cell>;
using AccessibleElementTableHeaderCell = Detail::AccessibleSemanticElement<Detail::AccessibilityRole::ColumnHeader>;
using AccessibleElementTableRowGroup = Detail::AccessibleSemanticElement<Detail::AccessibilityRole::RowGroup>;
using AccessibleElementMain = Detail::AccessibleSemanticElement<Detail::AccessibilityRole::Main>;
using AccessibleElementNavigation = Detail::AccessibleSemanticElement<Detail::AccessibilityRole::Navigation>;
using AccessibleElementSection = Detail::AccessibleSemanticElement<Detail::AccessibilityRole::Section>;
using AccessibleElementArticle = Detail::AccessibleSemanticElement<Detail::AccessibilityRole::Article>;
using AccessibleElementAside = Detail::AccessibleSemanticElement<Detail::AccessibilityRole::Complementary>;
using AccessibleElementHeader = Detail::AccessibleSemanticElement<Detail::AccessibilityRole::Header>;
using AccessibleElementFooter = Detail::AccessibleSemanticElement<Detail::AccessibilityRole::Footer>;
using AccessibleElementFigure = Detail::AccessibleSemanticElement<Detail::AccessibilityRole::Figure>;
using AccessibleElementFigureCaption = Detail::AccessibleSemanticElement<Detail::AccessibilityRole::FigureCaption>;
using AccessibleElementMenu = Detail::AccessibleSemanticElement<Detail::AccessibilityRole::Menu>;
using AccessibleElementMenuItem = Detail::AccessibleSemanticElement<Detail::AccessibilityRole::MenuItem>;
using AccessibleElementDescriptionList = Detail::AccessibleSemanticElement<Detail::AccessibilityRole::DescriptionList>;
using AccessibleElementDescriptionTerm = Detail::AccessibleSemanticElement<Detail::AccessibilityRole::ListItem>;
using AccessibleElementDescriptionDetails = Detail::AccessibleSemanticElement<Detail::AccessibilityRole::ListItem>;

} // namespace Rml
