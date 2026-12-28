#include "PluginEditor.h"
#include <BinaryData.h>

using namespace juce;

DualDissonanceAudioProcessorEditor::DualDissonanceAudioProcessorEditor (DualDissonanceAudioProcessor& p)
    : AudioProcessorEditor (&p), processor (p)
{
    // La ilustración se incrusta dentro del plugin: no depende de archivos externos al instalarlo.
    background = ImageFileFormat::loadFrom (BinaryData::background_png,
                                             (size_t) BinaryData::background_pngSize);

    setLookAndFeel (&lookAndFeel);
    auto setup = [this](Slider& s) {
        s.setSliderStyle(Slider::RotaryHorizontalVerticalDrag);
        s.setTextBoxStyle(Slider::NoTextBox, false, 0, 0);
        s.setColour(Slider::rotarySliderFillColourId, Colour(0xffff4267));
        s.setColour(Slider::rotarySliderOutlineColourId, Colour(0xff35121d));
        s.setColour(Slider::thumbColourId, Colour(0xffff9aad));
        addAndMakeVisible(s);
    };
    setup(downPitch); setup(downMix); setup(masterMix); setup(upPitch); setup(upMix); setup(rate); setup(amount);

    auto label = [this](Label& l) {
        l.setJustificationType(Justification::centred);
        l.setColour(Label::textColourId, Colour(0xffffd7df));
        l.setColour(Label::backgroundColourId, Colour(0xe9000008));
        l.setFont(Font(17.0f, Font::bold));
        addAndMakeVisible(l);
    };
    label(downPitchValue); label(downMixValue); label(masterValue);
    label(upPitchValue); label(upMixValue); label(rateValue); label(amountValue);

    syncButton.setButtonText("FREE / SYNC");
    syncButton.setColour(ToggleButton::textColourId, Colour(0xffffd7df));
    addAndMakeVisible(syncButton);
    divisionBox.addItemList(StringArray {"1/1","1/2","1/4","1/8","1/16","1/32","1/4D","1/8D","1/16D","1/4T","1/8T","1/16T"}, 1);
    addAndMakeVisible(divisionBox);

    auto& state = processor.parameters;
    aDownPitch = std::make_unique<SliderAttachment>(state, "DOWN_PITCH", downPitch);
    aDownMix = std::make_unique<SliderAttachment>(state, "DOWN_MIX", downMix);
    aMaster = std::make_unique<SliderAttachment>(state, "MASTER_MIX", masterMix);
    aUpPitch = std::make_unique<SliderAttachment>(state, "UP_PITCH", upPitch);
    aUpMix = std::make_unique<SliderAttachment>(state, "UP_MIX", upMix);
    aRate = std::make_unique<SliderAttachment>(state, "RATE", rate);
    aAmount = std::make_unique<SliderAttachment>(state, "AMOUNT", amount);
    aSync = std::make_unique<ButtonAttachment>(state, "SYNC", syncButton);
    aDivision = std::make_unique<ComboAttachment>(state, "SYNC_DIVISION", divisionBox);

    auto addListener = [this](Slider& s) { s.onValueChange = [this] { updateReadouts(); }; };
    addListener(downPitch); addListener(downMix); addListener(masterMix);
    addListener(upPitch); addListener(upMix); addListener(rate); addListener(amount);
    updateReadouts();
    setSize(1200, 670);
}

void DualDissonanceAudioProcessorEditor::paint (Graphics& g)
{
    g.fillAll(Colour(0xff10070d));
    if (background.isValid())
        g.drawImage(background, getLocalBounds().toFloat(), RectanglePlacement::stretchToFit);
    else {
        g.setColour(Colours::white);
        g.drawFittedText("No se encontró Resources/background.png", getLocalBounds(), Justification::centred, 1);
    }
}

void DualDissonanceAudioProcessorEditor::styleSlider (Slider&, Label&, const String&) {}

void DualDissonanceAudioProcessorEditor::updateReadouts()
{
    downPitchValue.setText(String((int) std::round(downPitch.getValue())) + " cents", dontSendNotification);
    downMixValue.setText(String((int) std::round(downMix.getValue() * 100.0)) + "%", dontSendNotification);
    masterValue.setText(String((int) std::round(masterMix.getValue() * 100.0)) + "%", dontSendNotification);
    upPitchValue.setText("+" + String((int) std::round(upPitch.getValue())) + " cents", dontSendNotification);
    upMixValue.setText(String((int) std::round(upMix.getValue() * 100.0)) + "%", dontSendNotification);
    rateValue.setText(String(rate.getValue(), 2) + " Hz", dontSendNotification);
    amountValue.setText(String((int) std::round(amount.getValue())) + "%", dontSendNotification);
}

void DualDissonanceAudioProcessorEditor::resized()
{
    // Coordenadas normalizadas aproximadas a partir de la composición original.
    auto place = [this](Component& c, float x, float y, float w, float h) {
        c.setBounds((int)(x * getWidth()), (int)(y * getHeight()),
                    (int)(w * getWidth()), (int)(h * getHeight()));
    };
    place(downPitch, .055f, .145f, .105f, .19f);
    place(downMix,   .170f, .145f, .105f, .19f);
    place(masterMix, .390f, .395f, .220f, .34f);
    place(upPitch,   .735f, .145f, .105f, .19f);
    place(upMix,     .850f, .145f, .105f, .19f);
    place(rate,      .395f, .765f, .105f, .17f);
    place(amount,    .535f, .765f, .105f, .17f);

    place(downPitchValue, .060f, .335f, .095f, .045f);
    place(downMixValue,   .175f, .335f, .095f, .045f);
    place(masterValue,    .445f, .735f, .110f, .040f);
    place(upPitchValue,   .740f, .335f, .095f, .045f);
    place(upMixValue,     .855f, .335f, .095f, .045f);
    place(rateValue,      .385f, .925f, .115f, .040f);
    place(amountValue,    .530f, .925f, .115f, .040f);
    place(syncButton,     .015f, .925f, .105f, .040f);
    place(divisionBox,    .125f, .925f, .105f, .040f);
}

DualDissonanceAudioProcessorEditor::~DualDissonanceAudioProcessorEditor()
{
    setLookAndFeel(nullptr);
}
