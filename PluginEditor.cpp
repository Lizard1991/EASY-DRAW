#include "PluginEditor.h"

EasyDrawEditor::EasyDrawEditor (EasyDrawProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    setSize (1000, 260);   // ventana compacta y horizontal

    for (auto* l : { &title, &subtitle, &slogan })
    {
        l->setJustificationType (juce::Justification::centred);
        addAndMakeVisible (l);
    }
    title.setFont (juce::FontOptions (28.0f, juce::Font::bold));
    title.setColour (juce::Label::textColourId, EasyDraw::Colours::accent);
    subtitle.setFont (juce::FontOptions (12.0f));
    subtitle.setColour (juce::Label::textColourId, EasyDraw::Colours::text);
    slogan.setFont (juce::FontOptions (11.0f));
    slogan.setColour (juce::Label::textColourId, EasyDraw::Colours::mint);

    for (const auto& fx : EasyDraw::effects)
    {
        auto* b = effectButtons.add (new juce::TextButton (fx.label));
        b->setClickingTogglesState (true);
        b->setColour (juce::TextButton::buttonOnColourId, EasyDraw::Colours::mint);
        b->setColour (juce::TextButton::textColourOnId, EasyDraw::Colours::background);
        addAndMakeVisible (b);

        attachments.push_back (std::make_unique<juce::AudioProcessorValueTreeState::ButtonAttachment> (
            processor.apvts, juce::String (fx.id) + "_on", *b));
    }
}

void EasyDrawEditor::paint (juce::Graphics& g)
{
    g.fillAll (EasyDraw::Colours::background);
    g.setColour (EasyDraw::Colours::panel);
    g.fillRoundedRectangle (getLocalBounds().reduced (10).toFloat(), 8.0f);

    // Área reservada para la onda vocal
    g.setColour (EasyDraw::Colours::textDim);
    g.drawText ("[ onda vocal: pendiente ]", getLocalBounds().withTrimmedTop (120).withTrimmedBottom (110),
                juce::Justification::centred);
}

void EasyDrawEditor::resized()
{
    auto area = getLocalBounds().reduced (16);

    auto header = area.removeFromTop (60);
    title.setBounds (header.removeFromTop (36));
    subtitle.setBounds (header.removeFromTop (16));
    slogan.setBounds (header);

    area.removeFromTop (8);
    auto row = area.removeFromBottom (44);
    const int w = row.getWidth() / (int) effectButtons.size();
    for (auto* b : effectButtons)
        b->setBounds (row.removeFromLeft (w).reduced (3));
}
