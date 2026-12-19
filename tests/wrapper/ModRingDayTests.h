#pragma once

// Real DAY controls: coincident endpoints expose contact between the dots;
// geometry and actual mouse gestures must agree after spacing changes.
static int testDayModRings(const char* directory) {
  using namespace sbd;
  using namespace sbd::ui;
  using namespace sbd::r2;
  juce::ScopedJuceInitialiser_GUI gui;
  juce::TemporaryFile display(".txt"), help(".txt"), midi(".txt");
  DisplayPrefs::setPathOverride(display.getFile().getFullPathName().toStdString());
  help::Prefs::setPathOverride(help.getFile().getFullPathName().toStdString());
  MidiLearnMap::setPathOverride(midi.getFile().getFullPathName().toStdString());
  DisplayPrefs::setReactive(false);
  SubdestrucktProcessor p;
  // Ring editing is exercised on an available axis; Saw correctly locks X while OFF.
  TK_CHECK(p.setBank("factory:basic"));
  std::unique_ptr<juce::AudioProcessorEditor> editor(p.createEditorAndMakeActive());
  auto* m = dynamic_cast<MainEditor*>(editor.get());
  // Banc ciblé (SBD_DAY_MOD_RINGS_TEST) : son échec passe par le code de sortie, pas par un identifiant de la suite
  // principale (remise en ordre, phase 3 : DAY-RINGS n'y était jamais émis et manquait à la barrière).
  if (!m) { TK_CHECK(m != nullptr); return tk::finish("day_mod_rings"); }
  juce::Component host;
  host.setBounds(0, 0, 1440, 900); host.addToDesktop(0); host.setVisible(true); host.addAndMakeVisible(*m);
  m->setSize(1440, 900); m->context().modRings = true;
  juce::File out{juce::String(directory)}; out.createDirectory();
  const auto refresh = [&] { m->refreshLayout(); for (int i = 0; i < 4; ++i) m->refreshNow(); };
  const auto visit = [&](auto&& fn) {
    std::function<void(juce::Component&)> walk = [&](juce::Component& c) { fn(c); for (auto* child : c.getChildren()) walk(*child); };
    walk(*m);
  };
  const auto find = [&](ParamId id, const char* caption = "") {
    ContinuousControl* result = nullptr;
    visit([&](juce::Component& c) {
      if (auto* k = dynamic_cast<ContinuousControl*>(&c); k && k->isShowing() && k->form() == Form::Rotary &&
          ((*caption && k->labelShown() == caption) || (!*caption && k->boundId() == id))) result = k;
    });
    return result;
  };
  const auto save = [&](juce::Component& c, const juce::String& name, float scale = 1.f) {
    // Include the actual ceramic plate behind transparent product controls.
    const auto img = m->isParentOf(&c)
        ? m->createComponentSnapshot(m->getLocalArea(&c, c.getLocalBounds()), true, scale)
        : c.createComponentSnapshot(c.getLocalBounds(), true, scale);
    auto stream = out.getChildFile(name + ".png").createOutputStream();
    if (stream) { stream->setPosition(0); stream->truncate(); juce::PNGImageFormat().writeImageToStream(img, *stream); }
  };
  const auto add = [&](ParamId dest, int count, float depth = 0.25f) {
    const auto old = p.currentMod().routes;
    for (const auto& route : old) p.modRemove(route.id);
    for (int i = 0; i < count; ++i) {
      ModRoute route; route.source = static_cast<ModSource>(int(ModSource::Macro1) + i);
      route.dest = dest; route.depth = depth; p.modAdd(route);
    }
    refresh();
  };
  const auto sizeOf = [](const ContinuousControl& k) {
    return k.density() == Density::XL ? NexusSize::XL : k.density() == Density::S ? NexusSize::S : NexusSize::Micro;
  };
  const auto mouse = [](juce::Component& c, juce::Point<float> pos, juce::Point<float> down, bool dragged) {
    const auto now = juce::Time::getCurrentTime();
    return juce::MouseEvent(juce::Desktop::getInstance().getMainMouseSource(), pos,
      juce::ModifierKeys(juce::ModifierKeys::leftButtonModifier), 0.f, 0.f, 0.f, 0.f, 0.f, &c, &c, now, down, now, 1, dragged);
  };
  const auto inspect = [&](ContinuousControl& k, const juce::String& name, int count, bool gesture, float depth = 0.25f) {
    k.tick();
    const auto size = sizeOf(k);
    const auto ka = k.knobBox();
    const auto kg = nexusKnobGeo(ka, size, k.vividArc());
    auto* hp = dynamic_cast<juce::RangedAudioParameter*>(p.getParameters()[idx(k.boundId())]);
    const float endpoint = hp->convertTo0to1(modReach(k.boundId(), k.shownBase(), depth));
    const auto bounds = k.getLocalBounds().toFloat();
    const auto pixels = k.createComponentSnapshot(k.getLocalBounds(), true, 4.f);
    float shellGap = 1e6f, dotGap = 1e6f, edgeMargin = 1e6f;
    bool hits = true, endpointsVisible = true;
    for (int n = 0; n < count; ++n) {
      const auto r = nexusRingGeo(ka, size, n);
      const auto dot = r.centre.getPointOnCircumference(r.radius, nexusAngle(endpoint));
      hits &= k.ringAt(dot) == n && k.nearestRing(dot) == n;
      const auto pixelPoint = (dot * 4.f).toInt();
      if (!pixels.getBounds().contains(pixelPoint)) endpointsVisible = false;
      else {
        const auto pixel = pixels.getPixelAt(pixelPoint.x, pixelPoint.y);
        const auto colour = day::modulation;
        endpointsVisible &= std::abs(int(pixel.getRed()) - int(colour.getRed())) < 20 &&
                            std::abs(int(pixel.getGreen()) - int(colour.getGreen())) < 20 &&
                            std::abs(int(pixel.getBlue()) - int(colour.getBlue())) < 20;
      }
      if (n == 0) shellGap = r.radius - r.dot - (kg.arcR + 3.2f);
      else { const auto prev = nexusRingGeo(ka, size, n - 1); dotGap = std::min(dotGap, r.radius - prev.radius - r.dot - prev.dot); }
      // The configured arc and its endpoint are the drawn footprint, not an imaginary full circle.
      for (int sample = 0; sample <= 100; ++sample) {
        const float norm = k.shownNorm() + (endpoint - k.shownNorm()) * float(sample) / 100.f;
        const auto q = r.centre.getPointOnCircumference(r.radius, nexusAngle(norm));
        const float radius = sample == 100 ? r.dot : r.thickness * .5f;
        edgeMargin = std::min({edgeMargin, q.x - radius, q.y - radius,
                              bounds.getRight() - q.x - radius, bounds.getBottom() - q.y - radius});
      }
    }
    std::printf("DAY-RINGS GEOMETRY %s bounds=%s knob=%s shell-gap=%.2f dot-gap=%.2f edge-margin=%.2f\n",
                name.toRawUTF8(), bounds.toString().toRawUTF8(), ka.toString().toRawUTF8(), shellGap, dotGap, edgeMargin);
    TK_CHECK(shellGap >= 1.49f); TK_CHECK(count < 2 || dotGap >= 1.49f); TK_CHECK(edgeMargin >= -0.01f); TK_CHECK(hits); TK_CHECK(endpointsVisible);
    save(k, name + "-x4", 4.f);
    if (gesture) {
      const auto r = nexusRingGeo(ka, size, count - 1);
      const auto dot = r.centre.getPointOnCircumference(r.radius, nexusAngle(endpoint));
      const auto before = p.currentMod(); const float base = k.shownBase();
      k.mouseDown(mouse(k, dot, dot, false));
      TK_CHECK(k.heldRing() == count - 1);
      save(k, name + "-held-x4", 4.f);
      const auto dragged = dot.translated(0.f, -8.f);
      k.mouseDrag(mouse(k, dragged, dot, true)); k.mouseUp(mouse(k, dragged, dot, true));
      TK_CHECK(k.heldRing() == -1 && k.shownBase() == base && !(p.currentMod() == before));
      TK_CHECK(p.undo() && p.currentMod() == before); refresh();
    }
  };
  refresh();
  auto* fm = find(ParamId::Count, "FM INDEX"); TK_CHECK(fm != nullptr);
  const auto fmId = fm ? fm->boundId() : ParamId::WtX;
  for (int n : {2, 3}) {
    add(fmId, n); fm = find(fmId);
    if (fm) inspect(*fm, "performance-fm-index-" + juce::String(n), n, n == 3);
    save(*m, "performance-" + juce::String(n) + "-rings-1440x900");
  }
  // At twelve o'clock the outer dot comes closest to the component's upper edge.
  // Solve the route depth through the actual parameter mapping, including log ranges.
  if ((fm = find(fmId))) {
    auto* hp = dynamic_cast<juce::RangedAudioParameter*>(p.getParameters()[idx(fmId)]);
    float lo = -1.f, hi = 1.f;
    for (int i = 0; i < 30; ++i) {
      const float mid = (lo + hi) * .5f;
      if (hp->convertTo0to1(modReach(fmId, fm->shownBase(), mid)) < .5f) lo = mid;
      else hi = mid;
    }
    const float depth = (lo + hi) * .5f;
    add(fmId, 3, depth); fm = find(fmId);
    if (fm) inspect(*fm, "performance-fm-index-noon", 3, true, depth);
  }
  for (int tab : {0, 1}) {
    if (tab == 1) m->showSubContext(1, 1, 16); else m->showSubTab(1, tab);
    refresh();
    const auto id = tab == 0 ? ParamId::WtX : ParamId::Op1Ratio;
    add(id, 3); auto* k = find(id); TK_CHECK(k != nullptr);
    if (k) inspect(*k, tab == 0 ? "sound-wavetable-x" : "sound-fm-ratio", 3, true);
    save(*m, tab == 0 ? "sound-wavetable-1440x900" : "sound-fm-1440x900");
  }
  // Real ContinuousControls in the same DAY context also exercise compact horizontal layout and all density families.
  juce::Component sheet; sheet.getProperties().set("cyberneticDay", true); sheet.getProperties().set("dayWorkflow", true);
  host.addAndMakeVisible(sheet); sheet.setBounds(0, 0, 700, 260); sheet.toFront(false);
  add(ParamId::WtX, 3);
  int x = 12;
  std::vector<std::unique_ptr<ContinuousControl>> controls;
  for (auto density : {Density::Micro, Density::S, Density::XL}) {
    auto k = std::make_unique<ContinuousControl>(m->context(), ParamId::WtX, Form::Rotary, density);
    sheet.addAndMakeVisible(*k);
    const auto cell = density == Density::Micro ? tok::nexusMicro : density == Density::S ? tok::nexusS : tok::nexusXL;
    k->setBounds(x, 15, cell.w, cell.h); x += cell.w + 30;
    inspect(*k, "day-density-" + juce::String(int(density)), 3, true); controls.push_back(std::move(k));
  }
  add(ParamId::WtX, 0);
  auto compact = std::make_unique<ContinuousControl>(m->context(), ParamId::WtX, Form::Rotary, Density::Micro);
  sheet.addAndMakeVisible(*compact); compact->setBounds(12, 185, 140, 50);
  compact->tick(); const auto withoutRings = compact->knobBox();
  add(ParamId::WtX, 3); compact->tick(); const auto withThreeRings = compact->knobBox();
  TK_CHECK(withThreeRings != withoutRings);
  inspect(*compact, "day-compact-horizontal", 3, true);
  save(sheet, "day-density-and-compact", 2.f);
  const auto compactRoutes = p.currentMod().routes;
  for (size_t i = 0; i < compactRoutes.size(); ++i) {
    p.modRemove(compactRoutes[i].id); refresh(); compact->tick();
    if (i == 0) TK_CHECK(compact->knobBox() != withThreeRings);
  }
  TK_CHECK(compact->knobBox() == withoutRings);
  for (size_t i = 0; i < compactRoutes.size(); ++i) TK_CHECK(p.undo());
  refresh(); compact->tick(); TK_CHECK(compact->knobBox() == withThreeRings);
  save(*compact, "day-compact-restored-x4", 4.f);
  const auto col = day::modulation;
  TK_CHECK(col.getSaturation() >= .8f && col.getBrightness() >= .95f);
  compact.reset(); controls.clear(); host.removeChildComponent(&sheet);
  p.editorBeingDeleted(editor.get()); editor.reset(); host.removeFromDesktop();
  return tk::finish("day_mod_rings");
}
