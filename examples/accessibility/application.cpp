#include "application.hpp"
#include <RmlUi/Accessibility/AccessibleElementFormControlInput.h>
#include <RmlUi/Accessibility/AccessibleElementFormControlTextArea.h>
#include <RmlUi/Accessibility/AccessibleElementSemantic.h>

#include <RmlUi/Core/ElementText.h>
#include <RmlUi/Core/Input.h>

#include <string>

namespace {

class MediaControlElement : public Rml::Element {
public:
    RMLUI_RTTI_DeclareWithParent(MediaControlElement, Rml::Element)

    explicit MediaControlElement(const Rml::String& element_tag) : Element(element_tag) {}
};

RMLUI_RTTI_Define(MediaControlElement)

class AccessibleMediaControl : public Rml::AccessibleElementAdapter<MediaControlElement> {
public:
    RMLUI_RTTI_DeclareWithParent(
        AccessibleMediaControl, Rml::AccessibleElementAdapter<MediaControlElement>)

    explicit AccessibleMediaControl(const Rml::String& element_tag) : AccessibleElementAdapter(element_tag)
    {
        SetAccessibilityRole("button");
    }
};

RMLUI_RTTI_Define(AccessibleMediaControl)

class AccessibleSearchInput : public Rml::AccessibleElementFormControlInput {
public:
    RMLUI_RTTI_DeclareWithParent(AccessibleSearchInput, Rml::AccessibleElementFormControlInput)

    explicit AccessibleSearchInput(const Rml::String& element_tag) : AccessibleElementFormControlInput(element_tag) {}
};

RMLUI_RTTI_Define(AccessibleSearchInput)

class DisclosureElement : public Rml::Element, public Rml::EventListener {
public:
    RMLUI_RTTI_DeclareWithParent(DisclosureElement, Rml::Element)

    explicit DisclosureElement(const Rml::String& element_tag) : Element(element_tag) {
        SetProperty(Rml::PropertyId::TabIndex, Rml::Property(Rml::Style::TabIndex::Auto));
        SetAttribute("aria-expanded", false);
        AddEventListener(Rml::EventId::Click, this, false);
        AddEventListener(Rml::EventId::Keydown, this, false);
    }

    ~DisclosureElement() override {
        RemoveEventListener(Rml::EventId::Click, this, false);
        RemoveEventListener(Rml::EventId::Keydown, this, false);
    }

    void ProcessEvent(Rml::Event& event) override {
        if (event.GetPhase() != Rml::EventPhase::Target)
            return;

        const bool activate = event == Rml::EventId::Click ||
            (event == Rml::EventId::Keydown &&
                (event.GetParameter<int>("key_identifier", 0) == Rml::Input::KI_RETURN ||
                    event.GetParameter<int>("key_identifier", 0) == Rml::Input::KI_SPACE));
        if (!activate)
            return;

        const bool expanded = !GetAttribute<bool>("aria-expanded", false);
        SetAttribute("aria-expanded", expanded);
        if (Rml::Element* details = GetParentNode()) {
            if (expanded)
                details->SetAttribute("open", true);
            else
                details->RemoveAttribute("open");
        }
        event.StopPropagation();
    }
};

RMLUI_RTTI_Define(DisclosureElement)

class AccessibleDisclosureElement : public Rml::AccessibleElementAdapter<DisclosureElement> {
public:
    RMLUI_RTTI_DeclareWithParent(
        AccessibleDisclosureElement, Rml::AccessibleElementAdapter<DisclosureElement>)

    explicit AccessibleDisclosureElement(const Rml::String& element_tag) : AccessibleElementAdapter(element_tag) {
        SetAccessibilityRole("disclosure-triangle");
    }
};

RMLUI_RTTI_Define(AccessibleDisclosureElement)

constexpr auto hello_world_document = R"RML(
<rml>
<head>
    <title>RmlUi Accessibility Example</title>
    <style>
        body {
            display: flex;
            width: 100%;
            height: 100%;
            align-items: center;
            justify-content: center;
            flex-direction: column;
            margin: 0;
            background-color: #111827;
            color: #f9fafb;
            font-family: RmlUi;
        }

        h1 {
            padding: 24px 32px;
            border: 2px #60a5fa;
            border-radius: 8px;
            font-size: 42px;
            tab-index: auto;
        }

        button {
            margin-top: 24px;
            padding: 14px 24px;
            border: 2px #60a5fa;
            border-radius: 6px;
            background-color: #1f2937;
            color: #f9fafb;
            font-size: 22px;
            tab-index: auto;
        }

        button:focus {
            border-color: #fbbf24;
            background-color: #374151;
        }

        input.input-button {
            margin: 8px;
            padding: 14px 24px;
            border: 2px #60a5fa;
            border-radius: 6px;
            background-color: #1f2937;
            color: #f9fafb;
            font-size: 22px;
            tab-index: auto;
        }

        input.input-button:focus {
            border-color: #fbbf24;
            background-color: #374151;
        }

        .button-grid {
            display: flex;
            max-width: 960px;
            align-items: center;
            justify-content: center;
            flex-wrap: wrap;
        }

        .button-grid button {
            margin: 8px;
        }

        .checkbox-row {
            display: flex;
            align-items: center;
            margin-top: 20px;
            font-size: 22px;
        }

        input.checkbox {
            width: 28px;
            height: 28px;
            margin-right: 12px;
            border: 2px #60a5fa;
            border-radius: 4px;
            background-color: #1f2937;
        }

        input.checkbox:checked {
            background-color: #60a5fa;
        }

        input.checkbox:focus {
            border-color: #fbbf24;
        }

        .text-field-row {
            display: flex;
            align-items: center;
            margin-top: 20px;
            font-size: 22px;
        }

        .text-field-label {
            margin-right: 12px;
        }

        .field-description {
            margin-left: 12px;
            color: #bfdbfe;
            font-size: 18px;
        }

        input.text-field {
            width: 320px;
            padding: 12px 16px;
            border: 2px #60a5fa;
            border-radius: 6px;
            background-color: #1f2937;
            color: #f9fafb;
            font-size: 22px;
        }

        input.text-field:focus {
            border-color: #fbbf24;
            background-color: #374151;
        }

        .text-area-row {
            display: flex;
            align-items: flex-start;
            margin-top: 20px;
            font-size: 22px;
        }

        .text-area-label {
            margin-top: 12px;
            margin-right: 12px;
        }

        textarea.text-area {
            width: 320px;
            height: 96px;
            padding: 12px 16px;
            border: 2px #60a5fa;
            border-radius: 6px;
            background-color: #1f2937;
            color: #f9fafb;
            font-size: 22px;
        }

        textarea.text-area:focus {
            border-color: #fbbf24;
            background-color: #374151;
        }

        .select-row {
            display: flex;
            align-items: center;
            margin-top: 20px;
            font-size: 22px;
        }

        .select-label {
            margin-right: 12px;
        }

        select {
            width: 260px;
            height: 52px;
            border: 2px #60a5fa;
            border-radius: 6px;
            background-color: #1f2937;
            color: #f9fafb;
            font-size: 22px;
        }

        select:focus {
            border-color: #fbbf24;
            background-color: #374151;
        }

        select selectvalue {
            width: auto;
            height: 28px;
            margin-right: 42px;
            padding: 10px 14px;
        }

        select selectarrow {
            width: 42px;
            height: 52px;
            background-color: #2563eb;
        }

        select selectarrow:checked {
            background-color: #1d4ed8;
        }

        select selectbox {
            width: 256px;
            margin-left: -2px;
            padding: 4px 0;
            border: 2px #60a5fa;
            border-radius: 6px;
            background-color: #1f2937;
        }

        select selectbox option {
            width: auto;
            padding: 9px 14px;
        }

        select selectbox option:hover,
        select selectbox option:checked {
            background-color: #2563eb;
        }

        .range-row {
            display: flex;
            align-items: center;
            margin-top: 20px;
            font-size: 22px;
        }

        .range-label {
            margin-right: 12px;
        }

        input.range {
            width: 320px;
            height: 32px;
            tab-index: auto;
        }

        input.range slidertrack {
            height: 18px;
            margin-top: 5px;
            border: 2px #60a5fa;
            border-radius: 9px;
            background-color: #1f2937;
        }

        input.range:focus slidertrack {
            border-color: #fbbf24;
            background-color: #374151;
        }

        input.range sliderprogress {
            height: 8px;
            margin-top: 5px;
            border-radius: 4px;
            background-color: #2563eb;
        }

        input.range sliderbar {
            width: 24px;
            height: 24px;
            margin-top: -3px;
            margin-right: -10px;
            margin-left: -10px;
            border: 2px #f9fafb;
            border-radius: 12px;
            background-color: #2563eb;
        }

        input.range sliderarrowdec,
        input.range sliderarrowinc {
            width: 20px;
            height: 20px;
            margin-top: 6px;
            border: 2px #60a5fa;
            border-radius: 4px;
            background-color: #1f2937;
        }

        input.range sliderarrowdec:active,
        input.range sliderarrowinc:active {
            background-color: #2563eb;
        }

        .progress-row {
            display: flex;
            align-items: center;
            margin-top: 16px;
            font-size: 22px;
        }

        .progress-label {
            margin-right: 12px;
        }

        progress.loading-progress {
            width: 320px;
            height: 24px;
            border: 2px #60a5fa;
            border-radius: 6px;
            background-color: #1f2937;
        }

        progress.loading-progress fill {
            background-color: #2563eb;
        }

        .radio-group {
            display: flex;
            align-items: center;
            margin-top: 16px;
            font-size: 22px;
        }

        .radio-group-title {
            margin-right: 16px;
        }

        tabset {
            width: 760px;
            margin-top: 20px;
        }

        tabset tabs {
            display: flex;
        }

        tabset tab {
            margin-right: 8px;
            padding: 8px 16px;
            background-color: #1f2937;
            tab-index: auto;
        }

        tabset tab:selected {
            background-color: #2563eb;
        }

        tabset panel {
            padding: 12px;
            background-color: #1f2937;
        }

        .radio-option {
            display: flex;
            align-items: center;
            margin-right: 16px;
        }

        input.radio {
            width: 24px;
            height: 24px;
            margin-right: 8px;
            border: 2px #60a5fa;
            border-radius: 12px;
            background-color: #1f2937;
            tab-index: auto;
        }

        input.radio:checked {
            border-width: 6px;
            background-color: #60a5fa;
        }

        input.radio:focus {
            border-color: #fbbf24;
        }

        p {
            margin-top: 16px;
            font-size: 24px;
        }

        #live-status {
            min-height: 29px;
            margin-top: 16px;
            color: #bfdbfe;
            font-size: 22px;
        }

        #visibility-content {
            display: flex;
            align-items: center;
        }

        #visibility-content p,
        #visibility-content button {
            margin: 8px;
        }

        .accessibility-hidden-text {
            display: none;
        }

        .accessibility-image {
            width: 64px;
            height: 48px;
            margin: 8px;
            background-color: #334455;
        }
    </style>
</head>
<body data-a11y-presentation="application">
    <h1 id="greeting">Hello world</h1>
    <img id="accessibility-image" class="accessibility-image" src="assets/accessibility-image.svg"
         alt="A decorative blue panel" />
    <img id="decorative-image" class="accessibility-image" src="assets/accessibility-image.svg" alt="" />
    <a id="accessibility-link" href="#">Read the accessibility notes</a>
    <ul id="accessibility-list">
        <li>First accessibility item</li>
        <li>Second accessibility item</li>
    </ul>
    <hr id="accessibility-separator" />
    <table id="accessibility-table">
        <caption>Accessibility controls</caption>
        <thead><tr><th scope="col">Setting</th><th scope="col">State</th></tr></thead>
        <tbody><tr><td>Spatial audio</td><td>Enabled</td></tr></tbody>
    </table>
    <main id="accessibility-main">
        <section id="accessibility-section">
            <figure><figcaption></figcaption></figure>
        </section>
    </main>
    <details id="accessibility-details">
        <summary id="accessibility-summary" aria-label="Advanced options"></summary>
    </details>
    <button id="metadata-required" aria-label="Required setting" aria-required="true"></button>
    <button id="metadata-invalid" aria-label="Invalid setting" aria-invalid="grammar"></button>
    <button id="metadata-popup" aria-label="Popup setting" aria-haspopup="dialog"></button>
    <a id="metadata-current" href="#current" aria-label="Current page" aria-current="page"></a>
    <div id="metadata-modal" role="group" aria-label="Busy modal" aria-busy="true" aria-modal="true"></div>
    <media-control id="custom-media-control" aria-label="Custom media control"></media-control>
    <search-input id="custom-search-input" type="text" role="text-input"
                  aria-label="Custom search input"></search-input>
    <input id="metadata-range" type="range" aria-label="ARIA volume" aria-valuenow="42" aria-valuemin="10" aria-valuemax="90" aria-valuetext="Forty two percent" />
    <input id="metadata-readonly" type="text" aria-label="Read only value" aria-readonly="true" />
    <div id="dynamic-content" role="group" aria-label="Dynamic content"></div>
    <div class="checkbox-row">
        <input id="spatial-audio" type="checkbox" class="checkbox"
               aria-labelledby="spatial-audio-label" aria-describedby="spatial-audio-description" />
        <span id="spatial-audio-label">Enable spatial audio</span>
        <span id="spatial-audio-description" class="field-description">Adds directional sound cues</span>
    </div>
    <div class="text-field-row">
        <label id="player-name-label" class="text-field-label" for="player-name">Player name</label>
        <input id="player-name" type="text" class="text-field" aria-describedby="player-name-description"
               placeholder="Enter player name" />
        <span id="player-name-description" class="field-description">Used in multiplayer</span>
    </div>
    <div class="text-field-row">
        <label id="player-password-label" class="text-field-label" for="player-password">Password</label>
        <input id="player-password" type="password" class="text-field"
               aria-describedby="player-password-description" placeholder="Enter password" />
        <span id="player-password-description" class="field-description">Used to sign in</span>
    </div>
    <div class="text-area-row">
        <label id="notes-label" class="text-area-label" for="notes">Notes</label>
        <textarea id="notes" class="text-area" rows="3" cols="24"
                  aria-describedby="notes-description" placeholder="Enter notes" />
        <span id="notes-description" class="field-description">Optional gameplay notes</span>
    </div>
    <div class="select-row">
        <label class="select-label" for="difficulty">Difficulty</label>
        <select id="difficulty" aria-describedby="difficulty-description">
            <option value="story">Story</option>
            <option value="normal" selected>Normal</option>
            <option value="hard">Hard</option>
        </select>
        <span id="difficulty-description" class="field-description">Changes enemy strength</span>
    </div>
    <tabset id="game-tabs">
        <tab>Overview</tab>
        <panel><p id="overview-panel-text">Overview panel content</p></panel>
        <tab>Controls</tab>
        <panel><p id="controls-panel-text">Controls panel content</p></panel>
    </tabset>
    <div class="range-row">
        <label class="range-label" for="master-volume">Master volume</label>
        <input id="master-volume" type="range" class="range" min="0" max="100" step="10" value="40"
               aria-describedby="master-volume-description" />
        <span id="master-volume-description" class="field-description">Controls overall game volume</span>
    </div>
    <div class="progress-row">
        <label class="progress-label" for="loading-progress">Loading progress</label>
        <progress id="loading-progress" class="loading-progress" value="25" max="100"
                  aria-describedby="loading-progress-description" />
        <span id="loading-progress-description" class="field-description">Current level loading completion</span>
    </div>
    <div class="radio-group" role="radio-group" aria-labelledby="audio-output-label">
        <span id="audio-output-label" class="radio-group-title">Audio output</span>
        <label class="radio-option"><input id="audio-output-stereo" type="radio" class="radio"
               name="audio-output" value="stereo" checked />Stereo</label>
        <label class="radio-option"><input id="audio-output-headphones" type="radio" class="radio"
               name="audio-output" value="headphones" />Headphones</label>
        <label class="radio-option"><input id="audio-output-surround" type="radio" class="radio"
               name="audio-output" value="surround" />Surround</label>
    </div>
    <div id="live-status" role="status" aria-live="polite" aria-atomic="true"></div>
    <div id="visibility-content">
        <p>Visible details<span class="accessibility-hidden-text"> hidden words</span></p>
        <button>Nested action</button>
    </div>
    <div class="button-grid">
        <input id="input-button" type="button" class="input-button" value="Input button" />
        <input id="submit-button" type="submit" class="input-button" value="Submit button" />
        <button id="toggle-presentation-button">Use document mode</button>
        <button id="visibility-button">Hide details</button>
        <button id="hide-document-button">Hide interface</button>
        <button id="status-button">Announce status</button>
        <button id="direct-announcement-button">Direct announcement</button>
        <button id="relation-button" aria-controls="dynamic-content">Change labels</button>
        <button id="progress-button">Advance loading</button>
        <button id="dynamic-content-button">Change content</button>
    </div>
</body>
</rml>
)RML";

constexpr auto overlay_document = R"RML(
<rml>
<head>
    <title>Accessibility Overlay</title>
    <style>
        body {
            position: absolute;
            right: 24px;
            top: 24px;
            padding: 16px;
            background: #1f2937;
            color: #f9fafb;
            font-family: RmlUi;
        }
        button {
            tab-index: auto;
        }
    </style>
</head>
<body>
    <h2>Overlay heading</h2>
    <button>Overlay action</button>
</body>
</rml>
)RML";

constexpr auto multi_context_test_document = R"RML(
<rml>
<head>
    <title>Secondary Accessibility Context</title>
    <style>
        body {
            font-family: RmlUi;
        }
        button {
            tab-index: auto;
        }
    </style>
</head>
<body>
    <h1 id="secondary-heading">Secondary context content</h1>
    <button id="secondary-action">Change secondary content</button>
    <button id="secondary-announcement">Announce from secondary context</button>
</body>
</rml>
)RML";

[[nodiscard]] std::string AssetPath(const char* relative_path) {
    const char* base_path = SDL_GetBasePath();
    return std::string{base_path != nullptr ? base_path : ""} + relative_path;
}

} // namespace

Application::Application(bool enable_multi_context_test) :
    enable_multi_context_test_(enable_multi_context_test) {
    if (!CreateWindowAndGpuDevice()) {
        return;
    }

    if (!InitialiseRmlUi()) {
        return;
    }

    state_ = State::Ready;
}

Application::~Application() {
    Shutdown();
}

bool Application::IsReady() const noexcept {
    return state_ == State::Ready;
}

SDL_AppResult Application::OnEvent(SDL_Event& event) {
    if (event.type == accessibility_event_type_) {
        // The wake event only brings the application back to its iterate loop.
        // Actions are drained after all input has been dispatched and RmlUi has
        // updated its controls, immediately before the accessibility snapshot
        // is published.
        return SDL_APP_CONTINUE;
    }

    if (!IsReady()) {
        return SDL_APP_FAILURE;
    }

    if (event.type == SDL_EVENT_QUIT || event.type == SDL_EVENT_WINDOW_CLOSE_REQUESTED) {
        return SDL_APP_SUCCESS;
    }

    if (event.type == SDL_EVENT_WINDOW_FOCUS_GAINED) {
        accessibility_context_->SetWindowFocus(true);
    } else if (event.type == SDL_EVENT_WINDOW_FOCUS_LOST) {
        accessibility_context_->SetWindowFocus(false);
    }

    if (event.type == SDL_EVENT_KEY_DOWN && !event.key.repeat) {
        if (event.key.key == SDLK_F4 && document_) {
            auto* document = rmlui_dynamic_cast<Rml::ElementDocument*>(document_.get());
            document_ = nullptr;
            document->Close();
            SDL_Log("Accessibility example document unloaded; press F5 to load a replacement");
            return SDL_APP_CONTINUE;
        }

        if (event.key.key == SDLK_F5 && !document_) {
            if (!LoadExampleDocument()) {
                return SDL_APP_FAILURE;
            }
            SDL_Log("Accessibility example replacement document loaded");
            return SDL_APP_CONTINUE;
        }

        if (event.key.key == SDLK_F6 && document_) {
            Rml::Element* surround = document_->GetElementById("audio-output-surround");
            if (surround == nullptr) {
                SDL_Log("Could not find the accessibility example radio-group member");
                return SDL_APP_FAILURE;
            }

            radio_group_member_visible_ = !radio_group_member_visible_;
            if (radio_group_member_visible_) {
                surround->RemoveProperty("display");
            } else {
                surround->SetProperty("display", "none");
            }
            SDL_Log("Accessibility example radio-group member %s",
                    radio_group_member_visible_ ? "shown" : "hidden");
            return SDL_APP_CONTINUE;
        }

        if (event.key.key == SDLK_F7) {
            if (overlay_document_) {
                auto* overlay = rmlui_dynamic_cast<Rml::ElementDocument*>(overlay_document_.get());
                overlay_document_ = nullptr;
                overlay->Close();
                SDL_Log("Accessibility overlay document unloaded");
            } else {
                Rml::ElementDocument* overlay =
                    context_->LoadDocumentFromMemory(overlay_document, "overlay.rml");
                if (overlay == nullptr) {
                    SDL_Log("Could not load the accessibility overlay document");
                    return SDL_APP_FAILURE;
                }
                overlay_document_ = overlay->GetObserverPtr();
                overlay_document_in_front_ = true;
                overlay->Show();
                SDL_Log("Accessibility overlay document loaded");
            }
            return SDL_APP_CONTINUE;
        }

        if (event.key.key == SDLK_F8 && overlay_document_) {
            auto* overlay = rmlui_dynamic_cast<Rml::ElementDocument*>(overlay_document_.get());
            if (overlay->IsVisible()) {
                overlay->Hide();
            } else {
                overlay->Show();
            }
            SDL_Log("Accessibility overlay document %s", overlay->IsVisible() ? "shown" : "hidden");
            return SDL_APP_CONTINUE;
        }

        if (event.key.key == SDLK_F9 && overlay_document_) {
            auto* overlay = rmlui_dynamic_cast<Rml::ElementDocument*>(overlay_document_.get());
            if (overlay_document_in_front_) {
                overlay->PushToBack();
            } else {
                overlay->PullToFront();
            }
            overlay_document_in_front_ = !overlay_document_in_front_;
            SDL_Log("Accessibility overlay document moved to the %s",
                    overlay_document_in_front_ ? "front" : "back");
            return SDL_APP_CONTINUE;
        }

        if (event.key.key == SDLK_F10 && test_context_) {
            test_document_ = nullptr;
            test_accessibility_context_ = nullptr;
            if (!Rml::RemoveContext("accessibility-test-secondary")) {
                SDL_Log("Could not remove the secondary accessibility test context");
                return SDL_APP_FAILURE;
            }
            test_context_ = nullptr;
            SDL_Log("Secondary accessibility test context removed");
            return SDL_APP_CONTINUE;
        }

        if (event.key.key == SDLK_F2 && document_) {
            auto* document = rmlui_dynamic_cast<Rml::ElementDocument*>(document_.get());
            if (document->IsVisible()) {
                document->Hide();
                SDL_Log("Accessibility example document hidden; press F2 to show it");
            } else {
                document->Show();
                SDL_Log("Accessibility example document shown");
            }
            return SDL_APP_CONTINUE;
        }

        if (event.key.key == SDLK_F3) {
            const bool submitted = accessibility_context_->Announce(
                "Hidden document announcement",
                Rml::AccessibilityAnnouncementPriority::Assertive
            );
            SDL_Log(
                "Accessibility example hidden-document announcement submitted=%s",
                submitted ? "true" : "false"
            );
            return SDL_APP_CONTINUE;
        }
    }

    // RmlUi normally handles these keys itself. Its multiline widget can,
    // however, temporarily have an incomplete formatted-line cache after text
    // input, causing vertical movement to clamp to the document start. Use the
    // accessibility element's canonical text state for this narrow fallback.
    if (event.type == SDL_EVENT_KEY_DOWN && document_ && context_->GetFocusElement())
    {
        if (auto* text_area = rmlui_dynamic_cast<Rml::AccessibleElementFormControlTextArea*>(context_->GetFocusElement()))
        {
            const bool extend_selection = (event.key.mod & SDL_KMOD_SHIFT) != 0;
            if (event.key.key == SDLK_UP || event.key.key == SDLK_DOWN)
            {
                const int direction = event.key.key == SDLK_UP ? -1 : 1;
                if (text_area->HandleVerticalNavigation(direction, extend_selection))
                    return SDL_APP_CONTINUE;
            }
            else if (event.key.key == SDLK_HOME || event.key.key == SDLK_END)
            {
                const bool to_end = event.key.key == SDLK_END;
                const bool whole_document = (event.key.mod & SDL_KMOD_CTRL) != 0;
                if (text_area->HandleLineBoundaryNavigation(to_end, extend_selection, whole_document))
                    return SDL_APP_CONTINUE;
            }
        }
    }
    RmlSDL::InputEventHandler(context_, window_, event);
    return SDL_APP_CONTINUE;
}

SDL_AppResult Application::OnUpdate() {
    if (!IsReady()) {
        return SDL_APP_FAILURE;
    }

    const auto update_accessible_context =
        [](Rml::Context& context, Rml::AccessibilityContext& accessibility_context) {
            context.Update();
            // AccessKit actions are queued from callbacks that may run outside
            // the application loop. Drain them only after native input and
            // RmlUi's normal update have completed, so a requested caret or
            // value cannot be overwritten by that update.
            if (accessibility_context.ProcessPendingActions()) {
                // Actions can mutate RmlUi state. Run one more update pass so
                // the published accessibility snapshot observes them now.
                context.Update();
            }
            accessibility_context.Update();
        };

    update_accessible_context(*context_, *accessibility_context_);
    if (test_context_ && test_accessibility_context_) {
        update_accessible_context(*test_context_, *test_accessibility_context_);
    }
    return SDL_APP_CONTINUE;
}

SDL_AppResult Application::OnRender() {
    if (!IsReady()) {
        return SDL_APP_FAILURE;
    }

    SDL_GPUCommandBuffer* command_buffer = SDL_AcquireGPUCommandBuffer(gpu_device_);
    if (command_buffer == nullptr) {
        SDL_Log("Could not acquire GPU command buffer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    SDL_GPUTexture* swapchain_texture = nullptr;
    Uint32 width = 0;
    Uint32 height = 0;
    if (!SDL_WaitAndAcquireGPUSwapchainTexture(command_buffer, window_, &swapchain_texture, &width, &height)) {
        SDL_Log("Could not acquire GPU swapchain texture: %s", SDL_GetError());
        SDL_CancelGPUCommandBuffer(command_buffer);
        return SDL_APP_FAILURE;
    }

    if (swapchain_texture == nullptr || width == 0 || height == 0) {
        SDL_CancelGPUCommandBuffer(command_buffer);
        return SDL_APP_CONTINUE;
    }

    SDL_GPUColorTargetInfo color_target{};
    color_target.texture = swapchain_texture;
    color_target.clear_color = {0.067f, 0.094f, 0.157f, 1.0f};
    color_target.load_op = SDL_GPU_LOADOP_CLEAR;
    color_target.store_op = SDL_GPU_STOREOP_STORE;
    SDL_GPURenderPass* clear_pass = SDL_BeginGPURenderPass(command_buffer, &color_target, 1, nullptr);
    SDL_EndGPURenderPass(clear_pass);

    render_interface_->BeginFrame(command_buffer, swapchain_texture, width, height);
    context_->Render();
    render_interface_->EndFrame();

    if (!SDL_SubmitGPUCommandBuffer(command_buffer)) {
        SDL_Log("Could not submit GPU command buffer: %s", SDL_GetError());
        return SDL_APP_FAILURE;
    }

    return SDL_APP_CONTINUE;
}

void Application::ProcessEvent(Rml::Event& event) {
    if (event != Rml::EventId::Click || event.GetTargetElement() == nullptr) {
        return;
    }

    Rml::ElementDocument* document = event.GetTargetElement()->GetOwnerDocument();
    if (event.GetTargetElement()->GetId() == "secondary-action") {
        Rml::Element* heading = document != nullptr
            ? document->GetElementById("secondary-heading")
            : nullptr;
        if (heading == nullptr) {
            SDL_Log("Could not find the secondary accessibility test heading");
            return;
        }
        test_context_content_changed_ = !test_context_content_changed_;
        heading->SetInnerRML(test_context_content_changed_
            ? "Secondary context updated"
            : "Secondary context content");
        return;
    }

    if (event.GetTargetElement()->GetId() == "secondary-announcement") {
        const bool submitted = test_accessibility_context_ &&
            test_accessibility_context_->Announce("Secondary context announcement");
        SDL_Log("Secondary context announcement submitted=%s",
            submitted ? "true" : "false");
        return;
    }

    if (event.GetTargetElement()->GetId() == "hide-document-button") {
        document->Hide();
        SDL_Log("Accessibility example document hidden; press F2 to show it");
        return;
    }

    if (event.GetTargetElement()->GetId() == "toggle-presentation-button") {
        auto* accessible_document = rmlui_dynamic_cast<Rml::AccessibleElementDocument*>(document);
        if (accessible_document == nullptr) {
            SDL_Log("Could not change presentation mode on an inaccessible document");
            return;
        }
        const auto mode = accessible_document->GetPresentationMode();
        document->SetAttribute("data-a11y-presentation",
            mode == Rml::AccessibilityPresentationMode::Application ? "document" : "application");
        event.GetTargetElement()->SetInnerRML(
            mode == Rml::AccessibilityPresentationMode::Application ? "Use application mode" : "Use document mode");
        return;
    }

    if (event.GetTargetElement()->GetId() == "visibility-button") {
        Rml::Element* visibility_content = document != nullptr ? document->GetElementById("visibility-content") : nullptr;
        if (visibility_content == nullptr) {
            SDL_Log("Could not find the accessibility example visibility content");
            return;
        }

        visibility_content_visible_ = !visibility_content_visible_;
        visibility_content->SetProperty("display", visibility_content_visible_ ? "flex" : "none");
        event.GetTargetElement()->SetInnerRML(visibility_content_visible_ ? "Hide details" : "Show details");
        SDL_Log("Accessibility example details %s", visibility_content_visible_ ? "shown" : "hidden");
        return;
    }

    if (event.GetTargetElement()->GetId() == "direct-announcement-button") {
        const bool accessibility_active = accessibility_context_->IsActive();
        const bool submitted = accessibility_context_->Announce(
            "Direct game announcement",
            Rml::AccessibilityAnnouncementPriority::Assertive
        );
        SDL_Log(
            "Accessibility example direct announcement active=%s submitted=%s",
            accessibility_active ? "true" : "false",
            submitted ? "true" : "false"
        );
        return;
    }

    if (event.GetTargetElement()->GetId() == "relation-button") {
        const auto set_text = [document](const char* element_id, const char* text) {
            Rml::Element* element = document != nullptr ? document->GetElementById(element_id) : nullptr;
            auto* text_element = element != nullptr && element->GetNumChildren() > 0
                ? rmlui_dynamic_cast<Rml::ElementText*>(element->GetChild(0))
                : nullptr;
            if (text_element == nullptr) {
                return false;
            }
            text_element->SetText(text);
            return true;
        };

        relation_content_alternate_ = !relation_content_alternate_;
        const bool updated = relation_content_alternate_
            ? set_text("spatial-audio-label", "Enable three-dimensional audio")
                && set_text("spatial-audio-description", "Adds height and directional sound cues")
                && set_text("player-name-label", "Character name")
                && set_text("player-name-description", "Used by other players in multiplayer")
            : set_text("spatial-audio-label", "Enable spatial audio")
                && set_text("spatial-audio-description", "Adds directional sound cues")
                && set_text("player-name-label", "Player name")
                && set_text("player-name-description", "Used in multiplayer");
        if (!updated) {
            SDL_Log("Could not find the accessibility relation example text");
            return;
        }
        SDL_Log("Accessibility example related labels and descriptions %s",
            relation_content_alternate_ ? "changed" : "restored");
        return;
    }

    if (event.GetTargetElement()->GetId() == "status-button") {
        Rml::Element* live_status = document != nullptr ? document->GetElementById("live-status") : nullptr;
        if (live_status == nullptr) {
            SDL_Log("Could not find the accessibility example live status");
            return;
        }

        ++status_update_count_;
        live_status->SetInnerRML(Rml::CreateString("Status update %u", status_update_count_));
        SDL_Log("Accessibility example status updated");
        return;
    }

    if (event.GetTargetElement()->GetId() == "progress-button") {
        auto* progress = document != nullptr
            ? rmlui_dynamic_cast<Rml::ElementProgress*>(document->GetElementById("loading-progress"))
            : nullptr;
        if (progress == nullptr) {
            SDL_Log("Could not find the accessibility example progress indicator");
            return;
        }

        const float next_value = progress->GetValue() >= progress->GetMax()
            ? 0.0f
            : Rml::Math::Min(progress->GetValue() + 25.0f, progress->GetMax());
        progress->SetValue(next_value);
        SDL_Log("Accessibility example loading progress updated to %g", double(next_value));
        return;
    }

    if (event.GetTargetElement()->GetId() != "dynamic-content-button") {
        return;
    }

    Rml::Element* greeting = document != nullptr ? document->GetElementById("greeting") : nullptr;
    Rml::Element* dynamic_content = document != nullptr ? document->GetElementById("dynamic-content") : nullptr;
    auto* greeting_text = greeting != nullptr && greeting->GetNumChildren() > 0
        ? rmlui_dynamic_cast<Rml::ElementText*>(greeting->GetChild(0))
        : nullptr;
    if (greeting_text == nullptr || dynamic_content == nullptr) {
        SDL_Log("Could not find the dynamic accessibility example content");
        return;
    }

    alternate_content_visible_ = !alternate_content_visible_;
    greeting_text->SetText(alternate_content_visible_ ? "Hello from an incremental update" : "Hello world");
    dynamic_content->SetInnerRML(alternate_content_visible_ ? "<p>New paragraph added dynamically</p>" : "");
    SDL_Log("Accessibility example content %s", alternate_content_visible_ ? "changed" : "restored");
}

void Application::WakeAccessibility(Rml::AccessibilityContext* accessibility_context) {
    SDL_Event event{};
    event.type = accessibility_event_type_;
    event.user.data1 = accessibility_context;
    if (!SDL_PushEvent(&event)) {
        SDL_Log("Could not push the accessibility wake event: %s", SDL_GetError());
    }
}

bool Application::CreateWindowAndGpuDevice() {
    window_ = SDL_CreateWindow(
        "RmlUi Accessibility Example",
        1280,
        720,
        SDL_WINDOW_RESIZABLE | SDL_WINDOW_HIGH_PIXEL_DENSITY
    );
    if (window_ == nullptr) {
        SDL_Log("Could not create window: %s", SDL_GetError());
        return false;
    }
    state_ = State::WindowCreated;

    SDL_PropertiesID properties = SDL_CreateProperties();
    if (properties == 0) {
        SDL_Log("Could not create GPU device properties: %s", SDL_GetError());
        return false;
    }

    SDL_SetBooleanProperty(properties, SDL_PROP_GPU_DEVICE_CREATE_SHADERS_SPIRV_BOOLEAN, true);
    SDL_SetBooleanProperty(properties, SDL_PROP_GPU_DEVICE_CREATE_SHADERS_DXIL_BOOLEAN, true);
    SDL_SetBooleanProperty(properties, SDL_PROP_GPU_DEVICE_CREATE_SHADERS_MSL_BOOLEAN, true);
    gpu_device_ = SDL_CreateGPUDeviceWithProperties(properties);
    SDL_DestroyProperties(properties);

    if (gpu_device_ == nullptr) {
        SDL_Log("Could not create GPU device: %s", SDL_GetError());
        return false;
    }
    state_ = State::GpuDeviceCreated;

    if (!SDL_ClaimWindowForGPUDevice(gpu_device_, window_)) {
        SDL_Log("Could not claim window for GPU device: %s", SDL_GetError());
        return false;
    }
    state_ = State::GpuWindowClaimed;

    return true;
}

bool Application::InitialiseRmlUi() {
    system_interface_.emplace(window_);
    render_interface_.emplace(gpu_device_, window_);
    Rml::SetSystemInterface(&*system_interface_);
    Rml::SetRenderInterface(&*render_interface_);

    if (!Rml::Initialise()) {
        SDL_Log("Could not initialise RmlUi");
        return false;
    }
    state_ = State::RmlUiInitialised;

    accessibility_event_type_ = SDL_RegisterEvents(1);
    if (accessibility_event_type_ == 0) {
        SDL_Log("Could not register the accessibility wake event: %s", SDL_GetError());
        return false;
    }
    accessibility_bridge_.emplace([this](Rml::AccessibilityContext* accessibility_context) {
        WakeAccessibility(accessibility_context);
    });
    accessibility_bridge_->RegisterStandardElementSemantics();
    accessibility_bridge_->RegisterElement<AccessibleMediaControl>("media-control");
    accessibility_bridge_->RegisterElement<AccessibleSearchInput>("search-input");
    accessibility_bridge_->RegisterElement<AccessibleDisclosureElement>("summary");

    int width = 0;
    int height = 0;
    if (!SDL_GetWindowSizeInPixels(window_, &width, &height)) {
        SDL_Log("Could not get window size: %s", SDL_GetError());
        return false;
    }

    context_ = Rml::CreateContext("main", {width, height});
    if (context_ == nullptr) {
        SDL_Log("Could not create RmlUi context");
        return false;
    }
    accessibility_context_ = accessibility_bridge_->GetAccessibilityContext(*context_);
    if (accessibility_context_ == nullptr) {
        SDL_Log("Could not find accessibility state for the RmlUi context");
        return false;
    }
    context_->SetDensityIndependentPixelRatio(SDL_GetWindowDisplayScale(window_));

    if (!Rml::LoadFontFace(
            AssetPath("assets/fonts/LatoLatin-Regular.ttf"),
            "RmlUi",
            Rml::Style::FontStyle::Normal,
            Rml::Style::FontWeight::Normal)) {
        SDL_Log("Could not load the bundled RmlUi font");
        return false;
    }

    if (!LoadExampleDocument()) {
        return false;
    }
    if (enable_multi_context_test_ && !LoadMultiContextTestDocument(width, height)) {
        return false;
    }
    accessibility_context_->SetWindowFocus((SDL_GetWindowFlags(window_) & SDL_WINDOW_INPUT_FOCUS) != 0);

    return true;
}

bool Application::LoadMultiContextTestDocument(int width, int height) {
    test_context_ = Rml::CreateContext("accessibility-test-secondary", {width, height});
    if (test_context_ == nullptr) {
        SDL_Log("Could not create the secondary accessibility test context");
        return false;
    }
    test_accessibility_context_ = accessibility_bridge_->GetAccessibilityContext(*test_context_);
    if (test_accessibility_context_ == nullptr) {
        SDL_Log("Could not find accessibility state for the secondary RmlUi context");
        return false;
    }

    Rml::ElementDocument* document = test_context_->LoadDocumentFromMemory(
        multi_context_test_document, "multi-context-test.rml");
    if (document == nullptr) {
        SDL_Log("Could not load the secondary accessibility test document");
        return false;
    }
    test_document_ = document->GetObserverPtr();
    document->Show();

    for (const char* action_id : {"secondary-action", "secondary-announcement"}) {
        Rml::Element* action = document->GetElementById(action_id);
        if (action == nullptr) {
            SDL_Log("Could not find secondary accessibility test action '%s'", action_id);
            return false;
        }
        action->AddEventListener(Rml::EventId::Click, this);
    }
    return true;
}

bool Application::LoadExampleDocument() {
    Rml::ElementDocument* document = context_->LoadDocumentFromMemory(hello_world_document, "hello.rml");
    if (document == nullptr) {
        SDL_Log("Could not load RmlUi hello-world document");
        return false;
    }
    document_ = document->GetObserverPtr();
    document->Show();

    alternate_content_visible_ = false;
    visibility_content_visible_ = true;
    relation_content_alternate_ = false;
    radio_group_member_visible_ = true;

    for (const char* button_id : {
             "input-button",
             "submit-button",
             "toggle-presentation-button",
             "visibility-button",
             "hide-document-button",
             "status-button",
             "direct-announcement-button",
             "relation-button",
             "progress-button",
             "dynamic-content-button",
         }) {
        Rml::Element* button = document->GetElementById(button_id);
        if (button == nullptr) {
            SDL_Log("Could not find the accessibility example button '%s'", button_id);
            document_ = nullptr;
            document->Close();
            return false;
        }
        button->AddEventListener(Rml::EventId::Click, this);
    }

    return true;
}

void Application::Shutdown() {
    switch (state_) {
    case State::Ready:
    case State::RmlUiInitialised:
        overlay_document_ = nullptr;
        document_ = nullptr;
        test_document_ = nullptr;
        Rml::Shutdown();
        context_ = nullptr;
        accessibility_context_ = nullptr;
        test_context_ = nullptr;
        test_accessibility_context_ = nullptr;
        accessibility_bridge_.reset();
        [[fallthrough]];
    case State::GpuWindowClaimed:
        render_interface_.reset();
        system_interface_.reset();
        SDL_ReleaseWindowFromGPUDevice(gpu_device_, window_);
        [[fallthrough]];
    case State::GpuDeviceCreated:
        SDL_DestroyGPUDevice(gpu_device_);
        [[fallthrough]];
    case State::WindowCreated:
        SDL_DestroyWindow(window_);
        [[fallthrough]];
    case State::Uninitialised:
        break;
    }

    context_ = nullptr;
    accessibility_context_ = nullptr;
    test_context_ = nullptr;
    test_accessibility_context_ = nullptr;
    gpu_device_ = nullptr;
    window_ = nullptr;
    accessibility_event_type_ = 0;
    state_ = State::Uninitialised;
}
