#include "QuantumInput.h"

#include "Nebulark/Pawn/NebularkPawn.h"

FQuantumInput::FQuantumInput()
{
}

FQuantumInput::FQuantumInput(const ExitGames::Common::JArray<nByte>* data)
{
	_data = data->getElementAt(0);
	_horizontal = data->getElementAt(1);
	_vertical = data->getElementAt(2);
	_angle = data->getElementAt(3);
	_magnitude = data->getElementAt(4);
}

void FQuantumInput::SetDataLeft(bool value)
{
	if (value)
	{
		_data |= LEFT;
	}
	else
	{
		_data &= ~LEFT;
	}
}

void FQuantumInput::SetDataRight(bool value)
{
	if (value)
	{
		_data |= RIGHT;
	}
	else
	{
		_data &= ~RIGHT;
	}
}

void FQuantumInput::SetDataForward(bool value)
{
	if (value)
	{
		_data |= FORWARD;
	}
	else
	{
		_data &= ~FORWARD;
	}
}

void FQuantumInput::SetDataBackwards(bool value)
{
	if (value)
	{
		_data |= BACKWARDS;
	}
	else
	{
		_data &= ~BACKWARDS;
	}
}

bool FQuantumInput::DataIsLeft() const
{
	return (_data & LEFT) != 0;
}

bool FQuantumInput::DataIsRight() const
{
	return (_data & RIGHT) != 0;
}

bool FQuantumInput::DataIsForward() const
{
	return (_data & FORWARD) != 0;
}

bool FQuantumInput::DataIsBackward() const
{
	return (_data & BACKWARDS) != 0;
}

FORCEINLINE FCReal FQuantumInput::FromByteToFCReal(uint8_t byte)
{
	int32 iValue = byte - 128;
	return FCReal(iValue) / 127;
}

FORCEINLINE uint8_t FQuantumInput::FromFloatToByte(float value)
{
	int iValue = FMath::Clamp(value,-1.0f,1.0f) * 127.0f;
	return static_cast<uint8_t>(128 + iValue);
}

FCVector2 FQuantumInput::GetNormalizedDirection() const
{
	if (_horizontal == 0 && _vertical == 0) return FCVector2::zero();

	FCVector2 direction;
	direction.x = FromByteToFCReal(_horizontal);
	direction.y = FromByteToFCReal(_vertical);
	return FCVector2::normalize(direction);
}

void FQuantumInput::SetHorizontal(float value)
{
	_horizontal = FromFloatToByte(value);
}

void FQuantumInput::SetVertical(float value)
{
	_vertical = FromFloatToByte(value);
}

void FQuantumInput::Serialize(ExitGames::Common::JArray<nByte>& data) const
{
	data.removeAllElements();
	data.addElement(_data);
	data.addElement(_horizontal);
	data.addElement(_vertical);
	data.addElement(_angle);
	data.addElement(_magnitude);
	// fill with zeros (capacity is configured input FixedSize)
	for (uint32_t i = 0; i < (data.getCapacity() - 5); i++) {
		data.addElement(0);
	}
}

void AQuantumInput::MoveHorizontal(float value)
{
	input.SetHorizontal(value);
}

void AQuantumInput::MoveVertical(float value)
{
	input.SetVertical(value);
}

void AQuantumInput::PollInput(ExitGames::Common::JArray<nByte>& inputData)
{
	input.Serialize(inputData);
}

void AQuantumInput::SetLocalPlayer(ANebularkPawn* InLocal)
{
	LocalPlayer = InLocal;
}
