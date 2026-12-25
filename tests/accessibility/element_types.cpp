#include <RmlUi/Accessibility/AccessibilityBridge.h>
#include <RmlUi/Accessibility/AccessibleElementSemantic.h>
#include <RmlUi/Core/Core.h>
#include <RmlUi/Core/Factory.h>

#include <cstdio>

int main()
{
	if (!Rml::Initialise())
	{
		return 1;
	}

	Rml::AccessibilityBridge bridge([](Rml::AccessibilityContext*) {});
	bridge.RegisterStandardElementSemantics();

	// The plugin instantiates these types, while the consumer queries their IDs.
	// Both template layers must preserve ancestry and distinguish siblings.
	auto link = Rml::Factory::InstanceElement(nullptr, "a", "a", {});
	bool valid = link &&
		link->GetClassIdentifier() == Rml::AccessibleElementLink::GetStaticClassIdentifier() &&
		rmlui_dynamic_cast<Rml::AccessibleElementLink*>(link.get()) &&
		rmlui_dynamic_cast<Rml::AccessibleElement*>(link.get()) &&
		rmlui_dynamic_cast<Rml::AccessibleElementAdapter<Rml::Element>*>(link.get()) &&
		!rmlui_dynamic_cast<Rml::AccessibleElementList*>(link.get()) &&
		!rmlui_dynamic_cast<Rml::AccessibleElementAdapter<Rml::ElementDocument>*>(link.get());
	link.reset();
	Rml::Shutdown();

	if (!valid)
	{
		std::fputs("Incorrect RmlUi type identity or ancestry for a link\n", stderr);
		return 1;
	}
	return 0;
}
