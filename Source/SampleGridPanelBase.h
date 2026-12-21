/*
 ==============================================================================
 
 SampleGridPanel.h
 Author:  Jonas Blome
 
 ==============================================================================
 */

#pragma once

#include "PanelBase.h"
#include "SampleItemPanel.h"
#include "SampleGridOptionsPanel.h"
#include "BlomeSampleGridView.h"

/**
 Holds the grid for displaying the library sample item collection.
 */
class SampleGridPanelBase
:
public PanelBase
{
public:
    /**
     The constructor for the sample grid panel base.
     
     @param inProcessor the processor object of the current plugin instance.
     @param inSampleItemPanel the panel for previewing SampleItem objects.
     @param inAudioPlayer the audio player for sample preview playback.
     @param inSampleGrid the sample grid to display.
     */
    SampleGridPanelBase(SaemplAudioProcessor& inProcessor,
                        SampleItemPanel& inSampleItemPanel,
                        AudioPlayer& inAudioPlayer,
                        SampleGridClusterer& inGridClusterer);
    ~SampleGridPanelBase() override;
    bool keyPressed(KeyPress const& key) override;
    /**
     Show the sample in the grid view.
     
     @param inFilePath the path to the sample file.
     */
    void showSample(String inFilePath);
    /**
     Selects a random sample on the grid.
    */
    void selectRandomSample();
    
protected:
    SampleLibrary& sampleLibrary;
    SampleItemPanel& sampleItemPanel;
    AudioPlayer& audioPlayer;
    SampleGridClusterer& gridClusterer;
    std::unique_ptr<BlomeSampleGridView> mSampleGrid;
    std::unique_ptr<Viewport> mGridViewport;
    std::unique_ptr<BlomeImageButton> mChangeGridClusteringOptionsButton;
    std::unique_ptr<Slider> mZoomSlider;
    std::unique_ptr<TextButton> mHarmonicPresetButton;
    std::unique_ptr<TextButton> mDrumsPresetButton;
    std::unique_ptr<TextButton> mMonophonicPresetButton;
    std::unique_ptr<TextButton> mFoleyPresetButton;
    
    void paint(Graphics& g) override;
    void setPanelComponents() override;
    void resizePanelComponents() override;
    void visibilityChanged() override;
    /**
     Moves the viewport's centre position the given position.
     
     @param newPosition the new centre position.
     */
    void centrePositionInGridViewport(Point<int>& newPosition);
    
    JUCE_DECLARE_NON_COPYABLE_WITH_LEAK_DETECTOR(SampleGridPanelBase)
};
