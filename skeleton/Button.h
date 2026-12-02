#pragma once

#include <functional>
#include <GL/freeglut.h>
#include "RenderUtils.hpp"

class Button {
public:
	// Creates an Button
	// Arguments:
	//		- container: the container that will contain the button (scene or another container)
	//		- x: x position of the button
	//		- y: y position of the button
	//		- hitAreaW: width of the button clickable area
	//		- hitAreaH: height of the button clickable area
	//		- rotation: rotation of the button

	Button(GLuint tex, float px, float py, float w, float h, std::function<void()> callback, std::function<void()> hover = nullptr)
		: texture(tex),
		x(px), y(py),
		width(w), height(h),
		onClick(callback),
		onHover(hover)
	{
	}
	~Button() {};

	//Set the button to handle events or not.
	void setInteractive(bool interactive) { m_bInteractive = interactive; };

	//It returns true if the mouse coordinates (mx, my)
	//are inside the hit area of the button, false otherwise
	void mouseCallback(float mx, float my) const
	{
		if (mx >= x && mx <= x + width &&
			my >= y && my <= y + height)
		{
			if (onClick)
				onClick();
			
		}
	}

	void mouseInside(float mx, float my) const
	{
		if (mx >= x && mx <= x + width &&
			my >= y && my <= y + height)
		{
			if (onHover)
				onHover();

		}
	}
	
	void render()
	{
		Snippets::drawImage(texture, x, y, width, height);
	}

private:
	GLuint texture = 0;

	float x, y, width, height;

	std::function<void()> onClick = nullptr;
	std::function<void()> onHover = nullptr;

	//State variables of the button,
	//used to detect the different events of the button
	bool m_bIsPressed = false;
	bool m_bIsHovered = false;
	bool m_bInteractive = false;

};