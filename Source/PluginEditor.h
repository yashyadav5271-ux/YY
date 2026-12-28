#pragma once
#include <juce_audio_processors/juce_audio_processors.h>
#include "PluginProcessor.h"

class YYAudioProcessorEditor : public juce::AudioProcessorEditor, private juce::Timer {
public:
    explicit YYAudioProcessorEditor(YYAudioProcessor&);
    ~YYAudioProcessorEditor() override;

    void paint(juce::Graphics&) override;
    void resized() override;
    void timerCallback() override;

private:
    YYAudioProcessor& processor;

    juce::TextButton presetButton;
    void showCascadingPresetMenu();
    juce::String currentPresetName = "Bollywood / Arijit Singh - Romantic Lead";

    juce::Slider retuneSlider, eqLowSlider, eqMidSlider, eqHighSlider;
    juce::Slider compThreshSlider, compRatioSlider, reverbSlider, outputSlider;

    std::unique_ptr<juce::AudioProcessorValueTreeState::SliderAttachment>
        retuneAtt, eqLowAtt, eqMidAtt, eqHighAtt, compThreshAtt, compRatioAtt, reverbAtt, outputAtt;

    void setupKnob(juce::Slider& s, const juce::String& name);

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(YYAudioProcessorEditor)
};
