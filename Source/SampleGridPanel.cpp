/*
 ==============================================================================
 
 SampleGridPanel.cpp
 Author:  Jonas Blome
 
 ==============================================================================
 */

#include "SampleGridPanel.h"

SampleGridPanel::SampleGridPanel(SaemplAudioProcessor& inProcessor,
                                 SampleItemPanel& inSampleItemPanel,
                                 AudioPlayer& inAudioPlayer,
                                 SampleGridClusterer& inGridClusterer)
:
SampleGridPanelBase(inProcessor, inSampleItemPanel, inAudioPlayer, inGridClusterer)
{
    
}

SampleGridPanel::~SampleGridPanel()
{
    
}

void SampleGridPanel::paint(Graphics& g)
{
    SampleGridPanelBase::paint(g);
    
    // Draw Title
    g.setFont(style->FONT_MEDIUM_SMALL_BOLD);
    g.setColour(style->COLOUR_PANEL_TITLE_FONT);
    g.drawFittedText("Grid View - "
                     + sampleLibrary.getCurrentLibraryPath()
                     + " - " + std::to_string(sampleLibrary.getSampleItems(FILTERED_SAMPLES).size()) + " Samples",
                     style->PANEL_MARGIN * 1.5,
                     0,
                     getWidth() - style->PANEL_MARGIN * 4 - style->PANEL_TITLE_HEIGHT,
                     style->PANEL_TITLE_HEIGHT,
                     Justification::centredLeft,
                     1);
}
