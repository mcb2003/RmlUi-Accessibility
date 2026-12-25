#include "AccessibleElement.h"
#include "AccessibilityBridge.h"

#if defined(__clang__) || defined(__GNUC__)
	#pragma GCC diagnostic push
	#pragma GCC diagnostic ignored "-Wshadow"
#endif

#include <RmlUi/Core/PropertyIdSet.h>
#include <RmlUi/Core/ElementText.h>

#if defined(__clang__) || defined(__GNUC__)
	#pragma GCC diagnostic pop
#endif

#include <algorithm>
#include <limits>

namespace Rml {

RMLUI_RTTI_Define(AccessibleElement)
RMLUI_RTTI_Define(AccessibleElementDocument)

AccessibleElementDocument::AccessibleElementDocument(const String& element_tag) : AccessibleElementAdapter(element_tag)
{
	document_accessibility_state.RegisterElementState(accessibility_state);
}

AccessibleElementDocument::~AccessibleElementDocument()
{
	// RmlUi destroys the document object before the Element base releases its
	// descendants. The bridge must therefore detach all element-owned state in
	// OnDocumentUnload while the complete subtree is still valid.
	RMLUI_ASSERT(document_accessibility_state.bound_elements.empty());
	RMLUI_ASSERT(document_accessibility_state.tracked_text_elements.empty());
	RMLUI_ASSERT(document_accessibility_state.relation_sources.empty());
	RMLUI_ASSERT(document_accessibility_state.relation_slots.empty());
	document_accessibility_state.element_states.clear();
	accessibility_state.registered_document = nullptr;
}

AccessibilityPresentationMode AccessibleElementDocument::GetPresentationMode() const
{
	return GetAttribute<String>("data-a11y-presentation", "application") == "document" ?
		AccessibilityPresentationMode::Document : AccessibilityPresentationMode::Application;
}

void AccessibleElementDocument::OnAttributeChange(const ElementAttributes& changed_attributes)
{
	AccessibleElementAdapter::OnAttributeChange(changed_attributes);
	if (changed_attributes.count("data-a11y-presentation"))
		accessibility_state.MarkDirty(AccessibilityDirtyFlag::Presentation | AccessibilityDirtyFlag::Subtree);
}

void AccessibleElementDocument::RebuildAccessibilityRelations()
{
	DocumentAccessibilityState& document_state = GetDocumentAccessibilityState();
	if (!document_state.context_state)
		return;

	for (AccessibilityRelationSlot& slot : document_state.relation_slots)
	{
		if (auto* relation = std::get_if<AccessibilityRelation>(&slot))
			relation->target->MarkDirty(AccessibilityDirtyFlag::Semantics);
	}

	ClearAccessibilityRelations();
	for (ElementAccessibilityState* target : document_state.bound_elements)
		document_state.ResolveRelations(*target);
	document_state.ResolveNativeLabelRelations(*this);
	document_state.accessibility_relations_dirty = false;
}

void AccessibleElementDocument::ClearAccessibilityRelations()
{
	DocumentAccessibilityState& document_state = GetDocumentAccessibilityState();
	if (!document_state.context_state)
		return;
	for (AccessibilityRelationSlot& slot : document_state.relation_slots)
	{
		if (auto* relation = std::get_if<AccessibilityRelation>(&slot))
			document_state.DestroyRelation(*relation);
	}
	document_state.relation_sources.clear();
	document_state.relation_slots.clear();
	document_state.first_free_relation_slot = std::numeric_limits<std::size_t>::max();
}

void AccessibleElementDocument::CollectChangedTextElements(Vector<Element*>& affected_elements)
{
	DocumentAccessibilityState& document_state = GetDocumentAccessibilityState();
	if (!document_state.context_state)
		return;
	auto& tracked_text_elements = document_state.tracked_text_elements;
	for (auto iterator = tracked_text_elements.begin(); iterator != tracked_text_elements.end();)
	{
		auto* text_element = rmlui_dynamic_cast<ElementText*>(iterator->element.get());
		if (!text_element)
		{
			iterator = tracked_text_elements.erase(iterator);
			continue;
		}

		if (iterator->text != text_element->GetText())
		{
			iterator->text = text_element->GetText();
			if (Element* parent_element = text_element->GetParentNode())
			{
				document_state.InvalidateDependents(*parent_element, false);
				if (Element* ancestor = ElementAccessibilityState::FindAccessibleAncestor(parent_element))
					affected_elements.push_back(ancestor);
			}
		}
		++iterator;
	}
}

bool AccessibleElementDocument::CollectChangedGeometry(Vector<AccessibilityNodeId>& changed_node_ids)
{
	Detail::ContextAccessibilityState* context_state = GetDocumentAccessibilityState().context_state;
	if (!context_state)
		return false;
	bool geometry_changed = false;
	for (ElementAccessibilityState* state : GetDocumentAccessibilityState().bound_elements)
	{
		if (!state || !state->IsIncludedInAccessibilityTree())
			continue;

		Detail::NodeSnapshot* snapshot = context_state->FindNodeSnapshot(state->node_id);
		if (!snapshot)
			continue;

		Rectanglef bounds;
		const bool has_bounds = state->GetBounds(bounds);
		if (snapshot->has_bounds == has_bounds && (!has_bounds || snapshot->bounds == bounds))
			continue;

		snapshot->has_bounds = has_bounds;
		if (has_bounds)
			snapshot->bounds = bounds;

		if (std::find(changed_node_ids.begin(), changed_node_ids.end(), state->node_id) == changed_node_ids.end())
			changed_node_ids.push_back(state->node_id);

		if (state->document_text_run_node_id != 0)
		{
			Detail::NodeSnapshot* run_snapshot =
				context_state->FindNodeSnapshot(state->document_text_run_node_id);
			if (run_snapshot &&
				(run_snapshot->has_bounds != has_bounds || (has_bounds && run_snapshot->bounds != bounds)))
			{
				run_snapshot->has_bounds = has_bounds;
				if (has_bounds)
					run_snapshot->bounds = bounds;
				if (std::find(changed_node_ids.begin(), changed_node_ids.end(), state->document_text_run_node_id) ==
					changed_node_ids.end())
					changed_node_ids.push_back(state->document_text_run_node_id);
				geometry_changed = true;
			}
		}
		geometry_changed = true;
	}
	return geometry_changed;
}

} // namespace Rml
