/**
 * @file application.hpp
 * @brief Public API declarations for application.
 */

#pragma once

#include <SDL3/SDL.h>

#if defined(__clang__) || defined(__GNUC__)
    #pragma GCC diagnostic push
    #pragma GCC diagnostic ignored "-Wshadow"
#endif

#include <RmlUi/Core.h>

#include "RmlUi_Platform_SDL.h"
#include "RmlUi_Renderer_SDL_GPU.h"
#include <RmlUi/Accessibility/AccessibilityBridge.h>

#if defined(__clang__) || defined(__GNUC__)
    #pragma GCC diagnostic pop
#endif

#include <optional>

class Application : private Rml::EventListener {
public:
/** @brief Application. */
    explicit Application(bool enable_multi_context_test = false);
    ~Application();

    Application(const Application&) = delete;
    Application& operator=(const Application&) = delete;
    Application(Application&&) = delete;
    Application& operator=(Application&&) = delete;

    [[nodiscard]] bool IsReady() const noexcept;
    [[nodiscard]] SDL_AppResult OnEvent(SDL_Event& event);
    [[nodiscard]] SDL_AppResult OnUpdate();
    [[nodiscard]] SDL_AppResult OnRender();

private:
    void ProcessEvent(Rml::Event& event) override;
/** @brief WakeAccessibility. */
    void WakeAccessibility(Rml::AccessibilityContext* accessibility_context);
    [[nodiscard]] bool CreateWindowAndGpuDevice();
    [[nodiscard]] bool InitialiseRmlUi();
    [[nodiscard]] bool LoadExampleDocument();
    [[nodiscard]] bool LoadMultiContextTestDocument(int width, int height);
/** @brief Shutdown. */
    void Shutdown();

    SDL_Window* window_ = nullptr;
    SDL_GPUDevice* gpu_device_ = nullptr;
    Uint32 accessibility_event_type_ = 0;
    Rml::Context* context_ = nullptr;
    Rml::AccessibilityContext* accessibility_context_ = nullptr;
    Rml::Context* test_context_ = nullptr;
    Rml::AccessibilityContext* test_accessibility_context_ = nullptr;
    Rml::ObserverPtr<Rml::Element> document_;
    Rml::ObserverPtr<Rml::Element> overlay_document_;
    Rml::ObserverPtr<Rml::Element> test_document_;
    std::optional<SystemInterface_SDL> system_interface_;
    std::optional<RenderInterface_SDL_GPU> render_interface_;
    std::optional<Rml::AccessibilityBridge> accessibility_bridge_;
    bool alternate_content_visible_ = false;
    bool visibility_content_visible_ = true;
    bool radio_group_member_visible_ = true;
    bool relation_content_alternate_ = false;
    bool overlay_document_in_front_ = true;
    bool test_context_content_changed_ = false;
    bool enable_multi_context_test_ = false;
    unsigned int status_update_count_ = 0;
    enum class State {
        Uninitialised,
        WindowCreated,
        GpuDeviceCreated,
        GpuWindowClaimed,
        RmlUiInitialised,
        Ready,
    } state_ = State::Uninitialised;
};
