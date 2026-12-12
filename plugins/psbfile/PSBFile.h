#pragma once

#include <memory>

#include "tjsNative.h"
#include "tjsDictionary.h"

#include "PSBMedia.h"
#include "PSBData.h"

class tTVPMemoryStream;
// Mikage (GPL-3.0-or-later): defined in PSBFile.cpp.
struct PSBTreeSource;

// Reads a whole PSB into memory, decompressing an MDF wrapper. Takes
// ownership of src (deleted, also on failure). Returns null on failure.
tTVPMemoryStream* PSBReadDecompressed(tTJSBinaryStream* src);

//---------------------------------------------------------------------------
// tTJSNI_PsbFile
//---------------------------------------------------------------------------
class tTJSNI_PsbFile : public tTJSNativeInstance
{
    typedef tTJSNativeInstance inherited;

public:
    tTJSNI_PsbFile();
    tjs_error Construct(tjs_int numparams, tTJSVariant** param, iTJSDispatch2* tjs_obj);
    void Invalidate();
    void Destruct() override;

    bool load(const ttstr& filePath);
    bool loadFromStream(tTJSBinaryStream* filePtr, const ttstr& filePath);
    tTJSVariant root();

    // Reads the resource names and offsets of a decompressed PSB into out,
    // leaving each Data void. Builds no TJS objects and registers nothing
    // with psb://, so it can run on loader threads. data is not modified.
    static bool scanResources(const tjs_uint8* data, tjs_uint64 size, PSB::PSBMediaInfo& out);

private:
    iTJSDispatch2* Owner;
    // psb:// key this instance registered, if any.
    ttstr _mediaKey;

    // Drops the tree; its containers are freed over the next frames.
    void releaseTree();
    void detachMedia();
    void dropMedia();

    // Mikage (GPL-3.0-or-later): the decompressed bytes, the parsed tables
    // and the tree reader. Lazy tree nodes keep it alive after this instance
    // is gone, so it is shared.
    std::shared_ptr<PSBTreeSource> _source;
    PSB::PSBMediaInfo _resources;
    tTJSVariant _root;
};

//---------------------------------------------------------------------------
// tTJSNC_PsbFile
//---------------------------------------------------------------------------
class tTJSNC_PsbFile : public tTJSNativeClass
{
    typedef tTJSNativeClass inherited;

public:
    tTJSNC_PsbFile();

    static tjs_uint32 ClassID;

protected:
    tTJSNativeInstance* CreateNativeInstance();
};
//---------------------------------------------------------------------------
tTJSNativeClass* TVPCreateNativeClass_PsbFile();
