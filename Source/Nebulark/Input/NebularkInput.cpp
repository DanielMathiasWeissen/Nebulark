#include "NebularkInput.h"

#include "EnhancedInputComponent.h"
#include "Nebulark/Public/NebularkPawn.h"

FNebularkInput::FNebularkInput()
{
}

FNebularkInput::FNebularkInput(const ExitGames::Common::JArray<nByte>* data)
{
	_data = data->getElementAt(0);
	_horizontal = data->getElementAt(1);
	_vertical = data->getElementAt(2);
	_angle = data->getElementAt(3);
	_magnitude = data->getElementAt(4);
}

void FNebularkInput::SetDataLeft(bool value)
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

void FNebularkInput::SetDataRight(bool value)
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

void FNebularkInput::SetDataForward(bool value)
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

void FNebularkInput::SetDataBackwards(bool value)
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

bool FNebularkInput::DataIsLeft() const
{
	return (_data & LEFT) != 0;
}

bool FNebularkInput::DataIsRight() const
{
	return (_data & RIGHT) != 0;
}

bool FNebularkInput::DataIsForward() const
{
	return (_data & FORWARD) != 0;
}

bool FNebularkInput::DataIsBackward() const
{
	return (_data & BACKWARDS) != 0;
}

FORCEINLINE FCReal FNebularkInput::FromByteToFCReal(uint8_t byte)
{
	int32 iValue = byte - 128;
	return FCReal(iValue) / 127;
}

FORCEINLINE uint8_t FNebularkInput::FromFloatToByte(float value)
{
	int iValue = FMath::Clamp(value,-1.0f,1.0f) * 127.0f;
	return static_cast<uint8_t>(128 + iValue);
}

FCVector2 FNebularkInput::GetNormalizedDirection() const
{
	if (_horizontal == 0 && _vertical == 0) return FCVector2::zero();

	FCVector2 direction;
	direction.x = FromByteToFCReal(_horizontal);
	direction.y = FromByteToFCReal(_vertical);
	return FCVector2::normalize(direction);
}

void FNebularkInput::SetHorizontal(float value)
{
	_horizontal = FromFloatToByte(value);
}

void FNebularkInput::SetVertical(float value)
{
	_vertical = FromFloatToByte(value);
}

FCVector2 FNebularkInput::Direction() const
{
	if (_horizontal == 0 && _vertical == 0) 
		return FCVector2::zero();

	FCVector2 direction;
	direction.x = FromByteToFCReal(_horizontal);
	direction.y = FromByteToFCReal(_vertical);
	return FCVector2::normalize(direction);
}

void FNebularkInput::Serialize(ExitGames::Common::JArray<nByte>& data) const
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

void ANebularkInput::BeginPlay()
{
	Super::BeginPlay();

	SetupPlayerInputComponent();
}

void ANebularkInput::MoveHorizontal(const FInputActionInstance& InputAction)
{
	float value = InputAction.GetValue().Get<float>();
	input.SetHorizontal(value);
}

void ANebularkInput::MoveVertical(const FInputActionInstance& InputAction)
{
	float value = InputAction.GetValue().Get<float>();
	input.SetVertical(value);
}

void ANebularkInput::PollInput(ExitGames::Common::JArray<nByte>& inputData)
{
	input.Serialize(inputData);
}

void ANebularkInput::SetupPlayerInputComponent()
{
	if (const auto& EnhancedInputComponent = Cast<UEnhancedInputComponent>(InputComponent))
	{
		EnhancedInputComponent->BindAction(IA_MoveHorizontal, ETriggerEvent::Triggered, this, &ANebularkInput::MoveHorizontal);
		EnhancedInputComponent->BindAction(IA_MoveVertical, ETriggerEvent::Triggered, this, &ANebularkInput::MoveVertical);
		EnhancedInputComponent->BindAction(IA_MoveHorizontal, ETriggerEvent::Completed, this, &ANebularkInput::MoveHorizontal);
		EnhancedInputComponent->BindAction(IA_MoveVertical, ETriggerEvent::Completed, this, &ANebularkInput::MoveVertical);
	}
}

void ANebularkInput::SetLocalPlayer(ANebularkPawn* InLocal)
{
	LocalPlayer = InLocal;
}
