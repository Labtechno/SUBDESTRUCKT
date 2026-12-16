// T5-COST-01. Même scénario piloté à 48 kHz, quatre fenêtres indépendantes.
#define T5_EDITOR_FIXTURE
#include "Support.h"
#include <algorithm>
#include <array>
#include <chrono>
#include <thread>

namespace t5 {
namespace {
using namespace editor;
using Clock = std::chrono::steady_clock;

struct Reading {
  int index, step, pixels, tensorPixels, headerBuilds, gridBuilds;
  double update, draw;
  double total() const { return update + draw; }
};

int surface(const juce::RectangleList<int>& areas, Rect clip) {
  int total = 0;
  for (const auto& region : areas) {
    const auto box = region.getIntersection(clip);
    total += box.getWidth() * box.getHeight();
  }
  return total;
}

bool series(int width, int height, int zoom, bool curves) {
  const auto tag = std::to_string(width) + "-" + (curves ? "cv-a" : "keys");
  Fixture f(tag.c_str(), false, 24000);
  T5_CHECK(f.ready());
  f.resize(width, height, zoom, false);
  T5_CHECK(f.scene());
  auto& v = *f.view;
  auto& grid = v.grid();
  if (curves) T5_CHECK(click(grid, grid.box(Z::CvA)));
  if (grid.follow()) T5_CHECK(click(grid, grid.box(Z::Follow)));
  T5_CHECK(grid.curve() == (curves ? 0 : -1) && grid.first() == 0 && !grid.follow());
  // Conserver les commandes de lecture et les 32 cibles dans la région défilante.
  f.m->viewport().setViewPosition(0, width == 960 ? grid.getY() : 0);
  const auto whole = f.host.getLocalBounds();
  const auto window = f.m->getLocalArea(&f.m->viewport(), f.m->viewport().getLocalBounds()).getIntersection(whole);
  T5_CHECK(!window.isEmpty());
  juce::Image image(juce::Image::ARGB, width, height, true, juce::SoftwareImageType{});
  auto& dirty = f.peer->dirty;
  const auto paint = [&] {
    if (dirty.isEmpty()) return;
    juce::Graphics g(image);
    g.reduceClipRegion(dirty);
    f.host.paintEntireComponent(g, true);
  };
  dirty.add(whole);
  paint();
  std::ofstream out("preuves/cout-" + tag + ".tsv");
  T5_CHECK(out.good());
  out << "phase\ttick\tstep\tpixels\ttensor_pixels\tbar_builds\tgrid_builds\trefresh_ms\tdraw_ms\ttotal_ms\n";
  out.precision(12);
  const auto epoch = Clock::now();
  std::array<double, 300> times{};
  int headerStart = -1, gridStart = -1, full = 0, activity = 0, maxArea = 0;
  unsigned steps = 0;
  const auto sample = [&](const char* phase, int tick, bool play) {
    dirty.clear();
    // Inclure les invalidations émises pendant le service du processeur.
    if (play) f.advance(25);  // 1 600 échantillons par rafraîchissement
    const auto a = Clock::now();
    f.m->refreshNow();
    const auto b = Clock::now();
    paint();
    const auto c = Clock::now();
    Reading r{tick, grid.head(), surface(dirty, whole), surface(dirty, window),
              static_cast<int>(v.fixedRebuilds()), grid.rebuilds(),
              std::chrono::duration<double, std::milli>(b - a).count(),
              std::chrono::duration<double, std::milli>(c - b).count()};
    out << phase << '\t' << r.index << '\t' << r.step << '\t' << r.pixels << '\t' << r.tensorPixels << '\t'
        << r.headerBuilds << '\t' << r.gridBuilds << '\t' << r.update << '\t' << r.draw << '\t' << r.total() << '\n';
    return r;
  };
  const auto pace = [&](int tick) {
    std::this_thread::sleep_until(epoch + std::chrono::nanoseconds((tick + 1LL) * 1000000000LL / 30));
  };
  for (int i = 0; i < 330; ++i) {
    const auto r = sample(i < 30 ? "warm" : "active", i, true);
    if (i == 29) {
      headerStart = r.headerBuilds;
      gridStart = r.gridBuilds;
    }
    if (i >= 30) {
      times[static_cast<std::size_t>(i - 30)] = r.total();
      if (r.step >= 0 && r.step < 32) steps |= 1u << r.step;
      if (r.tensorPixels > 0) ++activity;
      if (r.tensorPixels >= window.getWidth() * window.getHeight()) ++full;
      maxArea = std::max(maxArea, r.tensorPixels);
    }
    pace(i);
  }
  std::sort(times.begin(), times.end());
  const double median = (times[149] + times[150]) * .5, p95 = times[284];
  const int headerDelta = static_cast<int>(v.fixedRebuilds()) - headerStart;
  const int gridDelta = grid.rebuilds() - gridStart;
  // Au repos le changement de fraîcheur après 30 lectures reste compté.
  int idle = 0, hidden = 0;
  for (int i = 0; i < 30; ++i) {
    if (sample("idle", i, false).tensorPixels > 0) ++idle;
    pace(330 + i);
  }
  f.host.setVisible(false);
  const auto beforeHeader = v.fixedRebuilds();
  const int beforeGrid = grid.rebuilds();
  for (int i = 0; i < 30; ++i) {
    if (sample("hidden", i, true).pixels > 0) ++hidden;
    pace(360 + i);
  }
  out.close();
  std::printf("COUT %s mediane %.6f p95 %.6f max %.6f ms, surface TENSOR max %d px, activite %d/300, "
              "pleins %d, plaques %+d/%+d, repos %d/30, masque %d/30, reconstructions masquees %u/%d\n",
              tag.c_str(), median, p95, times.back(), maxArea, activity, full, headerDelta, gridDelta, idle, hidden,
              v.fixedRebuilds() - beforeHeader, grid.rebuilds() - beforeGrid);
  T5_CHECK(out.good() && headerStart > 0 && gridStart > 0 && steps == 0xffffffffu && activity > 0);
  T5_CHECK(headerDelta == 0 && gridDelta == 0 && full == 0);
  T5_CHECK(idle <= 1 && hidden == 0 && beforeHeader == v.fixedRebuilds() && beforeGrid == grid.rebuilds());
  T5_CHECK(median <= 8. && p95 <= 16.);
  return true;
}
}  // namespace

bool costTest() {
  T5_CHECK(juce::MessageManager::getInstance()->isThisTheMessageThread());
  bool ok = true;
  for (bool small : {false, true})
    for (bool cv : {false, true})
      if (!series(small ? 960 : 1440, small ? 640 : 900, small ? 150 : 100, cv)) ok = false;
  return ok;
}
}  // namespace t5
