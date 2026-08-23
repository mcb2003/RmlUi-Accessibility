/**
 * @file AccessibleElementProgress.h
 * @brief Public API declarations for AccessibleElementProgress.
 */

#pragma once

#include "AccessibleElementAdapter.h"

#if defined(__clang__) || defined(__GNUC__)
	#pragma GCC diagnostic push
	#pragma GCC diagnostic ignored "-Wshadow"
#endif

#include <RmlUi/Core/Elements/ElementProgress.h>

#if defined(__clang__) || defined(__GNUC__)
	#pragma GCC diagnostic pop
#endif

namespace Rml {

using AccessibleElementProgress = AccessibleElementAdapter<ElementProgress>;

} // namespace Rml
