#pragma once

#include "IPlug_include_in_plug_hdr.h"
#include "../FMR_Library/FMR_Lib/FMR_DSP_float.h"
#include "../FMR_Library/FMR_Pedal/IPedal.h"

#include "../FMR_Library/FMR_Pedal/PedalConst.h"

#include <atomic>
#include <memory>
#include <array>

enum GtBe_EParams
{
  GtBe_kGain=0,
  GtBe_kTone,
  GtBe_kVolume,
  GtBe_kClip,
  GtBe_kComp,
  GtBe_kShape,
  GtBe_kFootSw,
  GtBe_kNumParams	
};

enum GtBe_EControlTags
{
  GtBe_kCtrlInputLED = 0,
  GtBe_kCtrlOutputLED,
  GtBe_kCtrlLED,
  GtBe_kNumLeds
};

template <typename T> class FMR_RateAdapter;
class ND_GreatBungle;

class GreatBungleDSP : public IPedal
{
public:
  struct Parameters
  {
    float gain = 0.3f;
    float tone = 0.7f;
    float volume = 0.5f;

    float clip = 0.0f;
    float comp = 0.5f;
    float shape = 0.0f;

    int footSw = 1;
  };
  
  GreatBungleDSP();
  ~GreatBungleDSP();

  GreatBungleDSP(const GreatBungleDSP&) = delete;
  GreatBungleDSP& operator=(const GreatBungleDSP&) = delete;

  void Reset(double sampleRate, int blockSize);

  void ProcessBlock(iplug::sample** inputs, iplug::sample** outputs, int nFrames, int nChans);

  int GetLatency() const;

  // IPedal (utilisé par le board : moteur seul, 48 kHz, en place)
  const char* Id() const override { return "GreatBungle"; }
  
  int NumParams() const override { return GtBe_kNumParams; }
  int NumLeds() const override { return GtBe_kNumLeds; }

  const char* ParamName(int k) const override;
  float ParamDefault(int k) const override;
  void SetParam(int k, float norm) override;
  void ResetEngine() override;
  void Process(iplug::sample** io, int nFrames, int nChans) override
  {
    ProcessEngine(io, io, nFrames, nChans, mParams);
  }

  void SetLed(int led, float color, float value, int decay);
  float GetLedColor(int led);
  float GetLedValue(int led);
  int GetLedDecay(int led);
  
  void setDisplayedLed(bool value) {displayedLed = value;}

private:
  void ProcessEngine(iplug::sample** inputs, iplug::sample** outputs, int nFrames, int nChans, const Parameters& params);
  void levelColorLed(int led, float level, float fullScale, float greenAt, float orangeAt);

  Parameters mParams;
  
  std::unique_ptr<ND_GreatBungle> mDrive;
  std::unique_ptr<FMR_RateAdapter<iplug::sample>> mRate;
  
  bool displayedLed = false;

  FilterFloat_t filterGain, filterTone, filterVolume, filterComp;
  float currentGain = 0.0f, currentTone = 0.0f, currentVolume = 0.0f, currentComp = 0.0f;

  struct myLed
  {
      float color = 0.0f;
      float value = 0.0f;
      int decay = 0;
  };
  std::array<myLed, GtBe_kNumLeds> pedalLed;
};
