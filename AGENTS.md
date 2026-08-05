# Repository Guidelines

## Project Direction

This repository is the production-bound `rmlui-accessibility` plugin. Treat all
code as correctness-critical library code with readable ownership, maintainable
abstractions, stable public APIs, and regression tests. Do not add shortcuts
justified only by the example application. The SDL3/SDL_gpu application is a
test vector and integration example; the plugin itself must remain
host-independent.

## Project Structure

- `include/RmlUi/Accessibility/`: public plugin and accessible-element headers.
- `src/accessibility/`: bridge implementation and internal translation logic.
- `examples/accessibility/`: SDL3/SDL_gpu example exercised by integration tests.
- `tests/accessibility/`: isolated AT-SPI and Orca end-to-end tests.
- `docs/architecture.md`: design invariants, ownership, and update pipeline.
- `docs/semantics.md`: supported elements, attributes, and authoring behavior.
- `docs/future-patches/`: verified upstream limitations and proposed remedies.
- `third_party/rmlui_sdl_gpu_backend/`: vendored example backend, not plugin code.

## Architecture Invariants

`Rml::AccessibilityBridge` is an RmlUi plugin and the boundary around AccessKit.
It owns application-wide node ID allocation, context discovery, semantic
instancers, and the host wake callback. Each RmlUi context maps to one
`ContextAccessibilityState` and one platform adapter/window root. The context
state owns its documents, intrusive dirty queue, snapshots, pending
removals/updates, focus, announcements, and worker-thread action queue.

Concrete accessible elements derive from the matching RmlUi class and
`AccessibleElementAdapter<T>`, which owns its embedded
`ElementAccessibilityState` and exposes the typed public API without a
separate support mixin. `AccessibleElementDocument` additionally owns
`DocumentAccessibilityState`, which contains bound elements, tracked text,
relations, radio invalidation, and observed title state.

Keep node IDs bridge-global, because identities must not collide between
simultaneously exposed adapters. Keep publication and action machinery
context-local: all visible documents in a context contribute to that context's
AccessKit window tree. Keep bulk teardown and naturally document-owned
allocations in `DocumentAccessibilityState`. Relations must never cross
documents.

The intrusive dirty list coalesces semantic, geometry, children, subtree, and
presentation invalidations without allocating queue entries. Do not replace it
with whole-tree diffing. The remaining broad passes are deliberate:

- topology or presentation changes may reconcile a subtree;
- RmlUi exposes no text-node mutation callback, so tracked `ElementText` values
  are polled after `Context::Update()`; and
- RmlUi does not report every geometry change, so bounds of bound accessible
  elements are validated after updates.

Snapshots are canonical retained C++ state used to compare updates and build
short-lived `accesskit_node` objects. AccessKit C bindings own `accesskit_node`
memory; snapshots are plugin-owned RAII wrappers.

## Documentation Standards

All public API headers under `include/RmlUi/Accessibility/` must carry
Doxygen-compatible documentation. The standards below govern every new or
modified public API file.

### File-Level Documentation

Every public header must open with a `@file` block that states:

- the purpose of the file;
- thread-safety contract for all declarations within it;
- lifetime rules for any types or handles declared in it; and
- any preconditions that callers must satisfy before using any declaration.

Example:

```cpp
/**
 * @file
 * @brief Public entry point for the rmlui-accessibility plugin.
 *
 * @par Thread safety
 * All declarations in this file must be called from the **RmlUi main thread**
 * (the thread that drives `Rml::Context::Update()` and
 * `Rml::Context::Render()`).  No declaration in this file is safe to call
 * concurrently from multiple threads without external synchronisation.
 *
 * @par Lifetimes
 * `AccessibilityBridge` must outlive every `Rml::Context` that was registered
 * with it.  Destroying the bridge while a context is still alive is undefined
 * behaviour.
 */
```

### Type-Level Documentation

Every public `class`, `struct`, `enum`, and type alias must have a Doxygen
block that includes:

- a one-line `@brief` summary;
- a detailed description (one or more paragraphs) explaining purpose, design
  rationale, and any non-obvious behaviour;
- `@par Thread safety` — per-type contract, even if it only refers to the
  file-level contract;
- `@par Lifetimes` — how long instances must live and what they must not
  outlive; and
- `@note` or `@warning` entries for any preconditions or footguns.

### Method- and Function-Level Documentation

Every public method or free function must have a Doxygen block that includes:

- a one-line `@brief` summary;
- a detailed description when the behaviour is non-trivial;
- `@param` for every parameter, including its direction (`[in]`, `[out]`,
  `[in,out]`) and lifetime expectations when the method stores a reference or
  pointer;
- `@return` describing the return value, including the meaning of special
  values such as `nullptr` or `false`;
- `@pre` for every precondition that is not enforced by the type system;
- `@post` for observable postconditions; and
- `@throws` / `@note` / `@warning` as appropriate.

Parameters that are stored by the callee beyond the call duration must say so
explicitly, e.g.:

```cpp
/**
 * @param[in] wake_callback  Callable invoked on accessibility action events.
 *                           The bridge stores this callable for its entire
 *                           lifetime; the callable must remain valid until the
 *                           bridge is destroyed.
 */
```

### Enum Documentation

Every enumerator must have an inline `///< brief description` comment, or a
preceding `/** @brief … */` block when a multi-line description is needed.

### Formatting Rules

- Use `/** … */` style for all Doxygen blocks (not `///`).
- Place the Doxygen block immediately above the declaration it documents.
- Do not wrap lines beyond 100 characters inside Doxygen comments.
- Do not document implementation-detail symbols in public headers; mark them
  `@internal` or move them to an internal header.
- All Doxygen special commands use the `@` prefix (not `\`).

### What Must Be Documented

The following categories of public symbol require documentation:

| Category | Requirement |
|---|---|
| Public header file | `@file` block |
| Public `class` / `struct` | Type block with `@brief`, thread safety, lifetimes |
| Public `enum` / `enum class` | Type block + per-enumerator inline comments |
| Public constructor / destructor | Full method block |
| Public method | Full method block |
| Public free function | Full method block |
| Public type alias | Inline or preceding Doxygen comment |
| Public data member | Inline `///<` comment |

Private, protected, and `@internal` symbols do not require Doxygen comments,
but may have them for maintainer benefit.

### Verification

Before marking documentation work done, verify:

1. `doxygen Doxyfile` produces zero warnings for public headers.
2. Every public symbol in `include/RmlUi/Accessibility/` has a Doxygen block
   that satisfies the rules above.
3. Semantics that are non-obvious from the signature (e.g. "stored for the
   lifetime of the bridge") are stated explicitly in prose.
4. Thread-safety and lifetime contracts are never left implicit.