#include "pch.h"
#include "FWeakObjectPtr.h"

void FWeakObjectPtr::operator=(const UObject* Object)
{
	static uintptr_t pat = _pattern(PATID_FWeakObjectPtr_Equal);

	if (pat)
		((void(*)(FWeakObjectPtr*, const UObject*))pat)(this, Object);
}

FWeakObjectPtr::FWeakObjectPtr(const UObject* Object)
{
	(*this) = Object;
}

UObject* FWeakObjectPtr::Get() const
{
	static uintptr_t pat = _pattern(PATID_FWeakObjectPtr_Get);

	if (pat)
		return ((UObject*(*)(const FWeakObjectPtr*))pat)(this);
	else
		return nullptr;
}

bool FWeakObjectPtr::IsValid() const
{
	static uintptr_t pat = _pattern(PATID_FWeakObjectPtr_IsValid);

	if (pat)
		return ((bool(__fastcall*)(const FWeakObjectPtr*))pat)(this);
	else
		return false;
}