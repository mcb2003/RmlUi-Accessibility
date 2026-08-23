/**
 * @file AccessibleElement.h
 * @brief Public API declarations for AccessibleElement.
 */

#pragma once

#include "AccessibleElementAdapter.h"
#include "DocumentAccessibilityState.h"

#if defined(__clang__) || defined(__GNUC__)
	#pragma GCC diagnostic push
	#pragma GCC diagnostic ignored "-Wshadow"
#endif

#include <RmlUi/Core/Element.h>
#include <RmlUi/Core/ElementDocument.h>

#if defined(__clang__) || defined(__GNUC__)
	#pragma GCC diagnostic pop
#endif

namespace Rml {

namespace Detail {
class ContextAccessibilityState;
}

/// Selects whether a document behaves as an application surface or exposes a
/// synthesized read-only text stream for screen-reader document navigation.
enum class AccessibilityPresentationMode { Application, Document };

/// Accessible implementation of RmlUi's generic Element.
/// Derive application-specific semantic elements from this class when they do
/// not require the behavior of a more specialized RmlUi element type.
class AccessibleElement : public AccessibleElementAdapter<Element> {
public:
	RMLUI_RTTI_DefineWithParent(AccessibleElement, AccessibleElementAdapter<Element>)

	using AccessibleElementAdapter<Element>::AccessibleElementAdapter;
};

/// Accessible document root installed for the `body` tag by AccessibilityBridge.
/// Custom document instancers must derive from this class to participate in
/// automatic lifecycle tracking and document-local reconciliation.
class AccessibleElementDocument : public AccessibleElementAdapter<ElementDocument> {
public:
	RMLUI_RTTI_DefineWithParent(AccessibleElementDocument, AccessibleElementAdapter<ElementDocument>)

/** @brief AccessibleElementDocument. */
	explicit AccessibleElementDocument(const String& element_tag);
	~AccessibleElementDocument() override;

	/// Return the mode selected by the document's `data-a11y-presentation`
	/// attribute. Application mode is used for missing or unrecognized values.
	[[nodiscard]] AccessibilityPresentationMode GetPresentationMode() const;

protected:
	void OnAttributeChange(const ElementAttributes& changed_attributes) override;

private:
	friend class AccessibilityBridge;
	friend class ElementAccessibilityState;
	friend class Detail::ContextAccessibilityState;

/** @brief RebuildAccessibilityRelations. */
	void RebuildAccessibilityRelations();
	void ClearAccessibilityRelations();
/** @brief CollectChangedTextElements. */
	void CollectChangedTextElements(Vector<Element*>& affected_elements);
	bool CollectChangedGeometry(Vector<AccessibilityNodeId>& changed_node_ids);

	DocumentAccessibilityState& GetDocumentAccessibilityState() { return document_accessibility_state; }
	const DocumentAccessibilityState& GetDocumentAccessibilityState() const { return document_accessibility_state; }

	DocumentAccessibilityState document_accessibility_state;
};

} // namespace Rml
