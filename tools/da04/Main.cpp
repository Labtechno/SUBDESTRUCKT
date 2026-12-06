#include "../../ui/day/CeramicPainters.h"
#include <juce_audio_formats/juce_audio_formats.h>
#include <algorithm>
#include <chrono>
#include <cmath>
#include <fstream>
#include <iostream>
#include <stdexcept>
#include <thread>
#include <vector>

using namespace day;
namespace
{
using Image = juce::Image;
using Clock = std::chrono::steady_clock;
using Ms = std::chrono::duration<double, std::milli>;
using File = juce::File;

void require(bool ok, const String& why)
{
    if (!ok) throw std::runtime_error(why.toStdString());
}

void save(const Image& image, const File& out)
{
    auto stream = out.createOutputStream();
    require(stream && stream->setPosition(0) && stream->truncate().wasOk() &&
            juce::PNGImageFormat().writeImageToStream(image, *stream), "Écriture impossible : " + out.getFullPathName());
    stream->flush();
    require(stream->getStatus().wasOk(), "Échec de l’écriture de l’image");
}

Rect bounds(const juce::var& data)
{
    const auto& b = data["b"];
    require(b.size() == 4, "Rectangle absent du relevé");
    return {float(b[0]), float(b[1]), float(b[2]), float(b[3])};
}

Colour plateColour(const String& title)
{
    if (title.startsWith("WAVETABLE")) return cyan;
    if (title.startsWith("FM")) return orange;
    if (title.startsWith("SYMBIOTIC CORE") || title == "MIX") return violet;
    return titanium;
}

bool bipolar(const String& label)
{
    return label == "FINE" || label.endsWith(" FINE") || label == "FDBK" || label == "COARSE"
        || label == "SHIFT" || label == "BALANCE";
}

struct Layout
{
    explicit Layout(const File& file) : entries(juce::JSON::parse(file))
    {
        require(entries.isArray(), "Relevé perf.json absent ou invalide");
        int knobs = 0;
        for (const auto& e : *entries.getArray())
        {
            if (e["kind"] == "plate") plates.push_back({bounds(e), plateColour(e["title"])});
            if (e["kind"] == "knob") ++knobs;
            if (e["title"] == "WT X") xKnob = bounds(e);
            if (e["kind"] == "xy") xy = bounds(e);
            if (e["cls"].toString().contains("ScopeView")) scope = bounds(e);
        }
        require(plates.size() == 11 && knobs == 56 && !xy.isEmpty() && !xKnob.isEmpty() && !scope.isEmpty(), "Relevé R2-T incomplet");
    }
    Colour accent(const juce::var& e) const
    {
        switch (int(e.getProperty("domain", 4)))
        {
            case 0: return cyan;
            case 1: return orange;
            case 2: return violet;
            case 3: return titanium;
        }
        for (const auto& p : plates)
            if (p.first.contains(bounds(e).getCentre())) return p.second;
        return titanium;
    }
    juce::var entries;
    std::vector<std::pair<Rect, Colour>> plates;
    Rect xKnob, xy, scope;
};

// Rejoue l’export réel du manuel. Le fichier est décodé avant les mesures.
struct Recording
{
    explicit Recording(const File& file)
    {
        juce::WavAudioFormat wav;
        auto stream = file.createInputStream();
        require(stream != nullptr, "Fichier INIT introuvable");
        std::unique_ptr<juce::AudioFormatReader> reader(wav.createReaderFor(stream.release(), true));
        require(reader != nullptr && reader->sampleRate == 48000 && reader->numChannels == 1
                && reader->lengthInSamples >= 65536 && reader->lengthInSamples < 48000*60,
                "Le WAV mono 48 kHz INIT du manuel est requis");
        pcm.setSize(1, int(reader->lengthInSamples));
        require(reader->read(&pcm, 0, pcm.getNumSamples(), 0, true, false), "Lecture PCM incomplète");
    }
    void trace(Graphics& g, Rect b, int tick) const
    {
        // Même décimation et déclenchement montant que ScopeView::hudData.
        auto* samples = pcm.getReadPointer(0, tick*1600);
        int start = 0;
        for (int i = 1; i < 1024; ++i)
            if (samples[(i-1)*2] < 0 && samples[i*2] >= 0) { start = i; break; }
        auto plot = b.reduced(29, 0).withTrimmedTop(39).withTrimmedBottom(30);
        juce::Path path;
        for (int i = 0; i < 1024; ++i)
        {
            const float x = plot.getX() + i*plot.getWidth()/1023;
            const float y = plot.getCentreY() - samples[2*(start+i)] * plot.getHeight()*0.5f;
            if (i == 0) path.startNewSubPath(x, y); else path.lineTo(x, y);
        }
        g.setColour(Colour(0xffedf2f5)); g.strokePath(path, juce::PathStrokeType(1.1f));
    }
    juce::AudioBuffer<float> pcm;
};

struct View { int width, height, zoom, density; };

class Scene
{
public:
    Scene(const Paint& painter, const Layout& data, const Recording& audio, View v)
        : pen(painter), layout(data), recording(audio), view(v), scale(v.density * v.zoom / 100.0f),
          bodyTransform(juce::AffineTransform::scale(scale).translated(0, 82*v.density - 82*scale)),
          cache(Image::ARGB, v.width*v.density, v.height*v.density, true, juce::SoftwareImageType{})
    {
        Graphics g(cache);
        g.fillAll(Colour(0xffd5dce1));
        {
            Graphics::ScopedSaveState saved(g);
            g.addTransform(juce::AffineTransform::scale(v.density * std::min(v.width/1440.0f, 1.0f)));
            for (const auto& e : *layout.entries.getArray())
                if (bounds(e).getY() < 82) header(g, e);
        }
        g.reduceClipRegion(cache.getBounds().withTrimmedTop(82*v.density));
        g.addTransform(bodyTransform);
        for (const auto& e : *layout.entries.getArray())
            if (e["kind"] == "plate") pen.panel(g, bounds(e), e["title"], plateColour(e["title"]));
        for (const auto& e : *layout.entries.getArray())
            if (bounds(e).getY() >= 82) body(g, e);
    }

    void full(Image& frame, float norm, int audioTick = -1) const
    {
        Graphics g(frame);
        g.drawImageAt(cache, 0, 0);
        g.addTransform(bodyTransform);
        live(g, norm, audioTick);
    }

    // Un tick reçoit le déplacement enregistré du témoin WT X. Son repère XY partage la même valeur.
    bool tick(Image& frame, float norm, int audioTick = -1)
    {
        if (norm == last && audioTick == lastAudio) return false;
        Graphics g(frame);
        juce::RectangleList<int> damage;
        for (auto r : {layout.xKnob, layout.xy})
            damage.add(r.transformedBy(bodyTransform).getSmallestIntegerContainer().expanded(1));
        if (audioTick != lastAudio) damage.add(layout.scope.transformedBy(bodyTransform).getSmallestIntegerContainer().expanded(1));
        g.reduceClipRegion(damage);
        g.drawImageAt(cache, 0, 0);
        g.addTransform(bodyTransform);
        live(g, norm, audioTick);
        last = norm; lastAudio = audioTick;
        return true;
    }

    const Image& background() const { return cache; }

private:
    void live(Graphics& g, float norm, int audioTick) const
    {
        pen.indicator(g, layout.xKnob, String(norm, 2), norm, cyan, State::rest, false);
        pen.xyPosition(g, layout.xy, norm);
        if (audioTick >= 0) recording.trace(g, layout.scope, audioTick);
    }
    void header(Graphics& g, const juce::var& e) const
    {
        auto b = bounds(e);
        const String kind = e["kind"], s = e["text"], cls = e["cls"], title = e["title"];
        if (kind == "button")
        {
            const bool toggle = s == "DRONE" || s == "INSPECTOR";
            pen.key(g, s == "PANIC" ? b.reduced(0, 2) : b.reduced(1, 3), s,
                    s == "UNDO" || s == "REDO" ? State::disabled : State::rest, {}, toggle, bool(e["on"]));
        }
        else if (kind == "tabs")
        {
            juce::StringArray names;
            for (auto& name : *e["names"].getArray()) names.add(name.toString());
            pen.tabs(g, b, names, e["current"]);
        }
        else if (kind == "combo") pen.field(g, b, title == "Zoom" ? String(view.zoom)+"%" : s);
        else if (kind == "label" && s.isNotEmpty())
        {
            b = b.reduced(0, 3); pen.value(g, b, {});
            pen.text(g, b.reduced(10, 0), s, 12.5f, graphite, Face::label, juce::Justification::centredLeft);
        }
        else if (cls.contains("HudDisplay"))
        {
            gradientHud(g, b);
            pen.text(g, b.reduced(7, 0), title.startsWith("Output") ? String::fromUTF8("PEAK HOLD     — dBFS")
                : String("AUTONOMY"), 11, ceramic);
        }
        else if (kind == "comp" && int(e["depth"]) == 0)
        {
            pen.text(g, {14,8,183,25}, "SUBDESTRUCKT", 19, graphite, Face::title, juce::Justification::centredLeft, 0.10f);
            pen.text(g, {15,32,175,10}, "SYMBIOTIC HYBRID SYNTHESIZER", 6.8f, graphite,
                     Face::label, juce::Justification::centredLeft, 0.16f);
        }
    }

    static void gradientHud(Graphics& g, Rect b)
    {
        g.setColour(titanium); g.fillRoundedRectangle(b, 4);
        g.setGradientFill({Colour(0xff4a5b69), b.getTopLeft(), Colour(0xff35444f), b.getBottomLeft(), false});
        g.fillRoundedRectangle(b.reduced(3.5f), 3);
    }

    void body(Graphics& g, const juce::var& e) const
    {
        auto b = bounds(e);
        const String k = e["kind"], label = e["label"], cls = e["cls"];
        if (k == "knob")
            pen.knob(g, b, label.startsWith("Macro ") ? "" : label, e["value"], e["norm"], layout.accent(e),
                     bool(e["inactive"]) ? State::inactive : State::rest, bipolar(label), b == layout.xKnob);
        else if (k == "choice") pen.choice(g, b, label, e["option"], layout.accent(e));
        else if (k == "track")
        {
            pen.text(g, b.withHeight(13), label, 9.6f, graphite, Face::label, juce::Justification::centredLeft);
            pen.field(g, b.withTrimmedTop(16), e["option"], String(int(e["index"])+1)+"/"+e["count"].toString(), layout.accent(e));
        }
        else if (k == "label") pen.text(g, b, e["text"], 9.6f, graphite);
        else if (k == "modesel") pen.tabs(g, b.reduced(0, 1), {"SCOPE", "SPECTRUM"}, e["index"]);
        else if (cls.contains("GhostCell")) pen.knob(g, b, "FM FDBK", String::fromUTF8("—"), 0, orange, State::disabled);
        else if (k == "xy") pen.screen(g, b, "XY", cyan, true);
        else if (k == "prism") pen.screen(g, b, String::fromUTF8("WAVE   ›   HARMONICS"), cyan);
        else if (k == "carrier") pen.screen(g, b, String::fromUTF8("CARRIER   ›   FM"), orange);
        else if (k == "core") pen.screen(g, b, String::fromUTF8("WT   ×   FM"), violet);
        else if (cls.contains("ScopeView")) pen.screen(g, b, "SCOPE", ceramic);
    }

    const Paint& pen;
    const Layout& layout;
    const Recording& recording;
    View view;
    float scale;
    juce::AffineTransform bodyTransform;
    Image cache;
    float last = 0;
    int lastAudio = -1;
};

void states(const Paint& pen, const File& destination)
{
    Image image(Image::RGB, 1576, 750, true, juce::SoftwareImageType{});
    {
        Graphics g(image); g.addTransform(juce::AffineTransform::scale(2));
        g.fillAll(Colour(0xffd6dde2));
        pen.panel(g, {8,8,772,136}, "NEXUS", cyan);
        struct Example { const char* caption; State state; };
        const Example examples[] = {{"Repos",State::rest},{"Survol",State::hover},{"Pression",State::pressed},
            {"Modulation",State::modulated},{"Sans effet",State::inactive},{"Indisponible",State::disabled},
            {"Bipolaire",State::rest},{"Focus",State::focus}};
        for (int i = 0; i < 8; ++i)
        {
            Rect b(23.0f+95*i, 45, 70, 74);
            const auto norm = i == 6 ? 0.25f : 0.5f;
            pen.knob(g, b, i == 6 ? "FINE" : "RES", i == 6 ? "-50 ct" : "0.50", norm, cyan, examples[i].state, i == 6);
            pen.text(g, b.translated(0, 75).withHeight(16), String::fromUTF8(examples[i].caption), 10, graphite);
        }
        pen.panel(g, {8,154,772,212}, String::fromUTF8("TOUCHES ET SÉLECTEURS"), titanium);
        const State gestures[] = {State::rest, State::hover, State::pressed, State::disabled, State::focus};
        const char* names[] = {"Repos","Survol","Pression","Indisponible","Focus"};
        for (int i = 0; i < 5; ++i)
        {
            const float x = 25.0f+107*i;
            pen.text(g, {x,189,86,17}, names[i], 10, graphite);
            pen.key(g, {x,214,86,26}, String::fromUTF8("SAVE…"), gestures[i]);
            pen.choice(g, {x+8,252,70,74}, "MOD TYPE", "PM", orange, gestures[i]);
        }
        pen.key(g, {583,191,146,26}, "DRONE", State::rest, {}, true);
        pen.key(g, {583,222,146,26}, "DRONE", State::rest, {}, true, true);
        pen.key(g, {583,257,146,30}, "PANIC"); pen.key(g, {583,294,146,30}, "PANIC", State::pressed);
        for (int i = 0; i < 3; ++i)
            pen.field(g, {25.0f+166*i,326,152,24}, "F2 COMB", "3/5", cyan,
                      i == 1 ? State::hover : i == 2 ? State::focus : State::rest);
    }
    save(image, destination);
}

void measure(const Paint& pen, const Layout& layout, const Recording& audio, View v, std::ofstream& summary, std::ofstream& samples)
{
    const auto start = Clock::now();
    Scene scene(pen, layout, audio, v);
    const auto buildMs = Ms(Clock::now()-start).count();
    const auto& bg = scene.background();
    Image frame(Image::ARGB, bg.getWidth(), bg.getHeight(), true, juce::SoftwareImageType{});
    const auto bytes = [](const Image& image)
    {
        Image::BitmapData pixels(image, Image::BitmapData::readOnly);
        return int64_t(pixels.lineStride) * pixels.height;
    };
    auto prefix = std::to_string(v.width)+","+std::to_string(v.height)+","+std::to_string(v.zoom)+","+std::to_string(v.density)+",";
    summary << prefix << bytes(bg) + bytes(pen.grainTile()) << ',' << bytes(frame) << ',' << buildMs;
    int idlePaints = 0, dragPaints = 0, signalPaints = 0;
    for (const auto& series : {"complet", "repos", "geste", "geste_scope"})
    {
        const bool full = String(series) == "complet", idle = String(series) == "repos", signal = String(series) == "geste_scope";
        std::vector<double> ms;
        auto next = Clock::now();
        for (int i = 0; i < 35; ++i)
        {
            if (!full)
            {
                std::this_thread::sleep_until(next);
                next += std::chrono::duration_cast<Clock::duration>(Ms(1000.0/30));
            }
            const auto before = Clock::now();
            bool drew = false;
            if (full) scene.full(frame, 0);
            else drew = scene.tick(frame, idle ? 0.0f : (i+1)/35.0f, signal ? i : -1);
            const double elapsed = Ms(Clock::now() - before).count();
            if (i < 5) continue;
            ms.push_back(elapsed);
            samples << prefix << series << ',' << i-4 << ',' << elapsed << '\n';
            if (drew) { if (idle) ++idlePaints; else if (signal) ++signalPaints; else ++dragPaints; }
        }
        std::sort(ms.begin(), ms.end());
        summary << ',' << (ms[14]+ms[15])*0.5 << ',' << ms[28];
    }
    summary << ',' << idlePaints << ',' << dragPaints << ',' << signalPaints << '\n';
    require(idlePaints == 0 && dragPaints == 30 && signalPaints == 30, "Invalidations inattendues");
    // Vérifie la dernière image partielle contre un dessin complet à la même valeur.
    Image expected(Image::ARGB, bg.getWidth(), bg.getHeight(), true, juce::SoftwareImageType{});
    scene.full(expected, 1, 34);
    {
        Image::BitmapData a(frame, Image::BitmapData::readOnly), b(expected, Image::BitmapData::readOnly);
        for (int y = 0; y < a.height; ++y)
            require(std::memcmp(a.getLinePointer(y), b.getLinePointer(y), size_t(a.width)*a.pixelStride) == 0,
                    "Un repeint local diverge de l’image complète");
    }
}

void capture(const Paint& pen, const Layout& layout, const Recording& audio, View v, const File& out)
{
    Scene scene(pen, layout, audio, v);
    Image frame(Image::ARGB, v.width*v.density, v.height*v.density, true, juce::SoftwareImageType{});
    scene.full(frame, 0, 12);
    save(frame, out);
}
}

int main(int argc, char** argv)
{
    try
    {
        const bool imagesOnly = argc == 4 && String(argv[3]) == "--images";
        require(argc == 3 || imagesOnly, "Usage : da04_lab <docs/DA-CYBERNETIC-DAY> <dossier de sortie> [--images]");
        const auto cwd = File::getCurrentWorkingDirectory();
        const auto source = cwd.getChildFile(String::fromUTF8(argv[1])), out = cwd.getChildFile(String::fromUTF8(argv[2]));
        require(out.createDirectory().wasOk(), "Dossier de sortie inaccessible");
        Paint pen(source.getChildFile("fonts")); Layout layout(source.getChildFile("releve/perf.json"));
        Recording audio(source.getParentDirectory().getParentDirectory().getChildFile("manual/src/0.3.3/audio/e01_init.wav"));
        states(pen, out.getChildFile("etats-2x.png"));
        capture(pen, layout, audio, {1440,900,100,2}, out.getChildFile("prototype-2x.png"));
        capture(pen, layout, audio, {960,640,75,1}, out.getChildFile("minimum-75.png"));
        if (imagesOnly) return 0;
        std::ofstream summary(out.getChildFile("mesures.csv").getFullPathName().toStdString());
        std::ofstream samples(out.getChildFile("echantillons.csv").getFullPathName().toStdString());
        summary.exceptions(std::ios::failbit | std::ios::badbit);
        samples.exceptions(std::ios::failbit | std::ios::badbit);
        summary << "largeur,hauteur,zoom,densite,cache_octets,destination_octets,construction_ms,complet_p50_ms,complet_p95_ms,repos_p50_ms,repos_p95_ms,geste_p50_ms,geste_p95_ms,geste_scope_p50_ms,geste_scope_p95_ms,repeints_repos,repeints_geste,repeints_geste_scope\n";
        samples << "largeur,hauteur,zoom,densite,serie,passage,ms\n";
        for (auto size : {juce::Point<int>(960,640), {1440,900}, {2560,1600}})
            for (int zoom : {75,100,125,150})
                for (int density : {1,2})
                    measure(pen, layout, audio, {size.x,size.y,zoom,density}, summary, samples);
        summary.close(); samples.close();
        std::cout << "24 configurations terminées. Repeints locaux vérifiés pixel par pixel.\n";
    }
    catch (const std::exception& e) { std::cerr << e.what() << '\n'; return 1; }
}
