#pragma once
#include <JuceHeader.h>
#include "PluginProcessor.h"

// Э1: простой редактор — заголовок, кнопка Bypass и два пик-индикатора (L/R)
class AutoMasterEditor : public juce::AudioProcessorEditor,
                         private juce::Timer
{
public:
    explicit AutoMasterEditor (AutoMasterProcessor&);
    ~AutoMasterEditor() override = default;

    void paint (juce::Graphics&) override;
    void resized() override;

private:
    void timerCallback() override;

    AutoMasterProcessor& proc;
    juce::ToggleButton bypassButton { "Bypass" };
    juce::AudioProcessorValueTreeState::ButtonAttachment bypassAttachment;

    float shownL = -100.0f, shownR = -100.0f;   // сглаженные уровни, дБ

    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR (AutoMasterEditor)
};
