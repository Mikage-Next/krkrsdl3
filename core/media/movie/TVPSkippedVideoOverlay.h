// SPDX-License-Identifier: GPL-3.0-or-later
// Written for Mikage (https://github.com/Mikage-Next/krkrsdl3); see MIKAGE-NOTICE.md.
#pragma once

#include "krmovie.h"

// A do-nothing stand-in for a movie on the host's skip list (see
// TVPSkippedMovies.h). tTJSNI_VideoOverlay::Open uses it instead of opening the
// stream and creating a real player, so nothing is probed or decoded. It never
// plays: the wrapper reports the end-of-playback status itself.
//
// Every getter writes its output parameter and reports a stopped, empty movie.
// The video size is 1x1 rather than 0x0 because the layer mode path of Open
// rejects an empty size. GetFrontBuffer returns nullptr; nothing ever asks for
// it, because no frame update event is posted by this class.
//
// Reference counting mirrors the real players: one reference at creation, and
// Release() deletes the object when the count reaches zero.
class tTVPSkippedVideoOverlay final : public iTVPVideoOverlay
{
    uint32_t refCount_ = 1;

public:
    void AddRef() override { ++refCount_; }
    void Release() override
    {
        if (--refCount_ == 0)
            delete this;
    }

    void SetWindow(class tTJSNI_Window*) override {}
    void SetMessageDrainWindow(void*) override {}
    void SetRect(int, int, int, int) override {}
    void SetVisible(bool) override {}
    void Play() override {}
    void Stop() override {}
    void Pause() override {}
    void SetPosition(uint64_t) override {}
    void GetPosition(uint64_t* tick) override { *tick = 0; }
    void GetStatus(tTVPVideoStatus* status) override { *status = vsStopped; }

    void Rewind() override {}
    void SetFrame(int) override {}
    void GetFrame(int* f) override { *f = 0; }
    void GetFPS(double* f) override { *f = 0.0; }
    void GetNumberOfFrame(int* f) override { *f = 0; }
    void GetTotalTime(int64_t* t) override { *t = 0; }

    void GetVideoSize(long* width, long* height) override
    {
        *width = 1;
        *height = 1;
    }
    tTVPBaseTexture* GetFrontBuffer() override { return nullptr; }
    void SetVideoBuffer(tTVPBaseTexture*, tTVPBaseTexture*, long) override {}

    void SetStopFrame(int) override {}
    void GetStopFrame(int* frame) override { *frame = 0; }
    void SetDefaultStopFrame() override {}

    void SetPlayRate(double) override {}
    void GetPlayRate(double* rate) override { *rate = 1.0; }

    void SetAudioBalance(long) override {}
    void GetAudioBalance(long* balance) override { *balance = 0; }
    void SetAudioVolume(long) override {}
    void GetAudioVolume(long* volume) override { *volume = 0; }

    void GetNumberOfAudioStream(unsigned long* streamCount) override { *streamCount = 0; }
    void SelectAudioStream(unsigned long) override {}
    void GetEnableAudioStreamNum(long* num) override { *num = -1; }
    void DisableAudioStream() override {}

    void GetNumberOfVideoStream(unsigned long* streamCount) override { *streamCount = 0; }
    void SelectVideoStream(unsigned long) override {}
    void GetEnableVideoStreamNum(long* num) override { *num = -1; }

    void SetMixingBitmap(class tTVPBaseTexture*, float) override {}
    void ResetMixingBitmap() override {}

    void SetMixingMovieAlpha(float) override {}
    void GetMixingMovieAlpha(float* a) override { *a = 0.0f; }
    void SetMixingMovieBGColor(unsigned long) override {}
    void GetMixingMovieBGColor(unsigned long* col) override { *col = 0; }

    void PresentVideoImage() override {}

    void GetContrastRangeMin(float* v) override { *v = 0.0f; }
    void GetContrastRangeMax(float* v) override { *v = 0.0f; }
    void GetContrastDefaultValue(float* v) override { *v = 0.0f; }
    void GetContrastStepSize(float* v) override { *v = 0.0f; }
    void GetContrast(float* v) override { *v = 0.0f; }
    void SetContrast(float) override {}
    void GetBrightnessRangeMin(float* v) override { *v = 0.0f; }
    void GetBrightnessRangeMax(float* v) override { *v = 0.0f; }
    void GetBrightnessDefaultValue(float* v) override { *v = 0.0f; }
    void GetBrightnessStepSize(float* v) override { *v = 0.0f; }
    void GetBrightness(float* v) override { *v = 0.0f; }
    void SetBrightness(float) override {}
    void GetHueRangeMin(float* v) override { *v = 0.0f; }
    void GetHueRangeMax(float* v) override { *v = 0.0f; }
    void GetHueDefaultValue(float* v) override { *v = 0.0f; }
    void GetHueStepSize(float* v) override { *v = 0.0f; }
    void GetHue(float* v) override { *v = 0.0f; }
    void SetHue(float) override {}
    void GetSaturationRangeMin(float* v) override { *v = 0.0f; }
    void GetSaturationRangeMax(float* v) override { *v = 0.0f; }
    void GetSaturationDefaultValue(float* v) override { *v = 0.0f; }
    void GetSaturationStepSize(float* v) override { *v = 0.0f; }
    void GetSaturation(float* v) override { *v = 0.0f; }
    void SetSaturation(float) override {}

    void SetLoopSegement(int, int) override {}
};

/// True when `overlay` is the stand-in for a skipped movie.
inline bool TVPIsSkippedVideoOverlay(const iTVPVideoOverlay* overlay)
{
    return dynamic_cast<const tTVPSkippedVideoOverlay*>(overlay) != nullptr;
}
