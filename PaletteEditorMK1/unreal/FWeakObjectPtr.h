#pragma once
#include "UObject.h"

struct FWeakObjectPtr
{
public:
	int ObjectIndex;
	int ObjectSerialNumber;

	FWeakObjectPtr()
		: ObjectIndex(-1),
		ObjectSerialNumber(0)
	{
	}

	FWeakObjectPtr(const UObject* Object);

	void operator=(const UObject* Object);

	FWeakObjectPtr& operator=(const FWeakObjectPtr&) = default;

	UObject* Get() const;

	bool IsValid() const;
};