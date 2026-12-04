#include "PluginProcessor.h"
#include "PluginEditor.h"

juce::AudioProcessorValueTreeState::ParameterLayout AutoMasterProcessor::createLayout()
{
    juce::AudioProcessorValueTreeState::ParameterLayout layout;
    layout.add (std::make_unique<juce::AudioParameterBool> (juce::ParameterID { "bypass", 1 }, "Bypass", false));
    return layout;
}

AutoMasterProcessor::AutoMasterProcessor()
    : AudioProcessor (BusesProperties()
                          .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                          .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "STATE", createLayout())
{
}

void AutoMasterProcessor::prepareToPlay (double /*sampleRate*/, int /*samplesPerBlock*/)
{
    // Э1: готовить нечего. С Э2–Э4 здесь будет инициализация анализатора и цепочки.
    // ASSUMPTION: задержка 0 сэмплов; с Э4 (look-ahead 5 мс) сюда добавится setLatencySamples().
}

bool AutoMasterProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    // Только стерео вход -> стерео выход (мастер-канал FL Studio всегда стерео)
    return layouts.getMainInputChannelSet()  == juce::AudioChannelSet::stereo()
        && layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo();
}

void AutoMasterProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;

    // Лишние выходные каналы (если хост их дал) гасим
    for (int ch = getTotalNumInputChannels(); ch < getTotalNumOutputChannels(); ++ch)
        buffer.clear (ch, 0, buffer.getNumSamples());

    // Э1: звук идёт насквозь без изменений (буфер обрабатывается "на месте").
    // Bypass пока ничего не меняет, но параметр уже сохраняется и автоматизируется.

    // Пики для индикаторов в редакторе
    peakL = buffer.getNumChannels() > 0 ? buffer.getMagnitude (0, 0, buffer.getNumSamples()) : 0.0f;
    peakR = buffer.getNumChannels() > 1 ? buffer.getMagnitude (1, 0, buffer.getNumSamples()) : peakL.load();
}

void AutoMasterProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    if (auto xml = apvts.copyState().createXml())
        copyXmlToBinary (*xml, destData);
}

void AutoMasterProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    if (auto xml = getXmlFromBinary (data, sizeInBytes))
        if (xml->hasTagName (apvts.state.getType()))
            apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessorEditor* AutoMasterProcessor::createEditor() { return new AutoMasterEditor (*this); }

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter() { return new AutoMasterProcessor(); }
