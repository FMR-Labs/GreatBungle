#pragma once

#include "IPlug_include_in_plug_hdr.h"
#include "GreatBungleDSP.h"

using namespace iplug;
using namespace igraphics;

const int kNumPresets = 1;

class GreatBungle final : public Plugin
{
public:
  GreatBungle(const InstanceInfo& info);
  ~GreatBungle() override = default;

  void OnIdle() override;

#if IPLUG_DSP
  void ProcessBlock(sample** inputs, sample** outputs, int nFrames) override;
  void OnReset() override;

private:
  GreatBungleDSP mDSP;
#endif
};
