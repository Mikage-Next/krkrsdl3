// SPDX-License-Identifier: GPL-3.0-or-later
// Written for Mikage (https://github.com/Mikage-Next/krkrsdl3); see MIKAGE-NOTICE.md.
//---------------------------------------------------------------------------
// Lazily filled Dictionary / Array objects
//---------------------------------------------------------------------------
#ifndef tjsLazyContainerH
#define tjsLazyContainerH

#include <functional>

#include "tjsInterface.h"

namespace TJS
{
//---------------------------------------------------------------------------
// The returned objects are Dictionary / Array objects in every respect
// (class names, native instance, methods). `fill` is run once, on the first
// access of any kind, with the container itself; it must add the members
// (use TJS_MEMBERENSURE | TJS_IGNOREPROP, like an eager builder would).
// If the object is invalidated or destroyed before the first access, `fill`
// is dropped without being run. The caller owns one reference.
//---------------------------------------------------------------------------
extern iTJSDispatch2* TJSCreateLazyDictionaryObject(std::function<void(iTJSDispatch2*)> fill);
extern iTJSDispatch2* TJSCreateLazyArrayObject(std::function<void(iTJSDispatch2*)> fill);
//---------------------------------------------------------------------------
} // namespace TJS
#endif
