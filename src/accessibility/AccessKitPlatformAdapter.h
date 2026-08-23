/**
 * @file AccessKitPlatformAdapter.h
 * @brief Public API declarations for AccessKitPlatformAdapter.
 */

#pragma once

namespace Rml::Detail {

class ContextAccessibilityState;

/// Owns the native AccessKit adapter for one RmlUi context while keeping
/// platform headers and lifecycle details out of the retained tree state.
class AccessKitPlatformAdapter {
public:
	explicit AccessKitPlatformAdapter(ContextAccessibilityState& owner_state) : state(owner_state) {}
	~AccessKitPlatformAdapter();

	AccessKitPlatformAdapter(const AccessKitPlatformAdapter&) = delete;
	AccessKitPlatformAdapter& operator=(const AccessKitPlatformAdapter&) = delete;

/** @brief Attach. */
	bool Attach(void* native_host = nullptr, void* native_environment = nullptr);
	void Detach();
	void SetWindowFocus(bool focused);
/** @brief UpdateIfActive. */
	void UpdateIfActive();
	bool IsAttached() const { return adapter != nullptr; }

private:
	ContextAccessibilityState& state;
	void* adapter = nullptr;
};

} // namespace Rml::Detail
