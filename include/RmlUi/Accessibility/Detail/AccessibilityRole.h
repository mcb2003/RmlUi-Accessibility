/**
 * @file AccessibilityRole.h
 * @brief Public API declarations for AccessibilityRole.
 */

#pragma once

#include <RmlUi/Core/StringUtilities.h>

#include <cstdint>

namespace Rml::Detail {

/// Canonical roles retained by the plugin. Author-facing role attributes stay
/// as strings and are parsed at the element-state boundary.
enum class AccessibilityRole : std::uint8_t {
	None,
	GenericContainer,
	Document,
	Application,
	Heading,
	Image,
	Link,
	List,
	ListItem,
	Separator,
	Group,
	Legend,
	Table,
	Caption,
	Row,
	Cell,
	RowHeader,
	ColumnHeader,
	RowGroup,
	Main,
	Navigation,
	Section,
	Article,
	Complementary,
	Header,
	Footer,
	Figure,
	FigureCaption,
	Form,
	Menu,
	MenuItem,
	DescriptionList,
	DisclosureTriangle,
	Paragraph,
	Button,
	Checkbox,
	RadioButton,
	RadioGroup,
	Slider,
	ProgressIndicator,
	TextInput,
	PasswordInput,
	MultilineTextInput,
	TextRun,
	Status,
	Alert,
	ComboBox,
	MenuListPopup,
	MenuListOption,
	Tab,
	TabList,
	TabPanel,
};

constexpr const char* GetAccessibilityRoleName(AccessibilityRole role)
{
	switch (role)
	{
	case AccessibilityRole::None: return "";
	case AccessibilityRole::GenericContainer: return "generic-container";
	case AccessibilityRole::Document: return "document";
	case AccessibilityRole::Application: return "application";
	case AccessibilityRole::Heading: return "heading";
	case AccessibilityRole::Image: return "image";
	case AccessibilityRole::Link: return "link";
	case AccessibilityRole::List: return "list";
	case AccessibilityRole::ListItem: return "list-item";
	case AccessibilityRole::Separator: return "separator";
	case AccessibilityRole::Group: return "group";
	case AccessibilityRole::Legend: return "legend";
	case AccessibilityRole::Table: return "table";
	case AccessibilityRole::Caption: return "caption";
	case AccessibilityRole::Row: return "row";
	case AccessibilityRole::Cell: return "cell";
	case AccessibilityRole::RowHeader: return "row-header";
	case AccessibilityRole::ColumnHeader: return "column-header";
	case AccessibilityRole::RowGroup: return "row-group";
	case AccessibilityRole::Main: return "main";
	case AccessibilityRole::Navigation: return "navigation";
	case AccessibilityRole::Section: return "section";
	case AccessibilityRole::Article: return "article";
	case AccessibilityRole::Complementary: return "complementary";
	case AccessibilityRole::Header: return "header";
	case AccessibilityRole::Footer: return "footer";
	case AccessibilityRole::Figure: return "figure";
	case AccessibilityRole::FigureCaption: return "figure-caption";
	case AccessibilityRole::Form: return "form";
	case AccessibilityRole::Menu: return "menu";
	case AccessibilityRole::MenuItem: return "menu-item";
	case AccessibilityRole::DescriptionList: return "description-list";
	case AccessibilityRole::DisclosureTriangle: return "disclosure-triangle";
	case AccessibilityRole::Paragraph: return "paragraph";
	case AccessibilityRole::Button: return "button";
	case AccessibilityRole::Checkbox: return "checkbox";
	case AccessibilityRole::RadioButton: return "radio-button";
	case AccessibilityRole::RadioGroup: return "radio-group";
	case AccessibilityRole::Slider: return "slider";
	case AccessibilityRole::ProgressIndicator: return "progress-indicator";
	case AccessibilityRole::TextInput: return "text-input";
	case AccessibilityRole::PasswordInput: return "password-input";
	case AccessibilityRole::MultilineTextInput: return "multiline-text-input";
	case AccessibilityRole::TextRun: return "text-run";
	case AccessibilityRole::Status: return "status";
	case AccessibilityRole::Alert: return "alert";
	case AccessibilityRole::ComboBox: return "combo-box";
	case AccessibilityRole::MenuListPopup: return "menu-list-popup";
	case AccessibilityRole::MenuListOption: return "menu-list-option";
	case AccessibilityRole::Tab: return "tab";
	case AccessibilityRole::TabList: return "tab-list";
	case AccessibilityRole::TabPanel: return "tab-panel";
	}
	return "";
}

inline AccessibilityRole ParseAccessibilityRole(StringView name)
{
	if (name.empty()) return AccessibilityRole::None;
#define RMLUI_ACCESSIBILITY_ROLE(name_value, role_value) \
	if (name == name_value) return AccessibilityRole::role_value
	RMLUI_ACCESSIBILITY_ROLE("document", Document);
	RMLUI_ACCESSIBILITY_ROLE("application", Application);
	RMLUI_ACCESSIBILITY_ROLE("heading", Heading);
	RMLUI_ACCESSIBILITY_ROLE("image", Image);
	RMLUI_ACCESSIBILITY_ROLE("link", Link);
	RMLUI_ACCESSIBILITY_ROLE("list", List);
	RMLUI_ACCESSIBILITY_ROLE("list-item", ListItem);
	RMLUI_ACCESSIBILITY_ROLE("separator", Separator);
	RMLUI_ACCESSIBILITY_ROLE("group", Group);
	RMLUI_ACCESSIBILITY_ROLE("legend", Legend);
	RMLUI_ACCESSIBILITY_ROLE("table", Table);
	RMLUI_ACCESSIBILITY_ROLE("caption", Caption);
	RMLUI_ACCESSIBILITY_ROLE("row", Row);
	RMLUI_ACCESSIBILITY_ROLE("cell", Cell);
	RMLUI_ACCESSIBILITY_ROLE("row-header", RowHeader);
	RMLUI_ACCESSIBILITY_ROLE("column-header", ColumnHeader);
	RMLUI_ACCESSIBILITY_ROLE("row-group", RowGroup);
	RMLUI_ACCESSIBILITY_ROLE("main", Main);
	RMLUI_ACCESSIBILITY_ROLE("navigation", Navigation);
	RMLUI_ACCESSIBILITY_ROLE("section", Section);
	RMLUI_ACCESSIBILITY_ROLE("article", Article);
	RMLUI_ACCESSIBILITY_ROLE("complementary", Complementary);
	RMLUI_ACCESSIBILITY_ROLE("header", Header);
	RMLUI_ACCESSIBILITY_ROLE("footer", Footer);
	RMLUI_ACCESSIBILITY_ROLE("figure", Figure);
	RMLUI_ACCESSIBILITY_ROLE("figure-caption", FigureCaption);
	RMLUI_ACCESSIBILITY_ROLE("form", Form);
	RMLUI_ACCESSIBILITY_ROLE("menu", Menu);
	RMLUI_ACCESSIBILITY_ROLE("menu-item", MenuItem);
	RMLUI_ACCESSIBILITY_ROLE("description-list", DescriptionList);
	RMLUI_ACCESSIBILITY_ROLE("disclosure-triangle", DisclosureTriangle);
	RMLUI_ACCESSIBILITY_ROLE("paragraph", Paragraph);
	RMLUI_ACCESSIBILITY_ROLE("button", Button);
	RMLUI_ACCESSIBILITY_ROLE("checkbox", Checkbox);
	RMLUI_ACCESSIBILITY_ROLE("radio-button", RadioButton);
	RMLUI_ACCESSIBILITY_ROLE("radio-group", RadioGroup);
	RMLUI_ACCESSIBILITY_ROLE("slider", Slider);
	RMLUI_ACCESSIBILITY_ROLE("progress-indicator", ProgressIndicator);
	RMLUI_ACCESSIBILITY_ROLE("text-input", TextInput);
	RMLUI_ACCESSIBILITY_ROLE("password-input", PasswordInput);
	RMLUI_ACCESSIBILITY_ROLE("multiline-text-input", MultilineTextInput);
	RMLUI_ACCESSIBILITY_ROLE("text-run", TextRun);
	RMLUI_ACCESSIBILITY_ROLE("status", Status);
	RMLUI_ACCESSIBILITY_ROLE("alert", Alert);
	RMLUI_ACCESSIBILITY_ROLE("combo-box", ComboBox);
	RMLUI_ACCESSIBILITY_ROLE("menu-list-popup", MenuListPopup);
	RMLUI_ACCESSIBILITY_ROLE("menu-list-option", MenuListOption);
	RMLUI_ACCESSIBILITY_ROLE("tab", Tab);
	RMLUI_ACCESSIBILITY_ROLE("tab-list", TabList);
	RMLUI_ACCESSIBILITY_ROLE("tab-panel", TabPanel);
#undef RMLUI_ACCESSIBILITY_ROLE
	return AccessibilityRole::GenericContainer;
}

inline bool operator==(AccessibilityRole role, StringView name)
{
	return StringView(GetAccessibilityRoleName(role)) == name;
}

constexpr bool IsSingleLineTextInputRole(AccessibilityRole role)
{
	return role == AccessibilityRole::TextInput || role == AccessibilityRole::PasswordInput;
}

constexpr bool IsTextInputRole(AccessibilityRole role)
{
	return IsSingleLineTextInputRole(role) || role == AccessibilityRole::MultilineTextInput;
}

constexpr bool IsDocumentTextRole(AccessibilityRole role)
{
	return role == AccessibilityRole::Heading || role == AccessibilityRole::Paragraph ||
		role == AccessibilityRole::Tab || role == AccessibilityRole::TabPanel ||
		role == AccessibilityRole::Status || role == AccessibilityRole::Alert;
}

} // namespace Rml::Detail
