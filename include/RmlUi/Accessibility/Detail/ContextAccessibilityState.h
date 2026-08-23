/**
 * @file ContextAccessibilityState.h
 * @brief Public API declarations for ContextAccessibilityState.
 */

#pragma once

#include "../AccessibilityContext.h"
#include "../ElementAccessibilityState.h"

#include <RmlUi/Core/ObserverPtr.h>
#include <RmlUi/Core/Rectangle.h>
#include <RmlUi/Core/Types.h>

#include <atomic>
#include <cstdint>
#include <mutex>
#include <optional>
#include <variant>
#include <vector>

struct accesskit_action_request;
struct accesskit_node;
struct accesskit_tree_update;

namespace Rml {

class AccessibilityBridge;
class Context;
class Element;
class ElementDocument;
class AccessibleElementDocument;

namespace Detail {

class AccessKitPlatformAdapter;

enum class InvalidState : std::uint8_t { True, Grammar, Spelling };
enum class AriaCurrent : std::uint8_t { True, Page, Step, Location, Date, Time };
enum class PopupType : std::uint8_t { Menu, Listbox, Tree, Grid, Dialog };
enum class LiveRegionPoliteness : std::uint8_t { Off, Polite, Assertive };

struct NumericValueData {
	double value = 0;
	double minimum = 0;
	double maximum = 0;
	double step = 0;
	bool operator==(const NumericValueData&) const = default;
};

struct TextSelectionData {
	AccessibilityNodeId anchor_node_id = 0;
	AccessibilityNodeId focus_node_id = 0;
	std::size_t anchor_offset = 0;
	std::size_t focus_offset = 0;
	bool operator==(const TextSelectionData&) const = default;
};

struct RelationMetadata {
	Vector<AccessibilityNodeId> labelled_by;
	Vector<AccessibilityNodeId> described_by;
	Vector<AccessibilityNodeId> controls;
	Vector<AccessibilityNodeId> owns;
};

struct TableMetadata {
	bool has_row_index : 1 = false;
	bool has_column_index : 1 = false;
	std::size_t row_index = 0;
	std::size_t column_index = 0;
	std::size_t row_count = 0;
	std::size_t column_count = 0;
};

struct NodeSnapshot {
	using RoleData = std::variant<std::monostate, NumericValueData, TextSelectionData>;

	NumericValueData& EnsureNumericData()
	{
		if (!std::holds_alternative<NumericValueData>(role_data))
			return role_data.emplace<NumericValueData>();
		return std::get<NumericValueData>(role_data);
	}
	TextSelectionData& EnsureTextSelectionData()
	{
		if (!std::holds_alternative<TextSelectionData>(role_data))
			return role_data.emplace<TextSelectionData>();
		return std::get<TextSelectionData>(role_data);
	}
	const NumericValueData& GetNumericData() const { return std::get<NumericValueData>(role_data); }
	const TextSelectionData& GetTextSelectionData() const { return std::get<TextSelectionData>(role_data); }
	bool HasNumericData() const { return std::holds_alternative<NumericValueData>(role_data); }
	bool HasTextSelectionData() const { return std::holds_alternative<TextSelectionData>(role_data); }

	AccessibilityNodeId id = 0;
	AccessibilityRole role = AccessibilityRole::None;
	String name;
	String description;
	String value;
	String placeholder;
	std::size_t level = 0;
	Rectanglef bounds;
	RoleData role_data;
	bool has_bounds : 1 = false;
	bool is_vertical : 1 = false;
	bool is_checked : 1 = false;
	bool is_disabled : 1 = false;
	bool has_required : 1 = false;
	bool is_required : 1 = false;
	bool has_read_only : 1 = false;
	bool is_read_only : 1 = false;
	bool has_invalid : 1 = false;
	InvalidState invalid_state = InvalidState::True;
	bool has_current : 1 = false;
	AriaCurrent current_state = AriaCurrent::True;
	bool has_popup : 1 = false;
	PopupType popup_type = PopupType::Menu;
	bool is_busy : 1 = false;
	bool is_modal : 1 = false;
	bool has_expanded : 1 = false;
	bool is_expanded : 1 = false;
	bool is_selected : 1 = false;
	String url;
	AccessibilityNodeId active_descendant = 0;
	RelationMetadata relations;
	bool has_live : 1 = false;
	LiveRegionPoliteness live = LiveRegionPoliteness::Off;
	bool is_live_atomic : 1 = false;
	Vector<AccessibilityNodeId> text_run_node_ids;
	std::size_t position_in_set = 0;
	std::size_t size_of_set = 0;
	TableMetadata table;
	Vector<std::uint8_t> character_lengths;
	Vector<AccessibilityNodeId> radio_group;
	Vector<AccessibilityNodeId> children;

	/// Compare only state that changes the published AccessKit node. Inactive
	/// payloads, such as bounds while has_bounds is false, are intentionally ignored.
/** @brief IsEquivalentTo. */
	bool IsEquivalentTo(const NodeSnapshot& other) const;
	accesskit_node* BuildAccessKitNode() const;
};

enum class PendingActionType {
	Focus,
	Click,
	Expand,
	Collapse,
	Decrement,
	Increment,
	SetValue,
	ReplaceSelectedText,
	SetTextSelection,
};

struct PendingAction {
	AccessibilityNodeId target = 0;
	PendingActionType type = PendingActionType::Focus;
	double numeric_value = 0;
	String text;
	AccessibilityNodeId selection_anchor_node = 0;
	AccessibilityNodeId selection_focus_node = 0;
	std::size_t selection_anchor = 0;
	std::size_t selection_focus = 0;
};

struct DirectAnnouncement {
	AccessibilityNodeId node_id = 0;
	String message;
	AccessibilityAnnouncementPriority priority = AccessibilityAnnouncementPriority::Polite;
};

class ContextAccessibilityState {
public:
	ContextAccessibilityState(
		AccessibilityBridge& owner_bridge, Context& owner_context, AccessibilityNodeId root_node_id);
	~ContextAccessibilityState();

	ContextAccessibilityState(const ContextAccessibilityState&) = delete;
	ContextAccessibilityState& operator=(const ContextAccessibilityState&) = delete;
	ContextAccessibilityState(ContextAccessibilityState&&) = delete;
	ContextAccessibilityState& operator=(ContextAccessibilityState&&) = delete;

/** @brief QueueDirtyElement. */
	void QueueDirtyElement(ElementAccessibilityState& state);
	void RemoveDirtyElement(ElementAccessibilityState& state);
/** @brief AttachPlatformHost. */
	bool AttachPlatformHost(void* native_host, void* native_environment);
	void DetachPlatformHost();
/** @brief SetWindowFocus. */
	void SetWindowFocus(bool focused);
	bool Announce(StringView message, AccessibilityAnnouncementPriority priority);
/** @brief ProcessPendingActions. */
	bool ProcessPendingActions();
	void Update();
	NodeSnapshot* FindNodeSnapshot(AccessibilityNodeId node_id);
/** @brief FindNodeSnapshot. */
	const NodeSnapshot* FindNodeSnapshot(AccessibilityNodeId node_id) const;
	bool UpdateNodeSnapshot(NodeSnapshot node, Vector<AccessibilityNodeId>& changed_node_ids);
/** @brief RemoveNodeSnapshot. */
	bool RemoveNodeSnapshot(AccessibilityNodeId node_id);
	void InitialiseAccessKit();
	void PublishAccessKitUpdate();
/** @brief AddDocument. */
	void AddDocument(ElementDocument& document);
	void RemoveDocument(ElementDocument& document);
/** @brief FindElementByNodeId. */
	Element* FindElementByNodeId(Element& element, AccessibilityNodeId node_id) const;
	AccessibilityNodeId GetFocusedNodeId() const;
/** @brief UpdateFocusedNodeId. */
	bool UpdateFocusedNodeId();
	void RefreshVisibleDocumentNodeIds();
	void LogUpdate(const Vector<AccessibilityNodeId>& changed_node_ids) const;
/** @brief BuildAccessKitInitialTree. */
	accesskit_tree_update* BuildAccessKitInitialTree();
	accesskit_tree_update* BuildAccessKitUpdate();

/** @brief HandleAccessKitActivation. */
	static accesskit_tree_update* HandleAccessKitActivation(void* userdata);
	static accesskit_tree_update* HandleAccessKitUpdate(void* userdata);
/** @brief HandleAccessKitAction. */
	static void HandleAccessKitAction(accesskit_action_request* request, void* userdata);
/** @brief HandleAccessKitDeactivation. */
	static void HandleAccessKitDeactivation(void* userdata);

	AccessibilityBridge& bridge;
	Context& context;
	AccessibilityContext public_interface;
	AccessibilityNodeId window_node_id = 0;

	Vector<ObserverPtr<Element>> documents;
	ElementAccessibilityState* dirty_head = nullptr;

	mutable std::mutex snapshot_mutex;
	Vector<NodeSnapshot> node_snapshots;
	Vector<AccessibilityNodeId> pending_node_update_ids;
	Vector<AccessibilityNodeId> removed_node_ids;
	Vector<AccessibilityNodeId> document_node_ids;
	std::optional<DirectAnnouncement> pending_direct_announcement;
	Vector<AccessibilityNodeId> published_document_node_ids;
	AccessibilityNodeId published_direct_announcement_node_id = 0;
	AccessibilityNodeId focused_node_id = 0;
	bool direct_announcement_update_built = false;

	std::mutex pending_action_mutex;
	Vector<PendingAction> pending_actions;
	Vector<PendingAction> processing_actions;

	UniquePtr<AccessKitPlatformAdapter> platform_adapter;
	std::atomic_bool accesskit_active = false;
	bool window_focused = false;
};

} // namespace Detail
} // namespace Rml
