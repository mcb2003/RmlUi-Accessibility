/**
 * @file DocumentAccessibilityState.h
 * @brief Public API declarations for DocumentAccessibilityState.
 */

#pragma once

#include "ElementAccessibilityState.h"

#include <RmlUi/Core/ObserverPtr.h>

#include <cstddef>
#include <cstdint>
#include <deque>
#include <limits>
#include <variant>

namespace Rml {

class Element;
class ElementText;
namespace Detail {
class ContextAccessibilityState;
}

enum class AccessibilityRelationType { LabelledBy, DescribedBy, Label, Controls, Owns };

struct AccessibilityRelation;

struct AccessibilityRelationLink {
	// Intrusive pointer-to-pointer linkage supports constant-time unlinking
	// from both relation-source and relation-target lists.
	AccessibilityRelation** previous_next = nullptr;
	AccessibilityRelation* next = nullptr;
};

struct AccessibilityRelationSource {
/** @brief AccessibilityRelationSource. */
	explicit AccessibilityRelationSource(Element& source_element);

	ObserverPtr<Element> element;
	AccessibilityRelation* dependents_head = nullptr;
	std::uint64_t propagation_generation = 0;
};

struct AccessibilityRelation {
	AccessibilityRelation(AccessibilityRelationType relation_type, AccessibilityRelationSource* relation_source,
		ElementAccessibilityState* relation_target, std::size_t relation_slot_index) :
		type(relation_type), source(relation_source), target(relation_target), slot_index(relation_slot_index)
	{}

	AccessibilityRelation(const AccessibilityRelation&) = delete;
	AccessibilityRelation& operator=(const AccessibilityRelation&) = delete;
	AccessibilityRelation(AccessibilityRelation&&) = delete;
	AccessibilityRelation& operator=(AccessibilityRelation&&) = delete;

	AccessibilityRelationType type;
	AccessibilityRelationSource* source = nullptr;
	ElementAccessibilityState* target = nullptr;
	AccessibilityRelationLink source_link;
	AccessibilityRelationLink target_link;
	std::size_t slot_index = 0;
};

// A live relation or the index of the next free slot. The deque gives live
// relation objects stable addresses while the free-list reuses released slots.
using AccessibilityRelationSlot = std::variant<std::size_t, AccessibilityRelation>;

struct TrackedAccessibilityTextElement {
	ObserverPtr<Element> element;
	String text;
};

/// Document-scoped ownership and reconciliation state.
///
/// This augments, rather than derives from, the document root's ordinary
/// ElementAccessibilityState. Element semantics remain element-owned while
/// registries, relations, and bulk document teardown remain document-owned.
/// Dirty queuing, snapshots, focus, and publication are context-owned.
class DocumentAccessibilityState {
public:
	DocumentAccessibilityState() = default;

	DocumentAccessibilityState(const DocumentAccessibilityState&) = delete;
	DocumentAccessibilityState& operator=(const DocumentAccessibilityState&) = delete;

private:
	friend class AccessibilityBridge;
	friend class AccessibleElementDocument;
	friend class ElementAccessibilityState;
	friend class Detail::ContextAccessibilityState;

/** @brief FindElementState. */
	ElementAccessibilityState* FindElementState(Element& element);
	const ElementAccessibilityState* FindElementState(const Element& element) const;
/** @brief RegisterElementState. */
	void RegisterElementState(ElementAccessibilityState& state);
	void UnregisterElementState(ElementAccessibilityState& state);
/** @brief TrackTextElement. */
	void TrackTextElement(ElementText& element);
	void UntrackTextElement(ElementText& element);
	void InvalidateRadioGroups() { radio_groups_dirty = true; }
/** @brief CreateRelation. */
	void CreateRelation(AccessibilityRelationType type, Element& source, ElementAccessibilityState& target);
/** @brief DestroyRelation. */
	void DestroyRelation(AccessibilityRelation& relation);
	void DestroyRelations(ElementAccessibilityState& target);
/** @brief RemoveRelationSource. */
	void RemoveRelationSource(Element* source_element, bool invalidate_dependents);
	void InvalidateDependents(Element& changed_element, bool include_descendant_sources);
/** @brief InvalidateRelationSource. */
	void InvalidateRelationSource(AccessibilityRelationSource& source);
	void ResolveRelations(ElementAccessibilityState& target);
/** @brief ResolveNativeLabelRelations. */
	void ResolveNativeLabelRelations(Element& element);
	void BindSubtree(Element& element);
/** @brief UnbindSubtree. */
	void UnbindSubtree(Element& element);
	void ReconcileAccessibleSubtree(Element& element,
		Vector<Element*>& affected_elements, Vector<AccessibilityNodeId>& inaccessible_node_ids);

	Detail::ContextAccessibilityState* context_state = nullptr;
	Vector<ElementAccessibilityState*> bound_elements;
	UnorderedMap<Element*, ElementAccessibilityState*> element_states;
	Vector<TrackedAccessibilityTextElement> tracked_text_elements;
	std::deque<AccessibilityRelationSlot> relation_slots;
	StableUnorderedMap<Element*, AccessibilityRelationSource> relation_sources;
	std::size_t first_free_relation_slot = std::numeric_limits<std::size_t>::max();
	std::uint64_t relation_propagation_generation = 0;
	bool accessibility_relations_dirty = false;
	bool radio_groups_dirty = false;
	String observed_title;
};

} // namespace Rml
