/**
 * @file AccessibilityContext.h
 * @brief Public API declarations for AccessibilityContext.
 */

#pragma once

#include <RmlUi/Core/Types.h>

namespace Rml {

class Context;

namespace Detail {
class ContextAccessibilityState;
}

enum class AccessibilityAnnouncementPriority { Polite, Assertive };

/// Application-facing operations for one accessible RmlUi context.
///
/// Instances are owned by AccessibilityBridge and remain valid until either
/// the corresponding RmlUi context or the bridge is destroyed.
class AccessibilityContext {
public:
	/// Return the RmlUi context represented by this accessibility interface.
/** @brief GetContext. */
	Context& GetContext() const;
	/// Attach this context to its native platform accessibility host.
	///
	/// Windows expects an HWND and requires attachment on its owning thread before the window is
	/// shown or focused.
	/// macOS expects an NSWindow*, while iOS-family platforms expect a UIWindow*; attach on the
	/// platform main thread after the macOS content view or iOS root view controller has been
	/// installed. Android expects a jobject View and a JNIEnv* in native_environment. Unix adapters
	/// are attached automatically and do not require this method. The host must outlive the attachment.
	[[nodiscard]] bool AttachPlatformHost(void* native_host, void* native_environment = nullptr);
	/// Release the native adapter before destroying its window or view. The context may be attached
	/// to a new host afterwards. Calling this when no host is attached has no effect.
/** @brief DetachPlatformHost. */
	void DetachPlatformHost();
	/// Inform the platform adapter whether this context's physical window has input focus.
/** @brief SetWindowFocus. */
	void SetWindowFocus(bool focused);
	/// Return true while assistive technology is using this context's platform adapter.
	[[nodiscard]] bool IsActive() const;
	/// Submit a transient announcement through this context's platform adapter.
	[[nodiscard]] bool Announce(StringView message,
		AccessibilityAnnouncementPriority priority = AccessibilityAnnouncementPriority::Polite);
	/// Handle queued AccessKit actions on the RmlUi thread.
	/// Call after Context::Update(). If this returns true, update the RmlUi context once more
	/// before calling Update() below so action-driven mutations are published immediately.
/** @brief ProcessPendingActions. */
	bool ProcessPendingActions();
	/// Publish incremental accessibility changes for this context.
/** @brief Update. */
	void Update();

	AccessibilityContext(const AccessibilityContext&) = delete;
	AccessibilityContext& operator=(const AccessibilityContext&) = delete;

private:
	friend class Detail::ContextAccessibilityState;

	explicit AccessibilityContext(Detail::ContextAccessibilityState& context_state) : state(&context_state) {}

	Detail::ContextAccessibilityState* state = nullptr;
};

} // namespace Rml
