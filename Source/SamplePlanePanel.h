/*
 ==============================================================================
 
 SamplePlanePanel.h
 Author:  Jonas Blome
 
 ==============================================================================
 */

#pragma once

#include "SampleGridPanelBase.h"
#include "SampleItemPanel.h"

/**
 Holds the plane for displaying the library sample item collection.
 */
class SamplePlanePanel
:
public SampleGridPanelBase
{
public:
    SamplePlanePanel(SaemplAudioProcessor& inProcessor,
                     SampleItemPanel& inSampleItemPanel,
                     AudioPlayer& inAudioPlayer,
                     SampleGridClusterer& inGridClusterer);
    ~SamplePlanePanel() override;
    
private:
    void paint(Graphics& g) override;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SamplePlanePanel)
};
