/*
 ==============================================================================
 
 SamplePlanePanel.cpp
 Author:  Jonas Blome
 
 ==============================================================================
 */

#include "SamplePlanePanel.h"

SamplePlanePanel::SamplePlanePanel(SaemplAudioProcessor& inProcessor, SampleItemPanel& inSampleItemPanel, AudioPlayer& inAudioPlayer)
:
PanelBase(inProcessor),
sampleLibrary(currentProcessor.getSampleLibrary()),
sampleItemPanel(inSampleItemPanel),
audioPlayer(inAudioPlayer)
{
    setSize(style->SAMPLE_NAVIGATION_PANEL_WIDTH, style->SAMPLE_NAVIGATION_PANEL_HEIGHT);
    setPanelComponents();
    setWantsKeyboardFocus(true);
}

SamplePlanePanel::~SamplePlanePanel()
{
    
}

void SamplePlanePanel::centrePositionInGridViewport(Point<int>& newPosition)
{
    newPosition.addXY(-mGridViewport->getWidth() / 2, -mGridViewport->getHeight() / 2);
    mGridViewport->setViewPosition(newPosition);
}

void SamplePlanePanel::selectRandomSample()
{
    Point<int > newPosition = mSampleGrid->selectRandomTile();
    centrePositionInGridViewport(newPosition);
}

void SamplePlanePanel::paint(Graphics& g)
{
    // Set background
    g.setColour(style->COLOUR_ACCENT_MEDIUM);
    g.fillRoundedRectangle(getLocalBounds()
                           .toFloat()
                           .withTrimmedLeft(style->PANEL_MARGIN * 0.5)
                           .withTrimmedTop(style->PANEL_MARGIN * 0.25)
                           .withTrimmedRight(style->PANEL_MARGIN * 0.25)
                           .withTrimmedBottom(style->PANEL_MARGIN * 0.25),
                           style->CORNER_SIZE_MEDIUM);
    
    // Draw Title
    drawDropShadow(g,
                   Rectangle<int>(0, 0, getWidth(), 20),
                   0,
                   0,
                   70,
                   style);
    g.setColour(style->COLOUR_ACCENT_DARK);
    g.fillRoundedRectangle(getLocalBounds()
                           .removeFromTop(style->PANEL_TITLE_HEIGHT)
                           .withTrimmedLeft(style->PANEL_MARGIN)
                           .withTrimmedTop(style->PANEL_MARGIN * 0.75)
                           .withTrimmedRight(style->PANEL_MARGIN * 0.25 + style->PANEL_TITLE_HEIGHT)
                           .withTrimmedBottom(style->PANEL_MARGIN * 0.25)
                           .toFloat(),
                           style->CORNER_SIZE_MEDIUM);
    g.setFont(style->FONT_MEDIUM_SMALL_BOLD);
    g.setColour(style->COLOUR_PANEL_TITLE_FONT);
    g.drawFittedText("Plane View - "
                     + sampleLibrary.getCurrentLibraryPath()
                     + " - " + std::to_string(sampleLibrary.getSampleItems(FILTERED_SAMPLES).size()) + " Samples",
                     style->PANEL_MARGIN * 1.5,
                     0,
                     getWidth() - style->PANEL_MARGIN * 4 - style->PANEL_TITLE_HEIGHT,
                     style->PANEL_TITLE_HEIGHT,
                     Justification::centred,
                     1);
}

void SamplePlanePanel::setPanelComponents()
{
    resizePanelComponents();
}

void SamplePlanePanel::resizePanelComponents()
{
    
}

void SamplePlanePanel::visibilityChanged()
{
    
}

bool SamplePlanePanel::keyPressed(KeyPress const& key)
{
    if (!isShowing())
    {
        return false;
    }
    
    int keyCode = key.getKeyCode();
    
    if (keyCode == KeyPress::returnKey)
    {
        mSampleGrid->loadSelectedTileIntoAudioPlayer();
        return true;
    }
    else if (keyCode == KeyPress::escapeKey)
    {
        mSampleGrid->deselectAll();
        return true;
    }
    else if (key.getModifiers().isCommandDown() && keyCode == 65) // Cmd + A
    {
        mSampleGrid->selectAll();
        return true;
    }
    else if (keyCode == KeyPress::leftKey)
    {
        Point<int> newPosition = mSampleGrid->selectLeft();
        centrePositionInGridViewport(newPosition);
        return true;
    }
    else if (keyCode == KeyPress::upKey)
    {
        Point<int> newPosition = mSampleGrid->selectUp();
        centrePositionInGridViewport(newPosition);
        return true;
    }
    else if (keyCode == KeyPress::rightKey)
    {
        Point<int> newPosition = mSampleGrid->selectRight();
        centrePositionInGridViewport(newPosition);
        return true;
    }
    else if (keyCode == KeyPress::downKey)
    {
        Point<int> newPosition = mSampleGrid->selectDown();
        centrePositionInGridViewport(newPosition);
        return true;
    }
    else if (key.getKeyCode() == 75) // K
    {
        mSampleGrid->playSelectedSample();
        return true;
    }
    else if (keyCode == 43) // +
    {
        float currentValue = mZoomSlider->getValue();
        float newValue = currentValue == 1.0 || currentValue == 0.5 ? 1.0 : 0.5;
        mZoomSlider->setValue(newValue, NotificationType::sendNotification);
        return true;
    }
    else if (keyCode == 45) // -
    {
        float currentValue = mZoomSlider->getValue();
        float newValue = currentValue == 0.5 || currentValue == 0.0 ? 0.0 : 0.5;
        mZoomSlider->setValue(newValue, NotificationType::sendNotification);
        return true;
    }
    
    return false;
}
