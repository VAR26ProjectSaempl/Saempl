/*
 ==============================================================================
 
 SamplePlanePanel.cpp
 Author:  Jonas Blome
 
 ==============================================================================
 */

#include "SamplePlanePanel.h"

SamplePlanePanel::SamplePlanePanel(SaemplAudioProcessor& inProcessor,
                                   SampleItemPanel& inSampleItemPanel,
                                   AudioPlayer& inAudioPlayer,
                                   SampleGridClusterer& inGridClusterer)
:
SampleGridPanelBase(inProcessor, inSampleItemPanel, inAudioPlayer, inGridClusterer)
{
    
}

SamplePlanePanel::~SamplePlanePanel()
{
    
}

void SamplePlanePanel::paint(Graphics& g)
{
    SampleGridPanelBase::paint(g);
    
    // Draw Title
    g.setFont(style->FONT_MEDIUM_SMALL_BOLD);
    g.setColour(style->COLOUR_PANEL_TITLE_FONT);
    g.drawFittedText("Plane View - "
                     + sampleLibrary.getCurrentLibraryPath()
                     + " - " + std::to_string(sampleLibrary.getSampleItems(FILTERED_SAMPLES).size()) + " Samples",
                     style->PANEL_MARGIN * 1.5,
                     0,
                     getWidth() - style->PANEL_MARGIN * 4 - style->PANEL_TITLE_HEIGHT,
                     style->PANEL_TITLE_HEIGHT,
                     Justification::centredLeft,
                     1);
}
