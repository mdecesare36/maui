#pragma once
#include <Windows.h>
#include "Coordinate.h"

struct Message {
	enum class MessageType {
		KeyboardMessage,
		MouseMessage
	} messageType;
	Message(MessageType mt) : messageType(mt) {}
};

struct KeyboardMessage : public Message
{
	KeyboardMessage(bool isRepeat, WPARAM keyCode) : isRepeat(isRepeat), keyCode(keyCode), Message(Message::MessageType::KeyboardMessage) {}
	bool isRepeat;
	WPARAM keyCode;
};

struct MouseMessage : public Message
{
	enum class MouseMessageType
	{
		// what triggered the message
		MouseMove,
		LeftButtonDown,
		LeftButtonUp
	} mouseMessageType;
	MouseMessage(Coordinate coords, bool leftButtonDown, bool rightButtonDown, MouseMessage::MouseMessageType mouseMessageType) :
		coords(coords), leftButtonDown(leftButtonDown),
		mouseMessageType(mouseMessageType),
		rightButtonDown(rightButtonDown), Message(Message::MessageType::MouseMessage)
	{}
	Coordinate coords;
	bool leftButtonDown;
	bool rightButtonDown;
};