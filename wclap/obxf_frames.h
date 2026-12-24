// The frames OB-Xf's page and module exchange beside wclap_juce's own (protocol.h).
#pragma once

#include <wclap_juce/protocol.h>

namespace obxf_wclap
{
// module -> page: MAX_VOICES floats, the level of every voice, for the LEDs
constexpr juce::webclap::protocol::uint8 voices = juce::webclap::protocol::firstPluginType;
}
