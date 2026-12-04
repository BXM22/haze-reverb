#include <juce_gui_extra/juce_gui_extra.h>
#include "HazeScreen.h"



class MainWindow : public juce::DocumentWindow
{
public:
    MainWindow()
        : DocumentWindow("Haze", juce::Colour(0xff2e2350), closeButton)
    {
        setUsingNativeTitleBar(true);
        setContentOwned(new HazeScreen(), true);
        centreWithSize(880, 640);
        setVisible(true);
    }

    void closeButtonPressed() override
    {
        juce::JUCEApplication::getInstance()->systemRequestedQuit();
    }
};

class HazeApp : public juce::JUCEApplication
{
public:
    const juce::String getApplicationName() override    { return "Haze"; }
    const juce::String getApplicationVersion() override { return "0.1.0"; }

    void initialise(const juce::String&) override { window = std::make_unique<MainWindow>(); }
    void shutdown() override                      { window.reset(); }

private:
    std::unique_ptr<MainWindow> window;
};

START_JUCE_APPLICATION(HazeApp)