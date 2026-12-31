
#include "GreatBungleGUI.h"
#include "IControls.h"
#include "../FMR_Library/FMR_Pedal/PedalFactory.h"

#ifdef __APPLE__
  #include "mac_assets.h"
  #define LOAD_BMP(file, data, n)     pGraphics->LoadBitmap(file, data, sizeof(data), n)
#else
  #define LOAD_BMP(file, data, n)     pGraphics->LoadBitmap(file, n)
#endif

// Levier 2 positions sur bitmap à 3 frames : ne s'arrête jamais au milieu.
class IBSnapLeverControl : public iplug::igraphics::IBKnobControl
{
public:
  using IBKnobControl::IBKnobControl;

  void OnMouseDrag(float x, float y, float dX, float dY, const iplug::igraphics::IMouseMod& mod) override
  {
    IBKnobControl::OnMouseDrag(x, y, dX, dY, mod);
    SetValue(GetValue() < 0.5 ? 0.0 : 1.0);
    SetDirty(true);                      // renvoie la valeur snappée au paramètre
  }

  void OnMouseUp(float x, float y, const iplug::igraphics::IMouseMod& mod) override
  {
    SetValue(GetValue() < 0.5 ? 0.0 : 1.0);
    SetDirty(true);
	
	IBKnobControl::OnMouseUp(x, y, mod);
  }
};

void GreatBungleGUI::Build(iplug::igraphics::IGraphics* pGraphics, float x, float y, int slot, bool displayLed)
{
	using namespace iplug::igraphics;

	const IBitmap knobBitmap = LOAD_BMP(KNOB_FN, kKnob, 101);
	const IBitmap switchBitmap = LOAD_BMP(SWITCH_FN, kSwitch, 3);
	const IBitmap footswBitmap = LOAD_BMP(FOOTSW_FN, kFootSw, 2);
	const IBitmap boitierBitmap = LOAD_BMP(BOITIER_FN, kBoitier, 1);

	const IBitmap fondBitmap = LOAD_BMP(GREATBUNGLE_FN, kGreatBungle, 1);

	auto at = [&](const IRECT& r) { return r.GetTranslated(x, y); };

	//  x /  y     
	// 42 / 81		126 / 81	210 / 81
	// 42 / 200		126 / 200	210 / 200
	//				126 / 337
	//				126 / 415

	// 49 / 129		133 / 129	217 / 129
	// 49 / 248		133 / 248	217 / 248
	//				133 / 385
	//				133 / 463

	const IRECT boitier = at(IRECT(0, 0, 266, 535));
	const IRECT ledCtrl = at(IRECT(84, 337, 182, 435));
	const IRECT faceAvant = at(IRECT(7, 48, 259, 528));

	const IRECT gainKnob = at(IRECT(0, 80, 98, 178));
	const IRECT toneKnob = at(IRECT(84, 80, 182, 178));
	const IRECT volumeKnob = at(IRECT(165, 80, 263, 178));
	const IRECT volumeLed = at(IRECT(145, 60, 283, 198));

	const IRECT clipSwitch = at(IRECT(0, 199, 98, 297));
	const IRECT compKnob = at(IRECT(84, 199, 182, 297));
	const IRECT shapeSwitch = at(IRECT(165, 199, 263, 297));

	const IRECT footSwitch = at(IRECT(84, 414, 182, 512));
	const IRECT inputLed = at(IRECT(64, 394, 202, 532));
	
	pGraphics->AttachControl(new IBitmapControl(boitier, boitierBitmap));
	pGraphics->AttachControl(new iplug::igraphics::ILEDControl(ledCtrl, LedRouge), slot + GtBe_kCtrlLED + kNumStartLED);
	pGraphics->AttachControl(new IBitmapControl(faceAvant, fondBitmap));

	pGraphics->AttachControl(new IBKnobControl(gainKnob, knobBitmap, slot + GtBe_kGain));
	pGraphics->AttachControl(new IBKnobControl(toneKnob, knobBitmap, slot + GtBe_kTone));
	pGraphics->AttachControl(new IBKnobControl(volumeKnob, knobBitmap, slot + GtBe_kVolume));

	pGraphics->AttachControl(new IBSnapLeverControl(clipSwitch, switchBitmap, slot + GtBe_kClip));
	pGraphics->AttachControl(new IBKnobControl(compKnob, knobBitmap, slot + GtBe_kComp));
	pGraphics->AttachControl(new IBKnobControl(shapeSwitch, switchBitmap, slot + GtBe_kShape));

	if( displayLed )	pGraphics->AttachControl(new iplug::igraphics::ILEDControl(inputLed, LedVerte), slot + GtBe_kCtrlInputLED + kNumStartLED);
	pGraphics->AttachControl(new IBSwitchControl(footSwitch, footswBitmap, slot + GtBe_kFootSw));
}

PEDAL_FACTORY(GreatBungle, GreatBungleDSP, GreatBungleGUI)