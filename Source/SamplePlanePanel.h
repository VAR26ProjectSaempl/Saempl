/*
 ==============================================================================
 
 SamplePlanePanel.h
 Author:  Jonas Blome
 
 ==============================================================================
 */

#pragma once

#include "PanelBase.h"
#include "SampleItemPanel.h"

/**
 Holds the plane for displaying the library sample item collection.
 */
class SamplePlanePanel
:
public PanelBase
{
public:
    /**
     The constructor for the sample plane panel.
     
     @param inProcessor the processor object of the current plugin instance.
     @param inSampleItemPanel the panel for previewing SampleItem objects.
     @param inAudioPlayer the audio player for sample preview playback.
     */
    SamplePlanePanel(SaemplAudioProcessor& inProcessor,
                    SampleItemPanel& inSampleItemPanel,
                    AudioPlayer& inAudioPlayer);
    ~SamplePlanePanel() override;
    bool keyPressed(KeyPress const& key) override;
    
private:
    SampleLibrary& sampleLibrary;
    SampleItemPanel& sampleItemPanel;
    AudioPlayer& audioPlayer;
    
    void paint(Graphics& g) override;
    void setPanelComponents() override;
    void resizePanelComponents() override;
    void visibilityChanged() override;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SamplePlanePanel)
};
