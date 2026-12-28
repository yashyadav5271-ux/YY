#include "PluginProcessor.h"
#include "PluginEditor.h"

YYAudioProcessor::YYAudioProcessor()
    : AudioProcessor(BusesProperties()
        .withInput("Input", juce::AudioChannelSet::stereo(), true)
        .withOutput("Output", juce::AudioChannelSet::stereo(), true)),
      apvts(*this, nullptr, "Parameters", createParameterLayout())
{
    initialize500Presets();
}

YYAudioProcessor::~YYAudioProcessor() {}

juce::AudioProcessorValueTreeState::ParameterLayout YYAudioProcessor::createParameterLayout() {
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;
    params.push_back(std::make_unique<juce::AudioParameterFloat>("eqLow", "Low Gain", -12.0f, 12.0f, 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("eqMid", "Mid Gain", -12.0f, 12.0f, 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("eqHigh", "High Gain", -12.0f, 12.0f, 0.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("compThresh", "Threshold", -40.0f, 0.0f, -15.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("compRatio", "Ratio", 1.0f, 12.0f, 3.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("retune", "Retune Speed", 0.0f, 100.0f, 20.0f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("reverbMix", "Reverb Mix", 0.0f, 1.0f, 0.25f));
    params.push_back(std::make_unique<juce::AudioParameterFloat>("output", "Output Gain", -24.0f, 12.0f, 0.0f));
    return { params.begin(), params.end() };
}

void YYAudioProcessor::initialize500Presets() {
    const juce::StringArray genres = { "Bollywood", "Sufi", "Punjabi", "Classical", "Rap / Hip-Hop" };

    const std::vector<juce::StringArray> topArtists = {
        { "Arijit Singh", "Sonu Nigam", "Shreya Ghoshal", "Atif Aslam", "KK", "Mohit Chauhan", "Sunidhi Chauhan", "Jubin Nautiyal", "Armaan Malik", "Udit Narayan" },
        { "Nusrat Fateh Ali Khan", "Rahat Fateh Ali Khan", "Abida Parveen", "Kailash Kher", "Javed Ali", "Kavita Seth", "Nooran Sisters", "Wadali Brothers", "Sain Zahoor", "Sanam Marvi" },
        { "Diljit Dosanjh", "AP Dhillon", "Karan Aujla", "Sidhu Moose Wala", "Amrinder Gill", "Gurdas Maan", "Jass Manak", "B Praak", "Shubh", "Honey Singh" },
        { "Ustad Rashid Khan", "Pt. Jasraj", "Ustad Zakir Hussain", "Kaushiki Chakraborty", "Kishori Amonkar", "Pt. Bhimsen Joshi", "Shubha Mudgal", "M.S. Subbulakshmi", "Hariharan", "Shankar Mahadevan" },
        { "Raftaar", "KR$NA", "DIVINE", "Emiway Bantai", "MC Stan", "Seedhe Maut", "Badshah", "Ikka", "Raga", "King" }
    };

    const juce::StringArray styles = {
        "Romantic Lead", "Studio Warm", "Bright Airy", "Emotional Ballad", "Live Stage",
        "Acoustic Intimate", "Thick Vintage", "Wide Stereo", "Crisp Modern", "Deep Reverb"
    };

    for (int g = 0; g < 5; ++g) {
        for (int i = 0; i < 100; ++i) {
            ArtistPreset p;
            p.genre = genres[g];
            int artistIdx = i % topArtists[g].size();
            int styleIdx = (i / topArtists[g].size()) % styles.size();
            p.artistName = topArtists[g][artistIdx] + " - " + styles[styleIdx];

            p.eqLowGain = (g == 4) ? 2.5f : (g == 3 ? -1.5f : 0.5f) + ((i % 5) - 2) * 0.5f;
            p.eqMidGain = (g == 0) ? 1.5f : ((i % 3) - 1) * 0.8f;
            p.eqHighGain = (g == 2 || g == 4) ? 3.0f : 1.5f + ((i % 4) * 0.4f);
            p.compThreshold = -18.0f + (g * -1.5f) - (i % 6);
            p.compRatio = (g == 4) ? 5.0f : 3.0f + (i % 3) * 0.5f;
            p.retuneSpeed = (g == 2 || g == 4) ? 10.0f : 35.0f;
            p.reverbMix = (g == 1) ? 0.45f : (g == 4 ? 0.12f : 0.25f);
            p.delayMix = (g == 1) ? 0.30f : 0.15f;
            p.outputGain = 0.0f;
            presets.push_back(p);
        }
    }
}

void YYAudioProcessor::loadPreset(const ArtistPreset& p) {
    apvts.getParameter("eqLow")->setValueNotifyingHost(apvts.getParameterRange("eqLow").convertTo0to1(p.eqLowGain));
    apvts.getParameter("eqMid")->setValueNotifyingHost(apvts.getParameterRange("eqMid").convertTo0to1(p.eqMidGain));
    apvts.getParameter("eqHigh")->setValueNotifyingHost(apvts.getParameterRange("eqHigh").convertTo0to1(p.eqHighGain));
    apvts.getParameter("compThresh")->setValueNotifyingHost(apvts.getParameterRange("compThresh").convertTo0to1(p.compThreshold));
    apvts.getParameter("compRatio")->setValueNotifyingHost(apvts.getParameterRange("compRatio").convertTo0to1(p.compRatio));
    apvts.getParameter("retune")->setValueNotifyingHost(apvts.getParameterRange("retune").convertTo0to1(p.retuneSpeed));
    apvts.getParameter("reverbMix")->setValueNotifyingHost(apvts.getParameterRange("reverbMix").convertTo0to1(p.reverbMix));
    apvts.getParameter("output")->setValueNotifyingHost(apvts.getParameterRange("output").convertTo0to1(p.outputGain));
}

void YYAudioProcessor::prepareToPlay(double sampleRate, int samplesPerBlock) {
    currentSampleRate = sampleRate;
    juce::dsp::ProcessSpec spec { sampleRate, (juce::uint32)samplesPerBlock, (juce::uint32)getTotalNumOutputChannels() };
    fxChain.prepare(spec);
    reverb.prepare(spec);
}

void YYAudioProcessor::releaseResources() {}

void YYAudioProcessor::processBlock(juce::AudioBuffer<float>& buffer, juce::MidiBuffer&) {
    juce::ScopedNoDenormals noDenormals;

    float lowGain = apvts.getRawParameterValue("eqLow")->load();
    float midGain = apvts.getRawParameterValue("eqMid")->load();
    float highGain = apvts.getRawParameterValue("eqHigh")->load();
    float thresh = apvts.getRawParameterValue("compThresh")->load();
    float ratio = apvts.getRawParameterValue("compRatio")->load();
    float revMix = apvts.getRawParameterValue("reverbMix")->load();
    float outDb = apvts.getRawParameterValue("output")->load();

    *fxChain.get<0>().coefficients = *juce::dsp::IIR::Coefficients<float>::makeLowShelf(currentSampleRate, 150.0f, 0.7f, juce::Decibels::decibelsToGain(lowGain));
    *fxChain.get<1>().coefficients = *juce::dsp::IIR::Coefficients<float>::makePeakFilter(currentSampleRate, 1000.0f, 1.0f, juce::Decibels::decibelsToGain(midGain));
    *fxChain.get<2>().coefficients = *juce::dsp::IIR::Coefficients<float>::makeHighShelf(currentSampleRate, 5000.0f, 0.7f, juce::Decibels::decibelsToGain(highGain));
    fxChain.get<3>().setThreshold(thresh);
    fxChain.get<3>().setRatio(ratio);

    juce::dsp::AudioBlock<float> block(buffer);
    juce::dsp::ProcessContextReplacing<float> context(block);
    fxChain.process(context);

    juce::dsp::Reverb::Parameters revParams;
    revParams.wetLevel = revMix;
    revParams.dryLevel = 1.0f - (revMix * 0.5f);
    revParams.roomSize = 0.65f;
    reverb.setParameters(revParams);
    reverb.process(context);

    buffer.applyGain(juce::Decibels::decibelsToGain(outDb));

    float maxVal = 0.0f;
    auto* channelData = buffer.getReadPointer(0);
    for (int i = 0; i < buffer.getNumSamples(); ++i) {
        int idx = (scopeIndex.load() + i) % scopeSize;
        scopeData[idx] = channelData[i];
        maxVal = juce::jmax(maxVal, std::abs(channelData[i]));
    }
    scopeIndex.store((scopeIndex.load() + buffer.getNumSamples()) % scopeSize);
    currentOutputLevel.store(maxVal);
}

juce::AudioProcessorEditor* YYAudioProcessor::createEditor() {
    return new YYAudioProcessorEditor(*this);
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() {
    return new YYAudioProcessor();
}
