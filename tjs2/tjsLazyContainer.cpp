// SPDX-License-Identifier: GPL-3.0-or-later
// Written for Mikage (https://github.com/Mikage-Next/krkrsdl3); see MIKAGE-NOTICE.md.
//---------------------------------------------------------------------------
// Lazily filled Dictionary / Array objects
//---------------------------------------------------------------------------
#include "tjsCommHead.h"

#include "tjsLazyContainer.h"
#include "tjsArray.h"
#include "tjsDictionary.h"

namespace TJS
{
//---------------------------------------------------------------------------
// Every iTJSDispatch2 entry that can read or write members runs the pending
// fill first, then forwards to the ordinary Dictionary / Array behaviour.
// A call with a null member name addresses the object itself (reading an
// object-valued member goes through PropGet(NULL) of that object), so it must
// not build the tree.
// Not overridden, because they never touch members: AddRef, Release,
// ClassInstanceInfo (class names and finalize/missing names only),
// Reserved1-3, and the tTJSCustomObject helpers that are not virtual.
// Finalize is overridden to drop the pending fill: invalidation and
// destruction must not build the tree just to throw it away.
//---------------------------------------------------------------------------
namespace
{
class tTJSLazyDictionaryObject : public tTJSDictionaryObject
{
    typedef tTJSDictionaryObject inherited;

public:
    void SetFill(std::function<void(iTJSDispatch2*)> fill) { _fill = std::move(fill); }

protected:
    // Dropped, not run: the object is going away or being invalidated.
    void Finalize() override
    {
        _fill = nullptr;
        inherited::Finalize();
    }

private:
    std::function<void(iTJSDispatch2*)> _fill;

    void Ensure()
    {
        if (_fill)
        {
            auto f = std::move(_fill);
            _fill = nullptr;
            f(this);
        }
    }

public:
    tjs_error FuncCall(tjs_uint32 flag,
                       const tjs_char* membername,
                       tjs_uint32* hint,
                       tTJSVariant* result,
                       tjs_int numparams,
                       tTJSVariant** param,
                       iTJSDispatch2* objthis) override;
    tjs_error FuncCallByNum(tjs_uint32 flag,
                            tjs_int num,
                            tTJSVariant* result,
                            tjs_int numparams,
                            tTJSVariant** param,
                            iTJSDispatch2* objthis) override;
    tjs_error PropGet(tjs_uint32 flag,
                      const tjs_char* membername,
                      tjs_uint32* hint,
                      tTJSVariant* result,
                      iTJSDispatch2* objthis) override;
    tjs_error PropGetByNum(tjs_uint32 flag,
                           tjs_int num,
                           tTJSVariant* result,
                           iTJSDispatch2* objthis) override;
    tjs_error PropSet(tjs_uint32 flag,
                      const tjs_char* membername,
                      tjs_uint32* hint,
                      const tTJSVariant* param,
                      iTJSDispatch2* objthis) override;
    tjs_error PropSetByNum(tjs_uint32 flag,
                           tjs_int num,
                           const tTJSVariant* param,
                           iTJSDispatch2* objthis) override;
    tjs_error GetCount(tjs_int* result,
                       const tjs_char* membername,
                       tjs_uint32* hint,
                       iTJSDispatch2* objthis) override;
    tjs_error GetCountByNum(tjs_int* result, tjs_int num, iTJSDispatch2* objthis) override;
    tjs_error PropSetByVS(tjs_uint32 flag,
                          tTJSVariantString* membername,
                          const tTJSVariant* param,
                          iTJSDispatch2* objthis) override;
    tjs_error EnumMembers(tjs_uint32 flag,
                          tTJSVariantClosure* callback,
                          iTJSDispatch2* objthis) override;
    tjs_error DeleteMember(tjs_uint32 flag,
                           const tjs_char* membername,
                           tjs_uint32* hint,
                           iTJSDispatch2* objthis) override;
    tjs_error DeleteMemberByNum(tjs_uint32 flag, tjs_int num, iTJSDispatch2* objthis) override;
    tjs_error Invalidate(tjs_uint32 flag,
                         const tjs_char* membername,
                         tjs_uint32* hint,
                         iTJSDispatch2* objthis) override;
    tjs_error InvalidateByNum(tjs_uint32 flag, tjs_int num, iTJSDispatch2* objthis) override;
    tjs_error IsValid(tjs_uint32 flag,
                      const tjs_char* membername,
                      tjs_uint32* hint,
                      iTJSDispatch2* objthis) override;
    tjs_error IsValidByNum(tjs_uint32 flag, tjs_int num, iTJSDispatch2* objthis) override;
    tjs_error CreateNew(tjs_uint32 flag,
                        const tjs_char* membername,
                        tjs_uint32* hint,
                        iTJSDispatch2** result,
                        tjs_int numparams,
                        tTJSVariant** param,
                        iTJSDispatch2* objthis) override;
    tjs_error CreateNewByNum(tjs_uint32 flag,
                             tjs_int num,
                             iTJSDispatch2** result,
                             tjs_int numparams,
                             tTJSVariant** param,
                             iTJSDispatch2* objthis) override;
    tjs_error IsInstanceOf(tjs_uint32 flag,
                           const tjs_char* membername,
                           tjs_uint32* hint,
                           const tjs_char* classname,
                           iTJSDispatch2* objthis) override;
    tjs_error IsInstanceOfByNum(tjs_uint32 flag,
                                tjs_int num,
                                const tjs_char* classname,
                                iTJSDispatch2* objthis) override;
    tjs_error Operation(tjs_uint32 flag,
                        const tjs_char* membername,
                        tjs_uint32* hint,
                        tTJSVariant* result,
                        const tTJSVariant* param,
                        iTJSDispatch2* objthis) override;
    tjs_error OperationByNum(tjs_uint32 flag,
                             tjs_int num,
                             tTJSVariant* result,
                             const tTJSVariant* param,
                             iTJSDispatch2* objthis) override;
    tjs_error NativeInstanceSupport(tjs_uint32 flag,
                                    tjs_int32 classid,
                                    iTJSNativeInstance** pointer) override;
};

class tTJSLazyArrayObject : public tTJSArrayObject
{
    typedef tTJSArrayObject inherited;

public:
    void SetFill(std::function<void(iTJSDispatch2*)> fill) { _fill = std::move(fill); }

protected:
    // Dropped, not run: the object is going away or being invalidated.
    void Finalize() override
    {
        _fill = nullptr;
        inherited::Finalize();
    }

private:
    std::function<void(iTJSDispatch2*)> _fill;

    void Ensure()
    {
        if (_fill)
        {
            auto f = std::move(_fill);
            _fill = nullptr;
            f(this);
        }
    }

public:
    tjs_error FuncCall(tjs_uint32 flag,
                       const tjs_char* membername,
                       tjs_uint32* hint,
                       tTJSVariant* result,
                       tjs_int numparams,
                       tTJSVariant** param,
                       iTJSDispatch2* objthis) override;
    tjs_error FuncCallByNum(tjs_uint32 flag,
                            tjs_int num,
                            tTJSVariant* result,
                            tjs_int numparams,
                            tTJSVariant** param,
                            iTJSDispatch2* objthis) override;
    tjs_error PropGet(tjs_uint32 flag,
                      const tjs_char* membername,
                      tjs_uint32* hint,
                      tTJSVariant* result,
                      iTJSDispatch2* objthis) override;
    tjs_error PropGetByNum(tjs_uint32 flag,
                           tjs_int num,
                           tTJSVariant* result,
                           iTJSDispatch2* objthis) override;
    tjs_error PropSet(tjs_uint32 flag,
                      const tjs_char* membername,
                      tjs_uint32* hint,
                      const tTJSVariant* param,
                      iTJSDispatch2* objthis) override;
    tjs_error PropSetByNum(tjs_uint32 flag,
                           tjs_int num,
                           const tTJSVariant* param,
                           iTJSDispatch2* objthis) override;
    tjs_error GetCount(tjs_int* result,
                       const tjs_char* membername,
                       tjs_uint32* hint,
                       iTJSDispatch2* objthis) override;
    tjs_error GetCountByNum(tjs_int* result, tjs_int num, iTJSDispatch2* objthis) override;
    tjs_error PropSetByVS(tjs_uint32 flag,
                          tTJSVariantString* membername,
                          const tTJSVariant* param,
                          iTJSDispatch2* objthis) override;
    tjs_error EnumMembers(tjs_uint32 flag,
                          tTJSVariantClosure* callback,
                          iTJSDispatch2* objthis) override;
    tjs_error DeleteMember(tjs_uint32 flag,
                           const tjs_char* membername,
                           tjs_uint32* hint,
                           iTJSDispatch2* objthis) override;
    tjs_error DeleteMemberByNum(tjs_uint32 flag, tjs_int num, iTJSDispatch2* objthis) override;
    tjs_error Invalidate(tjs_uint32 flag,
                         const tjs_char* membername,
                         tjs_uint32* hint,
                         iTJSDispatch2* objthis) override;
    tjs_error InvalidateByNum(tjs_uint32 flag, tjs_int num, iTJSDispatch2* objthis) override;
    tjs_error IsValid(tjs_uint32 flag,
                      const tjs_char* membername,
                      tjs_uint32* hint,
                      iTJSDispatch2* objthis) override;
    tjs_error IsValidByNum(tjs_uint32 flag, tjs_int num, iTJSDispatch2* objthis) override;
    tjs_error CreateNew(tjs_uint32 flag,
                        const tjs_char* membername,
                        tjs_uint32* hint,
                        iTJSDispatch2** result,
                        tjs_int numparams,
                        tTJSVariant** param,
                        iTJSDispatch2* objthis) override;
    tjs_error CreateNewByNum(tjs_uint32 flag,
                             tjs_int num,
                             iTJSDispatch2** result,
                             tjs_int numparams,
                             tTJSVariant** param,
                             iTJSDispatch2* objthis) override;
    tjs_error IsInstanceOf(tjs_uint32 flag,
                           const tjs_char* membername,
                           tjs_uint32* hint,
                           const tjs_char* classname,
                           iTJSDispatch2* objthis) override;
    tjs_error IsInstanceOfByNum(tjs_uint32 flag,
                                tjs_int num,
                                const tjs_char* classname,
                                iTJSDispatch2* objthis) override;
    tjs_error Operation(tjs_uint32 flag,
                        const tjs_char* membername,
                        tjs_uint32* hint,
                        tTJSVariant* result,
                        const tTJSVariant* param,
                        iTJSDispatch2* objthis) override;
    tjs_error OperationByNum(tjs_uint32 flag,
                             tjs_int num,
                             tTJSVariant* result,
                             const tTJSVariant* param,
                             iTJSDispatch2* objthis) override;
    tjs_error NativeInstanceSupport(tjs_uint32 flag,
                                    tjs_int32 classid,
                                    iTJSNativeInstance** pointer) override;
};
} // namespace
//---------------------------------------------------------------------------
tjs_error tTJSLazyDictionaryObject::FuncCall(tjs_uint32 flag,
                                             const tjs_char* membername,
                                             tjs_uint32* hint,
                                             tTJSVariant* result,
                                             tjs_int numparams,
                                             tTJSVariant** param,
                                             iTJSDispatch2* objthis)
{
    // A null name addresses the object itself, not a member.
    if (membername)
        Ensure();
    return inherited::FuncCall(flag, membername, hint, result, numparams, param, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyDictionaryObject::FuncCallByNum(tjs_uint32 flag,
                                                  tjs_int num,
                                                  tTJSVariant* result,
                                                  tjs_int numparams,
                                                  tTJSVariant** param,
                                                  iTJSDispatch2* objthis)
{
    Ensure();
    return inherited::FuncCallByNum(flag, num, result, numparams, param, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyDictionaryObject::PropGet(tjs_uint32 flag,
                                            const tjs_char* membername,
                                            tjs_uint32* hint,
                                            tTJSVariant* result,
                                            iTJSDispatch2* objthis)
{
    // A null name addresses the object itself, not a member.
    if (membername)
        Ensure();
    return inherited::PropGet(flag, membername, hint, result, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyDictionaryObject::PropGetByNum(tjs_uint32 flag,
                                                 tjs_int num,
                                                 tTJSVariant* result,
                                                 iTJSDispatch2* objthis)
{
    Ensure();
    return inherited::PropGetByNum(flag, num, result, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyDictionaryObject::PropSet(tjs_uint32 flag,
                                            const tjs_char* membername,
                                            tjs_uint32* hint,
                                            const tTJSVariant* param,
                                            iTJSDispatch2* objthis)
{
    // A null name addresses the object itself, not a member.
    if (membername)
        Ensure();
    return inherited::PropSet(flag, membername, hint, param, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyDictionaryObject::PropSetByNum(tjs_uint32 flag,
                                                 tjs_int num,
                                                 const tTJSVariant* param,
                                                 iTJSDispatch2* objthis)
{
    Ensure();
    return inherited::PropSetByNum(flag, num, param, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyDictionaryObject::GetCount(tjs_int* result,
                                             const tjs_char* membername,
                                             tjs_uint32* hint,
                                             iTJSDispatch2* objthis)
{
    Ensure();
    return inherited::GetCount(result, membername, hint, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyDictionaryObject::GetCountByNum(tjs_int* result,
                                                  tjs_int num,
                                                  iTJSDispatch2* objthis)
{
    Ensure();
    return inherited::GetCountByNum(result, num, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyDictionaryObject::PropSetByVS(tjs_uint32 flag,
                                                tTJSVariantString* membername,
                                                const tTJSVariant* param,
                                                iTJSDispatch2* objthis)
{
    // A null name addresses the object itself, not a member.
    if (membername)
        Ensure();
    return inherited::PropSetByVS(flag, membername, param, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyDictionaryObject::EnumMembers(tjs_uint32 flag,
                                                tTJSVariantClosure* callback,
                                                iTJSDispatch2* objthis)
{
    Ensure();
    return inherited::EnumMembers(flag, callback, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyDictionaryObject::DeleteMember(tjs_uint32 flag,
                                                 const tjs_char* membername,
                                                 tjs_uint32* hint,
                                                 iTJSDispatch2* objthis)
{
    // A null name addresses the object itself, not a member.
    if (membername)
        Ensure();
    return inherited::DeleteMember(flag, membername, hint, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyDictionaryObject::DeleteMemberByNum(tjs_uint32 flag,
                                                      tjs_int num,
                                                      iTJSDispatch2* objthis)
{
    Ensure();
    return inherited::DeleteMemberByNum(flag, num, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyDictionaryObject::Invalidate(tjs_uint32 flag,
                                               const tjs_char* membername,
                                               tjs_uint32* hint,
                                               iTJSDispatch2* objthis)
{
    // A null name addresses the object itself, not a member.
    if (membername)
        Ensure();
    return inherited::Invalidate(flag, membername, hint, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyDictionaryObject::InvalidateByNum(tjs_uint32 flag,
                                                    tjs_int num,
                                                    iTJSDispatch2* objthis)
{
    Ensure();
    return inherited::InvalidateByNum(flag, num, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyDictionaryObject::IsValid(tjs_uint32 flag,
                                            const tjs_char* membername,
                                            tjs_uint32* hint,
                                            iTJSDispatch2* objthis)
{
    // A null name addresses the object itself, not a member.
    if (membername)
        Ensure();
    return inherited::IsValid(flag, membername, hint, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyDictionaryObject::IsValidByNum(tjs_uint32 flag,
                                                 tjs_int num,
                                                 iTJSDispatch2* objthis)
{
    Ensure();
    return inherited::IsValidByNum(flag, num, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyDictionaryObject::CreateNew(tjs_uint32 flag,
                                              const tjs_char* membername,
                                              tjs_uint32* hint,
                                              iTJSDispatch2** result,
                                              tjs_int numparams,
                                              tTJSVariant** param,
                                              iTJSDispatch2* objthis)
{
    // A null name addresses the object itself, not a member.
    if (membername)
        Ensure();
    return inherited::CreateNew(flag, membername, hint, result, numparams, param, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyDictionaryObject::CreateNewByNum(tjs_uint32 flag,
                                                   tjs_int num,
                                                   iTJSDispatch2** result,
                                                   tjs_int numparams,
                                                   tTJSVariant** param,
                                                   iTJSDispatch2* objthis)
{
    Ensure();
    return inherited::CreateNewByNum(flag, num, result, numparams, param, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyDictionaryObject::IsInstanceOf(tjs_uint32 flag,
                                                 const tjs_char* membername,
                                                 tjs_uint32* hint,
                                                 const tjs_char* classname,
                                                 iTJSDispatch2* objthis)
{
    // A null name addresses the object itself, not a member.
    if (membername)
        Ensure();
    return inherited::IsInstanceOf(flag, membername, hint, classname, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyDictionaryObject::IsInstanceOfByNum(tjs_uint32 flag,
                                                      tjs_int num,
                                                      const tjs_char* classname,
                                                      iTJSDispatch2* objthis)
{
    Ensure();
    return inherited::IsInstanceOfByNum(flag, num, classname, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyDictionaryObject::Operation(tjs_uint32 flag,
                                              const tjs_char* membername,
                                              tjs_uint32* hint,
                                              tTJSVariant* result,
                                              const tTJSVariant* param,
                                              iTJSDispatch2* objthis)
{
    // A null name addresses the object itself, not a member.
    if (membername)
        Ensure();
    return inherited::Operation(flag, membername, hint, result, param, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyDictionaryObject::OperationByNum(tjs_uint32 flag,
                                                   tjs_int num,
                                                   tTJSVariant* result,
                                                   const tTJSVariant* param,
                                                   iTJSDispatch2* objthis)
{
    Ensure();
    return inherited::OperationByNum(flag, num, result, param, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyDictionaryObject::NativeInstanceSupport(tjs_uint32 flag,
                                                          tjs_int32 classid,
                                                          iTJSNativeInstance** pointer)
{
    Ensure();
    return inherited::NativeInstanceSupport(flag, classid, pointer);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyArrayObject::FuncCall(tjs_uint32 flag,
                                        const tjs_char* membername,
                                        tjs_uint32* hint,
                                        tTJSVariant* result,
                                        tjs_int numparams,
                                        tTJSVariant** param,
                                        iTJSDispatch2* objthis)
{
    // A null name addresses the object itself, not a member.
    if (membername)
        Ensure();
    return inherited::FuncCall(flag, membername, hint, result, numparams, param, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyArrayObject::FuncCallByNum(tjs_uint32 flag,
                                             tjs_int num,
                                             tTJSVariant* result,
                                             tjs_int numparams,
                                             tTJSVariant** param,
                                             iTJSDispatch2* objthis)
{
    Ensure();
    return inherited::FuncCallByNum(flag, num, result, numparams, param, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyArrayObject::PropGet(tjs_uint32 flag,
                                       const tjs_char* membername,
                                       tjs_uint32* hint,
                                       tTJSVariant* result,
                                       iTJSDispatch2* objthis)
{
    // A null name addresses the object itself, not a member.
    if (membername)
        Ensure();
    return inherited::PropGet(flag, membername, hint, result, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyArrayObject::PropGetByNum(tjs_uint32 flag,
                                            tjs_int num,
                                            tTJSVariant* result,
                                            iTJSDispatch2* objthis)
{
    Ensure();
    return inherited::PropGetByNum(flag, num, result, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyArrayObject::PropSet(tjs_uint32 flag,
                                       const tjs_char* membername,
                                       tjs_uint32* hint,
                                       const tTJSVariant* param,
                                       iTJSDispatch2* objthis)
{
    // A null name addresses the object itself, not a member.
    if (membername)
        Ensure();
    return inherited::PropSet(flag, membername, hint, param, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyArrayObject::PropSetByNum(tjs_uint32 flag,
                                            tjs_int num,
                                            const tTJSVariant* param,
                                            iTJSDispatch2* objthis)
{
    Ensure();
    return inherited::PropSetByNum(flag, num, param, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyArrayObject::GetCount(tjs_int* result,
                                        const tjs_char* membername,
                                        tjs_uint32* hint,
                                        iTJSDispatch2* objthis)
{
    Ensure();
    return inherited::GetCount(result, membername, hint, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyArrayObject::GetCountByNum(tjs_int* result, tjs_int num, iTJSDispatch2* objthis)
{
    Ensure();
    return inherited::GetCountByNum(result, num, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyArrayObject::PropSetByVS(tjs_uint32 flag,
                                           tTJSVariantString* membername,
                                           const tTJSVariant* param,
                                           iTJSDispatch2* objthis)
{
    // A null name addresses the object itself, not a member.
    if (membername)
        Ensure();
    return inherited::PropSetByVS(flag, membername, param, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyArrayObject::EnumMembers(tjs_uint32 flag,
                                           tTJSVariantClosure* callback,
                                           iTJSDispatch2* objthis)
{
    Ensure();
    return inherited::EnumMembers(flag, callback, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyArrayObject::DeleteMember(tjs_uint32 flag,
                                            const tjs_char* membername,
                                            tjs_uint32* hint,
                                            iTJSDispatch2* objthis)
{
    // A null name addresses the object itself, not a member.
    if (membername)
        Ensure();
    return inherited::DeleteMember(flag, membername, hint, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyArrayObject::DeleteMemberByNum(tjs_uint32 flag,
                                                 tjs_int num,
                                                 iTJSDispatch2* objthis)
{
    Ensure();
    return inherited::DeleteMemberByNum(flag, num, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyArrayObject::Invalidate(tjs_uint32 flag,
                                          const tjs_char* membername,
                                          tjs_uint32* hint,
                                          iTJSDispatch2* objthis)
{
    // A null name addresses the object itself, not a member.
    if (membername)
        Ensure();
    return inherited::Invalidate(flag, membername, hint, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyArrayObject::InvalidateByNum(tjs_uint32 flag, tjs_int num, iTJSDispatch2* objthis)
{
    Ensure();
    return inherited::InvalidateByNum(flag, num, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyArrayObject::IsValid(tjs_uint32 flag,
                                       const tjs_char* membername,
                                       tjs_uint32* hint,
                                       iTJSDispatch2* objthis)
{
    // A null name addresses the object itself, not a member.
    if (membername)
        Ensure();
    return inherited::IsValid(flag, membername, hint, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyArrayObject::IsValidByNum(tjs_uint32 flag, tjs_int num, iTJSDispatch2* objthis)
{
    Ensure();
    return inherited::IsValidByNum(flag, num, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyArrayObject::CreateNew(tjs_uint32 flag,
                                         const tjs_char* membername,
                                         tjs_uint32* hint,
                                         iTJSDispatch2** result,
                                         tjs_int numparams,
                                         tTJSVariant** param,
                                         iTJSDispatch2* objthis)
{
    // A null name addresses the object itself, not a member.
    if (membername)
        Ensure();
    return inherited::CreateNew(flag, membername, hint, result, numparams, param, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyArrayObject::CreateNewByNum(tjs_uint32 flag,
                                              tjs_int num,
                                              iTJSDispatch2** result,
                                              tjs_int numparams,
                                              tTJSVariant** param,
                                              iTJSDispatch2* objthis)
{
    Ensure();
    return inherited::CreateNewByNum(flag, num, result, numparams, param, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyArrayObject::IsInstanceOf(tjs_uint32 flag,
                                            const tjs_char* membername,
                                            tjs_uint32* hint,
                                            const tjs_char* classname,
                                            iTJSDispatch2* objthis)
{
    // A null name addresses the object itself, not a member.
    if (membername)
        Ensure();
    return inherited::IsInstanceOf(flag, membername, hint, classname, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyArrayObject::IsInstanceOfByNum(tjs_uint32 flag,
                                                 tjs_int num,
                                                 const tjs_char* classname,
                                                 iTJSDispatch2* objthis)
{
    Ensure();
    return inherited::IsInstanceOfByNum(flag, num, classname, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyArrayObject::Operation(tjs_uint32 flag,
                                         const tjs_char* membername,
                                         tjs_uint32* hint,
                                         tTJSVariant* result,
                                         const tTJSVariant* param,
                                         iTJSDispatch2* objthis)
{
    // A null name addresses the object itself, not a member.
    if (membername)
        Ensure();
    return inherited::Operation(flag, membername, hint, result, param, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyArrayObject::OperationByNum(tjs_uint32 flag,
                                              tjs_int num,
                                              tTJSVariant* result,
                                              const tTJSVariant* param,
                                              iTJSDispatch2* objthis)
{
    Ensure();
    return inherited::OperationByNum(flag, num, result, param, objthis);
}
//---------------------------------------------------------------------------
tjs_error tTJSLazyArrayObject::NativeInstanceSupport(tjs_uint32 flag,
                                                     tjs_int32 classid,
                                                     iTJSNativeInstance** pointer)
{
    Ensure();
    return inherited::NativeInstanceSupport(flag, classid, pointer);
}
//---------------------------------------------------------------------------
//---------------------------------------------------------------------------
iTJSDispatch2* TJSCreateLazyDictionaryObject(std::function<void(iTJSDispatch2*)> fill)
{
    iTJSDispatch2* obj = TJSCreateDictionaryObjectWithFactory(
        []() -> tTJSDictionaryObject* { return new tTJSLazyDictionaryObject(); });
    static_cast<tTJSLazyDictionaryObject*>(obj)->SetFill(std::move(fill));
    return obj;
}
//---------------------------------------------------------------------------
iTJSDispatch2* TJSCreateLazyArrayObject(std::function<void(iTJSDispatch2*)> fill)
{
    iTJSDispatch2* obj = TJSCreateArrayObjectWithFactory([]() -> tTJSArrayObject*
                                                         { return new tTJSLazyArrayObject(); });
    static_cast<tTJSLazyArrayObject*>(obj)->SetFill(std::move(fill));
    return obj;
}
//---------------------------------------------------------------------------
} // namespace TJS
