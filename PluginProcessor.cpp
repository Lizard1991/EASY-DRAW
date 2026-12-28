#include "PluginProcessor.h"
#include "PluginEditor.h"

EasyDrawProcessor::EasyDrawProcessor()
    : AudioProcessor (BusesProperties()
                        .withInput  ("Input",  juce::AudioChannelSet::stereo(), true)
                        .withOutput ("Output", juce::AudioChannelSet::stereo(), true)),
      apvts (*this, nullptr, "PARAMETERS", createLayout())
{
}

juce::AudioProcessorValueTreeState::ParameterLayout EasyDrawProcessor::createLayout()
{
    std::vector<std::unique_ptr<juce::RangedAudioParameter>> params;

    // Un interruptor de activación por efecto
    for (const auto& fx : EasyDraw::effects)
        params.push_back (std::make_unique<juce::AudioParameterBool> (
            juce::ParameterID { juce::String (fx.id) + "_on", 1 }, juce::String (fx.label) + " ON", false));

    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "mix", 1 }, "MIX", 0.0f, 1.0f, 1.0f));
    params.push_back (std::make_unique<juce::AudioParameterFloat> (
        juce::ParameterID { "volume", 1 }, "VOLUME", juce::NormalisableRange<float> (-60.0f, 6.0f), 0.0f));

    return { params.begin(), params.end() };
}

bool EasyDrawProcessor::isBusesLayoutSupported (const BusesLayout& layouts) const
{
    return layouts.getMainOutputChannelSet() == juce::AudioChannelSet::stereo()
        && layouts.getMainInputChannelSet()  == juce::AudioChannelSet::stereo();
}

void EasyDrawProcessor::prepareToPlay (double, int) {}

void EasyDrawProcessor::processBlock (juce::AudioBuffer<float>& buffer, juce::MidiBuffer&)
{
    juce::ScopedNoDenormals noDenormals;
    // TODO (fase DSP): aplicar los efectos solo en las regiones dibujadas.
    // Por ahora la señal pasa sin modificar, tal como exige la especificación
    // cuando no hay efectos aplicados.
    juce::ignoreUnused (buffer);
}

juce::AudioProcessorEditor* EasyDrawProcessor::createEditor()
{
    return new EasyDrawEditor (*this);
}

void EasyDrawProcessor::getStateInformation (juce::MemoryBlock& destData)
{
    auto state = apvts.copyState();
    std::unique_ptr<juce::XmlElement> xml (state.createXml());
    copyXmlToBinary (*xml, destData);
}

void EasyDrawProcessor::setStateInformation (const void* data, int sizeInBytes)
{
    std::unique_ptr<juce::XmlElement> xml (getXmlFromBinary (data, sizeInBytes));
    if (xml != nullptr && xml->hasTagName (apvts.state.getType()))
        apvts.replaceState (juce::ValueTree::fromXml (*xml));
}

juce::AudioProcessor* JUCE_CALLTYPE createPluginFilter()
{
    return new EasyDrawProcessor();
}
