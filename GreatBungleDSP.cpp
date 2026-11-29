
#include "GreatBungleDSP.h"

#include "../FMR_Library/FMR_Lib/FMR_Neural.h"
#include "../FMR_Library/FMR_NeuralDrive/FMR_GreatBungle.h"
#include "../FMR_Library/FMR_Lib/FMR_Resampler.h"
#include "../FMR_Library/FMR_Lib/FMR_ConvPot.h"

#include <algorithm>
#include <cmath>

using iplug::sample;

namespace
{
  // Ordre = EParams du VST3 autonome (hors footswitch). Noms stables : ne jamais les renommer.
  constexpr const char* kParamNames[] = { "gain", "tone", "volume", "clip", "comp", "shape", "footsw"};

  // Valeurs initiales de GreatBungle.cpp, normalisées 0..1.
  // valeurs redondantes avec Parameters dans GreatBungleDSP.h ! Est-ce que l'on peut se passer de l'un ou de l'autres ?
  constexpr float kParamDefaults[] = { 0.3f, 0.7f, 0.5f, 0.0f, 0.5f, 0.0f, 1.0f };

  inline float Clamp01(float val) { return std::clamp(val, 0.0f, 1.0f); }
  inline int Steps(float val, int n) { return static_cast<int>(std::lround(Clamp01(val) * n)); }
}

GreatBungleDSP::GreatBungleDSP()
{
  mDrive = std::make_unique<ND_GreatBungle>();
  mRate = std::make_unique<FMR_RateAdapter<sample>>();
}

GreatBungleDSP::~GreatBungleDSP() = default;

void GreatBungleDSP::Reset(double sampleRate, int blockSize)
{
  // Le moteur tourne à 48 kHz ; le resampler adapte la fréquence du host.
  mRate->Init(sampleRate, std::max(blockSize, 64));
  ResetEngine();
}

void GreatBungleDSP::ResetEngine()
{
  InitFilter(&filterGain, 10.0f, LP_1st_order, 1.0f);
  InitFilter(&filterTone, 10.0f, LP_1st_order, 1.0f);
  InitFilter(&filterVolume, 10.0f, LP_1st_order, 1.0f);
  InitFilter(&filterComp, 10.0f, LP_1st_order, 1.0f);

  currentGain = 0.0f, currentVolume = 0.0f;
  currentTone = 0.0f, currentComp = 0.0f;
}

int GreatBungleDSP::GetLatency() const
{
  return mRate->Latency();
}

void GreatBungleDSP::SetLed(int led, float color, float value, int decay)
{
    pedalLed[led].color = color;
    pedalLed[led].value = value;
    pedalLed[led].decay = decay;
}

float GreatBungleDSP::GetLedColor(int led)
{
    return pedalLed[led].color;
}

float GreatBungleDSP::GetLedValue(int led)
{
    return pedalLed[led].value;
}

int GreatBungleDSP::GetLedDecay(int led)
{
    return pedalLed[led].decay;
}

const char* GreatBungleDSP::ParamName(int k) const
{
  return (k >= 0 && k < GtBe_kNumParams) ? kParamNames[k] : "";
}

float GreatBungleDSP::ParamDefault(int k) const
{
  return (k >= 0 && k < GtBe_kNumParams) ? kParamDefaults[k] : 0.5f;
}

void GreatBungleDSP::SetParam(int k, float val)
{
  switch (k)
  {
    case GtBe_kGain:	mParams.gain = 0.001f + Clamp01(val) * 0.998f;	break;
    case GtBe_kTone:	mParams.tone = Clamp01(val);	break;
    case GtBe_kVolume:	mParams.volume = PotCurve_0_23[static_cast<unsigned short int>(Steps(val, 4095))]; break;

    case GtBe_kClip:	mParams.clip = Steps(val, 1); break;
    case GtBe_kComp:	mParams.comp = 0.001f + Clamp01(val) * 0.998f;	break;
    case GtBe_kShape:	mParams.shape = Steps(val, 2); break;

    case GtBe_kFootSw:	mParams.footSw = Steps(val, 1); break;
    default: break;
  }
}

void GreatBungleDSP::ProcessBlock( sample** inputs, sample** outputs, int nFrames, int nChans )
{
  if (mRate->Active())
  {
    // Host -> 48 kHz -> moteur -> host, par tranches <= MaxBlock().
    for (int done = 0; done < nFrames; )
    {
      const int n = std::min(nFrames - done, mRate->MaxBlock());

      sample* in[ND_GREAT_BUNGLE_NB_CHANNELS];
      sample* out[ND_GREAT_BUNGLE_NB_CHANNELS];

      for (int c = 0; c < nChans; c++)
      {
        in[c] = inputs[c] + done;
        out[c] = outputs[c] + done;
      }

      const int n48 = mRate->ToEngine(in, n, nChans);
      ProcessEngine(mRate->Planar(), mRate->Planar(), n48, nChans, mParams);
      mRate->FromEngine(n48, out, n, nChans);

      done += n;
    }
  }
  else
  {
    ProcessEngine(inputs, outputs, nFrames, nChans, mParams);
  }
}

void GreatBungleDSP::levelColorLed(int led, float level, float fullScale, float greenAt, float orangeAt)
{
  
  const float normalized = std::clamp(level / fullScale, 0.0f, 1.0f);
  
  if (normalized < 0.005f)	pedalLed[led].value = 0.0f;	// éteinte
  else					    pedalLed[led].value = 1.0f;	// allumée

  if (normalized < greenAt)			pedalLed[led].color = LedVerte;
  else if (normalized < orangeAt)	pedalLed[led].color = LedOrange;
  else								pedalLed[led].color = LedRouge;

  if( displayedLed )	pedalLed[led].decay = LedDecay;
  else  				pedalLed[led].decay = 0;
}

void GreatBungleDSP::ProcessEngine(sample** inputs, sample** outputs, int nFrames, int nChans, const Parameters& params)
{
  float inputPeak = 0.0f;
  float outputPeak = 0.0f;

  mDrive->Request(params.clip);
  mDrive->SetEQ(params.shape);

  for (int s = 0; s < nFrames; s++)
  {
	currentGain = Filter1st(&filterGain, params.gain);
	currentTone = Filter1st(&filterTone, params.tone);
	currentVolume = Filter1st(&filterVolume, params.volume);
	currentComp = Filter1st(&filterComp, params.comp);

	mDrive->Tick();
	  
    for (int c = 0; c < nChans; c++)
    {
      if( params.footSw == 1 )
	  {
        SetLed(GtBe_kCtrlLED, LedRouge, 1.0f, 0);
	    const float input = inputs[c][s];
        inputPeak = std::max(inputPeak, std::fabs(input));
	    levelColorLed(GtBe_kCtrlInputLED, inputPeak, 4.5f, moins9dB, moins3dB);

		const float output = currentVolume * mDrive->Process(c, (float)std::clamp(input, -4.5f, 4.5f), currentGain, currentComp, currentTone );
	    
        outputPeak = std::max(outputPeak, std::fabs(output));
	    levelColorLed(GtBe_kCtrlOutputLED, outputPeak, 2.0f, moins9dB, moins3dB);

	  	outputs[c][s] = output;
	  }
      else
      {
        outputs[c][s] = inputs[c][s];
        SetLed(GtBe_kCtrlLED, LedRouge, 0.0f, 0);
        SetLed(GtBe_kCtrlInputLED, LedVerte, 0.0f, 0);
        SetLed(GtBe_kCtrlOutputLED, LedVerte, 0.0f, 0);
      }
    }
  }
}
