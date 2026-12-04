#pragma once
#include <juce_gui_extra/juce_gui_extra.h>
#include <BinaryData.h>

class HazeScreen : public juce::Component
{
    public:
        HazeScreen()
        {
        background = juce::ImageCache::getFromMemory(BinaryData::background_png, BinaryData::background_pngSize);
        pixelFont = juce::Typeface::createSystemTypefaceFor(BinaryData::PressStart2PRegular_ttf, BinaryData::PressStart2PRegular_ttfSize);
        setSize(880, 640);
        }
        void paint(juce::Graphics& g) override
        {
            g.setImageResamplingQuality(juce::Graphics::lowResamplingQuality);
            g.drawImageAt(background, 0, 0);

            // Title: dark shadow, pink shadow, then yellow on top
            g.setFont(juce::FontOptions(pixelFont).withHeight(32.0f));

            g.setColour(juce::Colour(0xff1b1530));
            g.drawText("HAZE", 40, 36, 200, 40, juce::Justification::centredLeft);

            g.setColour(juce::Colour(0xffe8456b));
            g.drawText("HAZE", 36, 32, 200, 40, juce::Justification::centredLeft);

            g.setColour(juce::Colour(0xfff5c542));
            g.drawText("HAZE", 32, 28, 200, 40, juce::Justification::centredLeft);
        }
    private:
        juce::Image background;
        juce::Typeface::Ptr pixelFont;
};