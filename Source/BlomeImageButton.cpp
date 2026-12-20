/*
 ==============================================================================
 
 BlomeImageButton.cpp
 Author:  Jonas Blome
 
 ==============================================================================
 */

#include "BlomeImageButton.h"

BlomeImageButton::BlomeImageButton(String const& name, bool inHasBackground)
:
ImageButton(name),
hasBackground(inHasBackground)
{
    
}

BlomeImageButton::~BlomeImageButton()
{
    
}

void BlomeImageButton::setImageAndActivation(bool isActive, Image image, Colour colour)
{
    setImages(false,
              true,
              true,
              image,
              isActive
              ? style->BUTTON_IS_DEFAULT_ALPHA
              : style->BUTTON_IS_DEFAULT_DEACTIVATED_ALPHA,
              colour,
              Image(),
              isActive
              ? style->BUTTON_IS_OVER_ALPHA
              : style->BUTTON_IS_OVER_DEACTIVATED_ALPHA,
              colour,
              Image(),
              isActive
              ? style->BUTTON_IS_DOWN_ALPHA
              : style->BUTTON_IS_DOWN_DEACTIVATED_ALPHA,
              colour);
}

void BlomeImageButton::paintButton(Graphics& g, bool isOver, bool isDown)
{
    if (hasBackground)
    {
        // Draw button background
        g.setColour(style->COLOUR_ACCENT_DARK);
        g.fillRoundedRectangle(getLocalBounds().toFloat(), style->CORNER_SIZE_MEDIUM);
    }
    
    ImageButton::paintButton(g, isOver, isDown);
}
