#pragma once
#include "core/WtAssets.h"

// The existing inactive appearance describes axis capability, never resets a parameter,
// and locks manual editing while OFF. Exercise the real controls in both pages, not a painter mock.
static int testWtAxisOff(const char* directory) {
  using namespace sbd;
  using namespace sbd::ui;
  juce::ScopedJuceInitialiser_GUI gui;
  juce::TemporaryFile display(".txt"), helpFile(".txt"), midi(".txt");
  DisplayPrefs::setPathOverride(display.getFile().getFullPathName().toStdString());
  help::Prefs::setPathOverride(helpFile.getFile().getFullPathName().toStdString());
  MidiLearnMap::setPathOverride(midi.getFile().getFullPathName().toStdString());
  DisplayPrefs::setReactive(false);
  SubdestrucktProcessor p;
  std::unique_ptr<juce::AudioProcessorEditor> editor(p.createEditorAndMakeActive());
  auto* m = dynamic_cast<MainEditor*>(editor.get());
  if (!m) { TK_CHECK(false); return tk::finish("wt_axis_off"); }
  juce::Component host;
  host.setBounds(0, 0, 1440, 900); host.addToDesktop(0); host.setVisible(true); host.addAndMakeVisible(*m);
  m->setSize(1440, 900); m->setZoomPercent(100); m->setInspectorOpen(false);
  const juce::File out{juce::String(directory)}; out.createDirectory();
  const auto refresh = [&] { m->refreshLayout(); for (int i = 0; i < 4; ++i) m->refreshNow(); };
  const auto set = [&](ParamId id, float value) { ParamLink link(p, id, nullptr); link.complete(value); refresh(); };
  const auto find = [&](ParamId id) {
    ContinuousControl* result = nullptr;
    std::function<void(juce::Component&)> visit = [&](juce::Component& c) {
      if (auto* k = dynamic_cast<ContinuousControl*>(&c); k && k->boundId() == id && k->isShowing()) result = k;
      for (auto* child : c.getChildren()) visit(*child);
    };
    visit(*m); return result;
  };
  const auto save = [&](const juce::String& name, juce::Component* control = nullptr) {
    const auto area = control ? m->getLocalArea(control, control->getLocalBounds()) : m->getLocalBounds();
    const auto image = m->createComponentSnapshot(area, true, control ? 3.f : 1.f);
    auto stream = out.getChildFile(name + ".png").createOutputStream();
    if (stream) { stream->setPosition(0); stream->truncate(); juce::PNGImageFormat().writeImageToStream(image, *stream); }
  };
  const auto capBrightness = [](ContinuousControl& k) {
    const auto size = k.density() == Density::XL ? sbd::r2::NexusSize::XL :
                      k.density() == Density::S ? sbd::r2::NexusSize::S : sbd::r2::NexusSize::Micro;
    const auto geometry = sbd::r2::nexusKnobGeo(k.knobBox(), size, k.vividArc());
    const auto image = k.createComponentSnapshot(k.getLocalBounds(), true, 3.f);
    float sum = 0;
    // Sample the central cap, away from the coloured value arc and most of the position index.
    for (int y = -1; y <= 1; ++y) for (int x = -1; x <= 1; ++x) {
      const auto q = (geometry.centre + juce::Point<float>(float(x), float(y)) * (geometry.faceR * .2f)) * 3.f;
      sum += image.getPixelAt(juce::roundToInt(q.x), juce::roundToInt(q.y)).getBrightness();
    }
    return sum / 9.f;
  };
  const auto expectAxes = [&](bool xActive, bool yActive, bool zActive, const char* stage, bool capture = false) {
    const auto before = p.snapshotState();
    const bool active[] = {xActive, yActive, zActive};
    const ParamId axes[] = {ParamId::WtX, ParamId::WtY, ParamId::WtZ};
    const char* names[] = {"x", "y", "z"};
    for (int space : {0, 1}) {
      m->showSubTab(space, 0); refresh();
      bool flags = true, editable = true, colours = true, explanations = true;
      for (int i = 0; i < 3; ++i) {
        if (space==1) { m->showSubContext(1,0,i==2 ? 1 : 0); refresh(); }
        auto* k = find(axes[i]);
        if (!k) { flags = editable = colours = explanations = false; continue; }
        flags &= k->inactive() != active[i];
        editable &= k->isEnabled() && k->isValueEditable() == active[i];
        explanations &= active[i] || k->inactiveWhy().isNotEmpty();
        const auto brightness = capBrightness(*k);
        const bool capMatches = active[i] ? brightness > .70f : brightness < .65f;
        colours &= capMatches;
        if (k->inactive() == active[i] || !capMatches)
          std::printf("WT-AXIS-OFF DETAIL %s page=%d axis=%s active=%d inactive=%d cap=%.3f\n", stage, space, names[i], active[i], k->inactive(), brightness);
        if (capture) save(juce::String(stage) + (space == 0 ? "-performance-" : "-wavetable-") + names[i] + "-x3", k);
      }
      std::printf("WT-AXIS-OFF %s page=%d flags=%d editable=%d appearance=%d explanations=%d\n", stage, space, flags, editable, colours, explanations);
      TK_CHECK(flags); TK_CHECK(editable); TK_CHECK(colours); TK_CHECK(explanations);
      if (space==1) {
        if (capture) save(juce::String(stage) + "-transform-1440x900");
        m->showSubContext(1,0,0); refresh();
      }
      if (capture) save(juce::String(stage) + (space == 0 ? "-performance-1440x900" : "-wavetable-1440x900"));
    }
    TK_CHECK(p.snapshotState() == before);
  };

  set(ParamId::WtX, .43f); set(ParamId::WtY, .61f); set(ParamId::WtZ, .47f);
  set(ParamId::WtZAType, 0); set(ParamId::WtZBType, 0);
  TK_CHECK(p.setBank("factory:saw"));
  expectAxes(false, false, false, "saw-off", true);
  // An OFF axis retains its value and rejects manual editing (host automation remains separate).
  auto* x = find(ParamId::WtX); TK_CHECK(x != nullptr);
  if (x) {
    const auto before = p.snapshotState(); x->userSet(.73f); refresh();
    TK_CHECK(x->inactive() && x->isEnabled() && !x->isValueEditable());
    TK_CHECK(p.snapshotState() == before && std::abs(x->shownBase()-.43f) < 1e-5f);
  }
  TK_CHECK(p.setBank("factory:basic")); expectAxes(true, false, false, "basic-x-only", true);
  const auto basic = p.snapshotState();
  TK_CHECK(p.setBank("factory:metal")); expectAxes(true, true, false, "metal-xy", true);
  TK_CHECK(p.undo()); expectAxes(true, false, false, "bank-undo"); TK_CHECK(p.snapshotState() == basic);

  // More than one row/column does not imply useful axes when all prepared waves are equal.
  const auto sine = WtGenerator::sine();
  std::vector<float> raw; for (int i = 0; i < 4; ++i) raw.insert(raw.end(), sine.begin(), sine.end());
  const auto userId = userBankId(2, 2, raw); std::string error;
  const auto duplicateBank = WtBank::build(userId, "Identical 2x2", 2, 2, raw, WtBank::Options{}, error);
  TK_CHECK(duplicateBank != nullptr);
  if (duplicateBank) {
    UserBanks::add(duplicateBank); TK_CHECK(p.setBank(userId));
    expectAxes(false, false, false, "user-duplicates");
    TK_CHECK(p.editCurrentWave(3, WtGenerator::triangle()));
    expectAxes(true, true, false, "user-edited");
    TK_CHECK(p.undo()); expectAxes(false, false, false, "user-edit-undo");
  }

  // Z is a transform amount, not the third stored dimension of a bank.
  TK_CHECK(p.setBank("factory:saw"));
  set(ParamId::WtZAType, 1); set(ParamId::WtZADepth, 1); set(ParamId::WtZ, 0);
  expectAxes(false, false, true, "single-wave-z-active", true);
  set(ParamId::WtZADepth, 0); expectAxes(false, false, false, "z-zero-depth");
  ModRoute mod; mod.source = ModSource::Lfo1; mod.dest = ParamId::WtZADepth; mod.depth = .5f;
  TK_CHECK(p.modAdd(mod).ok); expectAxes(false, false, true, "z-depth-modulated");
  mod = p.currentMod().routes.back(); mod.enabled = false; TK_CHECK(p.modUpdate(mod).ok);
  expectAxes(false, false, false, "z-depth-route-disabled");
  mod.enabled = true; mod.source = ModSource::Macro1; mod.depth = -.5f; TK_CHECK(p.modUpdate(mod).ok);
  expectAxes(false, false, false, "z-negative-unipolar-depth");
  mod.source = ModSource::Lfo1; TK_CHECK(p.modUpdate(mod).ok);
  expectAxes(false, false, true, "z-negative-bipolar-depth");
  TK_CHECK(p.modRemove(mod.id).ok); set(ParamId::WtZAType, 0); set(ParamId::WtZBType, 1); set(ParamId::WtZBDepth, 1);
  expectAxes(false, false, true, "z-from-slot-b");
  TK_CHECK(p.setBank("factory:basic")); set(ParamId::WtLevel, 0); set(ParamId::PerfBalance, 1);
  expectAxes(true, false, true, "muted-wt-keeps-capabilities");
  set(ParamId::WtZBType, 0); expectAxes(true, false, false, "z-types-off");

  p.editorBeingDeleted(editor.get()); editor.reset(); host.removeFromDesktop();
  return tk::finish("wt_axis_off");
}
