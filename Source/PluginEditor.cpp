#include "PluginEditor.h"

AutoMasterEditor::AutoMasterEditor (AutoMasterProcessor& p)
    : AudioProcessorEditor (&p), proc (p),
      bypassAttachment (p.apvts, "bypass", bypassButton)
{
    addAndMakeVisible (bypassButton);
    setSize (480, 280);
    startTimerHz (30);
}

void AutoMasterEditor::timerCallback()
{
    // Плавное падение индикатора (около 20 дБ/сек), быстрый подъём
    auto upd = [] (float shown, float peakLinear)
    {
        const float db = juce::Decibels::gainToDecibels (peakLinear, -100.0f);
        return db > shown ? db : juce::jmax (db, shown - 0.7f);
    };
    shownL = upd (shownL, proc.peakL.load());
    shownR = upd (shownR, proc.peakR.load());
    repaint();
}

void AutoMasterEditor::paint (juce::Graphics& g)
{
    g.fillAll (juce::Colour (0xff13131a));

    g.setColour (juce::Colours::white);
    g.setFont (juce::Font (22.0f, juce::Font::bold));
    g.drawText ("AutoMaster Assistant", 20, 14, getWidth() - 40, 30, juce::Justification::centredLeft);

    g.setColour (juce::Colour (0xff8b8b9c));
    g.setFont (juce::Font (13.0f));
    g.drawText ("Stage 1: skeleton - audio passes through", 20, 44, getWidth() - 40, 20, juce::Justification::centredLeft);

    // Пик-метры L / R: шкала от -60 до 0 дБ
    auto drawMeter = [&] (int y, const juce::String& name, float db)
    {
        const juce::Rectangle<float> bar (50.0f, (float) y, (float) getWidth() - 140.0f, 16.0f);
        g.setColour (juce::Colour (0xff1c1c26));
        g.fillRoundedRectangle (bar, 4.0f);
        const float frac = juce::jlimit (0.0f, 1.0f, (db + 60.0f) / 60.0f);
        g.setColour (db > -1.0f ? juce::Colours::red : juce::Colour (0xfff2f2f7));
        g.fillRoundedRectangle (bar.withWidth (bar.getWidth() * frac), 4.0f);
        g.setColour (juce::Colour (0xff8b8b9c));
        g.setFont (juce::Font (13.0f));
        g.drawText (name, 20, y, 28, 16, juce::Justification::centredLeft);
        g.drawText (db <= -99.0f ? "-inf" : juce::String (db, 1) + " dB",
                    getWidth() - 85, y, 70, 16, juce::Justification::centredRight);
    };
    drawMeter (110, "L", shownL);
    drawMeter (140, "R", shownR);
}

void AutoMasterEditor::resized()
{
    bypassButton.setBounds (20, 200, 120, 28);
}
