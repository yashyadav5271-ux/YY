#include <JuceHeader.h>
YYAudioProcessorEditor::YYAudioProcessorEditor(YYAudioProcessor& p)
    : AudioProcessorEditor(&p), processor(p)
{
    setSize(960, 560);

    presetButton.setButtonText("PRESETS  ▼  [ " + currentPresetName + " ]");
    presetButton.setColour(juce::TextButton::buttonColourId, juce::Colour(0xff23272e));
    presetButton.setColour(juce::TextButton::textColourOffId, juce::Colour(0xffe6b85c));
    presetButton.onClick = [this] { showCascadingPresetMenu(); };
    addAndMakeVisible(presetButton);

    setupKnob(retuneSlider, "RETUNE");
    setupKnob(eqLowSlider, "LOW EQ");
    setupKnob(eqMidSlider, "MID EQ");
    setupKnob(eqHighSlider, "HIGH EQ");
    setupKnob(compThreshSlider, "THRESH");
    setupKnob(compRatioSlider, "RATIO");
    setupKnob(reverbSlider, "REVERB");
    setupKnob(outputSlider, "OUTPUT");

    retuneAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.apvts, "retune", retuneSlider);
    eqLowAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.apvts, "eqLow", eqLowSlider);
    eqMidAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.apvts, "eqMid", eqMidSlider);
    eqHighAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.apvts, "eqHigh", eqHighSlider);
    compThreshAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.apvts, "compThresh", compThreshSlider);
    compRatioAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.apvts, "compRatio", compRatioSlider);
    reverbAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.apvts, "reverbMix", reverbSlider);
    outputAtt = std::make_unique<juce::AudioProcessorValueTreeState::SliderAttachment>(processor.apvts, "output", outputSlider);

    startTimerHz(30);
}

YYAudioProcessorEditor::~YYAudioProcessorEditor() {
    stopTimer();
}

void YYAudioProcessorEditor::setupKnob(juce::Slider& s, const juce::String&) {
    s.setSliderStyle(juce::Slider::RotaryHorizontalVerticalDrag);
    s.setTextBoxStyle(juce::Slider::TextBoxBelow, false, 60, 18);
    s.setColour(juce::Slider::rotarySliderFillColourId, juce::Colour(0xffe6b85c));
    s.setColour(juce::Slider::thumbColourId, juce::Colour(0xffffdf8e));
    s.setColour(juce::Slider::textBoxTextColourId, juce::Colours::white);
    s.setColour(juce::Slider::textBoxOutlineColourId, juce::Colours::transparentBlack);
    addAndMakeVisible(s);
}

void YYAudioProcessorEditor::showCascadingPresetMenu() {
    juce::PopupMenu mainMenu;
    const juce::StringArray genres = { "Bollywood", "Sufi", "Punjabi", "Classical", "Rap / Hip-Hop" };

    for (const auto& genre : genres) {
        juce::PopupMenu subMenu;
        for (size_t i = 0; i < processor.presets.size(); ++i) {
            const auto& preset = processor.presets[i];
            if (preset.genre == genre) {
                subMenu.addItem(static_cast<int>(i + 1), preset.artistName);
            }
        }
        mainMenu.addSubMenu(genre, subMenu);
    }

    mainMenu.showMenuAsync(juce::PopupMenu::Options().withTargetComponent(&presetButton),
        [this](int result) {
            if (result > 0 && result <= static_cast<int>(processor.presets.size())) {
                const auto& chosen = processor.presets[result - 1];
                p- 1];
                processor.loadPreset(chosen);
                currentPresetName = chosen.genre + " / " + chosen.artistName;
                presetButton.setButtonText("PRESETS  ▼  [ " + currentPresetName + " ]");
            }
        });
}

void YYAudioProcessorEditor::timerCallback() {
    repaint();
}

void YYAudioProcessorEditor::paint(juce::Graphics& g) {
    juce::ColourGradient bg(juce::Colour(0xff14171c), 0, 0, juce::Colour(0xff0d0f12), 0, (float)getHeight(), false);
    g.setGradientFill(bg);
    g.fillAll();

    g.setColour(juce::Colour(0xffc99a45));
    g.fillRect(0, 0, 6, getHeight());
    g.fillRect(getWidth() - 6, 0, 6, getHeight());

    g.setColour(juce::Colour(0xffe6b85c));
    g.setFont(juce::Font("Segoe UI", 34.0f, juce::Font::bold));
    g.drawText("YY", 26, 12, 100, 42, juce::Justification::centredLeft);

    juce::Rectangle<float> visArea(30.0f, 80.0f, getWidth() - 160.0f, 290.0f);
    g.setColour(juce::Colour(0xff0b0e12));
    g.fillRoundedRectangle(visArea, 10.0f);
    g.setColour(juce::Colour(0xff2c333d));
    g.drawRoundedRectangle(visArea, 10.0f, 1.5f);

    g.setColour(juce::Colour(0x22ffffff));
    for (int x = 1; x < 8; ++x)
        g.drawVerticalLine((int)(visArea.getX() + visArea.getWidth() * x / 8.0f), visArea.getY(), visArea.getBottom());
    for (int y = 1; y < 5; ++y)
        g.drawHorizontalLine((int)(visArea.getY() + visArea.getHeight() * y / 5.0f), visArea.getX(), visArea.getRight());

    juce::Path wavePath;
    float midY = visArea.getCentreY();
    int startIdx = processor.scopeIndex.load();
    for (int i = 0; i < YYAudioProcessor::scopeSize; ++i) {
        float x = visArea.getX() + (i / (float)(YYAudioProcessor::scopeSize - 1)) * visArea.getWidth();
        float sample = processor.scopeData[(startIdx + i) % YYAudioProcessor::scopeSize];
        float y = midY - juce::jlimit(-1.0f, 1.0f, sample * 2.2f) * (visArea.getHeight() * 0.4f);
        if (i == 0) wavePath.startNewSubPath(x, y);
        else wavePath.lineTo(x, y);
    }
    g.setColour(juce::Colour(0xffe6b85c));
    g.strokePath(wavePath, juce::PathStrokeType(2.2f));

    juce::Rectangle<float> meterArea(getWidth() - 105.0f, 80.0f, 65.0f, 290.0f);
    g.setColour(juce::Colour(0xff101317));
    g.fillRoundedRectangle(meterArea, 8.0f);
    float level = juce::jlimit(0.0f, 1.0f, processor.currentOutputLevel.load());
    float barHeight = level * (meterArea.getHeight() - 20.0f);
    g.setColour(level > 0.85f ? juce::Colours::red : juce::Colour(0xff3ee6a8));
    g.fillRoundedRectangle(meterArea.getX() + 18.0f, meterArea.getBottom() - 10.0f - barHeight, 29.0f, barHeight, 4.0f);

    g.setColour(juce::Colour(0xffa9b2bd));
    g.setFont(12.0f);
    const char* labels[] = { "RETUNE", "LOW EQ", "MID EQ", "HIGH EQ", "THRESH", "RATIO", "REVERB", "OUTPUT" };
    for (int i = 0; i < 8; ++i) {
        g.drawText(labels[i], 30 + i * 112, 400, 90, 20, juce::Justification::centred);
    }
}

void YYAudioProcessorEditor::resized() {
    presetButton.setBounds(230, 18, 520, 36);

    juce::Slider* sliders[] = { &retuneSlider, &eqLowSlider, &eqMidSlider, &eqHighSlider,
                                &compThreshSlider, &compRatioSlider, &reverbSlider, &outputSlider };
    for (int i = 0; i < 8; ++i) {
        sliders[i]->setBounds(30 + i * 112, 420, 90, 100);
    }
}
