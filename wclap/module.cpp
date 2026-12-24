// OB-Xf as module.wasm: its processor, compiled with OBXF_HEADLESS (no editor code), wrapped by circuit-forge's plugin.cpp.

#include <wclap_juce/plugin.h>

#include <clap/plugin-features.h>

#include "ObxfProcessor.h"
#include "obxf_frames.h"

bool ObxfAudioProcessor::hasEditor() const { return false; }
juce::AudioProcessorEditor* ObxfAudioProcessor::createEditor() { return nullptr; }

namespace
{
struct ObxfPage final : wclap_juce::PageExtension
{
    void update (juce::AudioProcessor& processor, const Sender& send) override
    {
        auto& ui = static_cast<ObxfAudioProcessor&> (processor).uiState;
        ui.editorAttached = true; // the audio thread fills the levels from now on

        std::array<float, MAX_VOICES> levels;
        for (size_t i = 0; i < levels.size(); ++i)
            levels[i] = ui.voiceStatusValue[i].load (std::memory_order_relaxed);

        if (levels != sent)
        {
            sent = levels;
            send (obxf_wclap::voices, levels.data(), sizeof (levels));
        }
    }

    void opened() override { sent.fill (-1.0f); }

    std::array<float, MAX_VOICES> sent {};
};
} // namespace

std::unique_ptr<wclap_juce::PageExtension> wclap_juce::createPageExtension() { return std::make_unique<ObxfPage>(); }

const wclap_juce::PluginInfo& wclap_juce::getPluginInfo()
{
    static const char* const features[] = { CLAP_PLUGIN_FEATURE_INSTRUMENT, CLAP_PLUGIN_FEATURE_SYNTHESIZER,
                                            "virtual analog", "analog", nullptr };

    static const PluginInfo info {
        "org.surge-synth-team.OB-Xf",
        "OB-Xf",
        "Surge Synth Team",
        "https://github.com/surge-synthesizer/OB-Xf",
        OBXF_VERSION_STR,
        "Virtual analog synthesizer",
        features,
        "/ui/index.html",
        1150, // the Default theme at 100 %
        576
    };

    return info;
}
