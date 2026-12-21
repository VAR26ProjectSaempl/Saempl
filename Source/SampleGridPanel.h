/*
 ==============================================================================
 
 SampleGridPanel.h
 Author:  Jonas Blome
 
 ==============================================================================
 */

#pragma once

#include "SampleGridPanelBase.h"
#include "SampleItemPanel.h"
#include "BlomeSampleGridView.h"
#include "SampleGridOptionsPanel.h"

/**
 Holds the grid for displaying the library sample item collection.
 */
class SampleGridPanel
:
public SampleGridPanelBase
{
public:
    SampleGridPanel(SaemplAudioProcessor& inProcessor,
                    SampleItemPanel& inSampleItemPanel,
                    AudioPlayer& inAudioPlayer,
                    SampleGridClusterer& inGridClusterer);
    ~SampleGridPanel() override;
    
private:
    void paint(Graphics& g) override;
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SampleGridPanel)
};
