#pragma once

#include "ElementAccessibilityState.h"

#if defined(__clang__) || defined(__GNUC__)
	#pragma GCC diagnostic push
	#pragma GCC diagnostic ignored "-Wshadow"
#endif

#include <RmlUi/Core/Element.h>
#include <RmlUi/Core/PropertyIdSet.h>

#if defined(__clang__) || defined(__GNUC__)
	#pragma GCC diagnostic pop
#endif

#include <type_traits>

namespace Rml {

/// Adapts an existing RmlUi element implementation to the accessibility
/// plugin without introducing an Element diamond or requiring language RTTI.
///
/// Applications may derive from a specialization of this class when they need
/// the native behavior of a custom RmlUi element base. The adapter is the
/// element-facing accessibility API: typed setters update ordinary RmlUi
/// attributes, while the embedded private state consumes mutation hooks and
/// maintains the platform representation.
template <typename ElementType>
class AccessibleElementAdapter : public ElementType {
	static_assert(std::is_base_of_v<Element, ElementType>);

public:
	RMLUI_RTTI_DeclareWithParent(AccessibleElementAdapter<ElementType>, ElementType)

	explicit AccessibleElementAdapter(const String& element_tag) :
		ElementType(element_tag), accessibility_state(*this)
	{}

	/// Set the author-facing `role` attribute.
	void SetAccessibilityRole(String role) { this->SetAttribute("role", std::move(role)); }
	/// Return the effective role after native defaults and attribute overrides.
	String GetAccessibilityRole() const { return accessibility_state.GetRole(); }

	/// Set author-facing ARIA attributes. These convenience methods are
	/// equivalent to calling Element::SetAttribute and remain visible through
	/// the ordinary RmlUi attribute API.
	void SetAccessibleLabel(String label) { this->SetAttribute("aria-label", std::move(label)); }
	String GetAccessibleLabel() const { return this->template GetAttribute<String>("aria-label", ""); }
	/// Return the computed accessible name, including relations and native text.
	String GetAccessibleName() const { return accessibility_state.GetName(); }
	void SetAccessibleDescription(String description)
	{
		this->SetAttribute("aria-description", std::move(description));
	}
	/// Return the computed accessible description, including relations.
	String GetAccessibleDescription() const { return accessibility_state.GetDescription(); }
	/// Return normalized descendant text used by accessible name computation.
	String GetAccessibleText(bool include_hidden = false) const
	{
		return accessibility_state.GetText(include_hidden);
	}

	void SetAccessibilityHidden(bool hidden) { this->SetAttribute("aria-hidden", hidden); }
	bool IsAccessibilityHidden() const { return this->template GetAttribute<bool>("aria-hidden", false); }
	void SetAccessibilityDisabled(bool disabled) { this->SetAttribute("aria-disabled", disabled); }
	bool IsAccessibilityDisabled() const { return this->template GetAttribute<bool>("aria-disabled", false); }
	void SetAccessibilityRequired(bool required) { this->SetAttribute("aria-required", required); }
	bool IsAccessibilityRequired() const { return this->template GetAttribute<bool>("aria-required", false); }
	void SetAccessibilityReadOnly(bool read_only) { this->SetAttribute("aria-readonly", read_only); }
	bool IsAccessibilityReadOnly() const { return this->template GetAttribute<bool>("aria-readonly", false); }
	void SetAccessibilitySelected(bool selected) { this->SetAttribute("aria-selected", selected); }
	bool IsAccessibilitySelected() const { return this->template GetAttribute<bool>("aria-selected", false); }
	void SetAccessibilityExpanded(bool expanded) { this->SetAttribute("aria-expanded", expanded); }
	bool IsAccessibilityExpanded() const { return this->template GetAttribute<bool>("aria-expanded", false); }
	void SetAccessibilityChecked(bool checked) { this->SetAttribute("aria-checked", checked); }
	bool IsAccessibilityChecked() const { return this->template GetAttribute<bool>("aria-checked", false); }

	void SetAccessibilityLabelledBy(String element_ids)
	{
		this->SetAttribute("aria-labelledby", std::move(element_ids));
	}
	String GetAccessibilityLabelledBy() const
	{
		return this->template GetAttribute<String>("aria-labelledby", "");
	}
	void SetAccessibilityDescribedBy(String element_ids)
	{
		this->SetAttribute("aria-describedby", std::move(element_ids));
	}
	String GetAccessibilityDescribedBy() const
	{
		return this->template GetAttribute<String>("aria-describedby", "");
	}
	void SetAccessibilityControls(String element_ids)
	{
		this->SetAttribute("aria-controls", std::move(element_ids));
	}
	String GetAccessibilityControls() const
	{
		return this->template GetAttribute<String>("aria-controls", "");
	}

	void SetAccessibilityValue(double value) { this->SetAttribute("aria-valuenow", value); }
	void SetAccessibilityValueRange(double minimum, double maximum)
	{
		this->SetAttribute("aria-valuemin", minimum);
		this->SetAttribute("aria-valuemax", maximum);
	}
	void SetAccessibilityValueText(String text)
	{
		this->SetAttribute("aria-valuetext", std::move(text));
	}

protected:
	/// Set the native role used when no author-facing role attribute overrides it.
	void SetDefaultRole(String role) { accessibility_state.SetDefaultRole(std::move(role)); }

	void OnResize() override
	{
		ElementType::OnResize();
		accessibility_state.MarkDirty(AccessibilityDirtyFlag::Geometry);
	}

	void OnLayout() override
	{
		ElementType::OnLayout();
		accessibility_state.MarkDirty(AccessibilityDirtyFlag::Geometry);
	}

	void OnAttributeChange(const ElementAttributes& changed_attributes) override
	{
		ElementType::OnAttributeChange(changed_attributes);
		InvalidateAccessibilityAttributes(changed_attributes);
	}

	void OnPropertyChange(const PropertyIdSet& changed_properties) override
	{
		ElementType::OnPropertyChange(changed_properties);
		AccessibilityDirtyFlag flags = AccessibilityDirtyFlag::Geometry | AccessibilityDirtyFlag::Semantics;
		if (changed_properties.Contains(PropertyId::Display) || changed_properties.Contains(PropertyId::Visibility))
			flags |= AccessibilityDirtyFlag::Children | AccessibilityDirtyFlag::Subtree;
		accessibility_state.MarkDirty(flags);
	}

	void OnPseudoClassChange(const String& pseudo_class, bool activate) override
	{
		ElementType::OnPseudoClassChange(pseudo_class, activate);
		if (pseudo_class == "focus" || pseudo_class == "checked" || pseudo_class == "selected" ||
			pseudo_class == "disabled")
		{
			accessibility_state.MarkDirty(AccessibilityDirtyFlag::Semantics);
		}
	}

	void OnChildAdd(Element* child) override
	{
		ElementType::OnChildAdd(child);
		accessibility_state.OnChildAdd(child);
	}

	void OnChildRemove(Element* child) override
	{
		ElementType::OnChildRemove(child);
		accessibility_state.OnChildRemove(child);
	}

	void InvalidateAccessibilityAttributes(const ElementAttributes& changed_attributes)
	{
		AccessibilityDirtyFlag flags = AccessibilityDirtyFlag::None;
		for (const auto& [name, value] : changed_attributes)
		{
			(void)value;
			const bool affects_topology =
				name == "role" || name == "aria-hidden" ||
				name == "type";
			const bool affects_relations =
				name == "id" || name == "for" ||
				name == "aria-labelledby" || name == "aria-describedby" ||
				name == "aria-controls" || name == "aria-owns";
			if (affects_topology || affects_relations)
			{
				flags |= AccessibilityDirtyFlag::Semantics | AccessibilityDirtyFlag::Subtree;
			}
			else if (name.starts_with("aria-") ||
				name == "alt" || name == "href" || name == "disabled" ||
				name == "checked" || name == "selected" || name == "open" ||
				name == "placeholder" || name == "value" || name == "min" ||
				name == "max" || name == "step" || name == "orientation")
			{
				flags |= AccessibilityDirtyFlag::Semantics;
			}
		}
		accessibility_state.MarkDirty(flags);
	}

	ElementAccessibilityState accessibility_state;
};

// RMLUI_RTTI_Define only supports non-template classes. Each specialization
// needs its own identifier and must retain its parent's cast chain.
template <typename ElementType>
ClassId AccessibleElementAdapter<ElementType>::GetStaticClassIdentifier()
{
	static int id;
	return &id;
}

template <typename ElementType>
ClassId AccessibleElementAdapter<ElementType>::GetClassIdentifier() const
{
	return GetStaticClassIdentifier();
}

template <typename ElementType>
bool AccessibleElementAdapter<ElementType>::IsClass(ClassId type_identifier) const
{
	return type_identifier == GetStaticClassIdentifier() || RttiParentClassType::IsClass(type_identifier);
}

} // namespace Rml
