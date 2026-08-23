/**
 * @file AccessibilityBridge.h
 * @brief Public API declarations for AccessibilityBridge.
 */

#pragma once

#include "AccessibilityContext.h"
#include "Detail/ContextAccessibilityState.h"

#if defined(__clang__) || defined(__GNUC__)
	#pragma GCC diagnostic push
	#pragma GCC diagnostic ignored "-Wshadow"
#endif

#include <RmlUi/Core/ElementInstancer.h>
#include <RmlUi/Core/Plugin.h>

#if defined(__clang__) || defined(__GNUC__)
	#pragma GCC diagnostic pop
#endif

namespace Rml {

class AccessibleElementDocument;
class Context;
class DocumentAccessibilityState;

/// Called from an arbitrary platform thread when pending actions need main-thread processing.
/// The callback must be thread-safe and must only wake the host event loop; it must not call RmlUi
/// or dereference the accessibility context from the callback thread. It must not throw exceptions.
using AccessibilityWakeCallback = Function<void(AccessibilityContext*)>;

class AccessibilityBridge : public Plugin {
public:
	/// Construct and register the accessibility plugin.
	/// Create the bridge after RmlUi initialization and before creating contexts. Keep it alive
	/// through RmlUi shutdown so plugin lifecycle notifications can detach all accessible state.
/** @brief AccessibilityBridge. */
	explicit AccessibilityBridge(AccessibilityWakeCallback wake_callback = {});
	~AccessibilityBridge() override;

	AccessibilityBridge(const AccessibilityBridge&) = delete;
	AccessibilityBridge& operator=(const AccessibilityBridge&) = delete;

	/// Register an accessibility-aware element instancer for an exact RmlUI tag.
	/// The bridge retains the instancer for RmlUI's required lifetime.
/** @brief RegisterElementInstancer. */
	void RegisterElementInstancer(const String& tag, ElementInstancer& instancer);
	/// Register the complete set of opt-in HTML-like semantic tags.
	/// Applications may call this convenience method or register only the tags they use.
/** @brief RegisterStandardElementSemantics. */
	void RegisterStandardElementSemantics();
	template <typename ElementType>
	void RegisterElement(const String& tag)
	{
		auto instancer = MakeUnique<ElementInstancerGeneric<ElementType>>();
		RegisterElementInstancer(tag, *instancer);
		owned_element_instancers.push_back(std::move(instancer));
	}
	/// Find the bridge-owned accessibility interface for a tracked RmlUi context.
	/// The returned pointer remains valid until the context or bridge is destroyed.
	[[nodiscard]] AccessibilityContext* GetAccessibilityContext(Context& context);
	[[nodiscard]] const AccessibilityContext* GetAccessibilityContext(const Context& context) const;
	/// Returns true while any context's platform accessibility adapter is active.
	[[nodiscard]] bool IsActive() const;

	int GetEventClasses() override;
	void OnContextCreate(Context* context) override;
	void OnContextDestroy(Context* context) override;
	void OnDocumentLoad(ElementDocument* loaded_document) override;
	void OnDocumentUnload(ElementDocument* unloaded_document) override;
	void OnElementDestroy(Element* destroyed_element) override;
	void OnShutdown() override;

private:
	friend class AccessibilityContext;
	friend class Detail::ContextAccessibilityState;
	friend class DocumentAccessibilityState;
	friend class ElementAccessibilityState;
	friend class AccessibleElementDocument;

/** @brief GetContextState. */
	Detail::ContextAccessibilityState* GetContextState(Context& context);
	const Detail::ContextAccessibilityState* GetContextState(const Context& context) const;
/** @brief DetachAllContexts. */
	void DetachAllContexts();
	void RestoreRegisteredElementInstancers();

	struct RegisteredElementInstancer {
		String tag;
		ElementInstancer* previous = nullptr;
	};
	Vector<UniquePtr<ElementInstancer>> owned_element_instancers;
	Vector<RegisteredElementInstancer> element_instancer_registrations;
	bool element_instancers_restored = false;

	// RmlUi lifecycle and globally unique identity state.
	StableUnorderedMap<Context*, Detail::ContextAccessibilityState> context_states;
	AccessibilityNodeId next_node_id = 1;

	// Host and platform adapter state.
	AccessibilityWakeCallback wake_callback;
};

} // namespace Rml
