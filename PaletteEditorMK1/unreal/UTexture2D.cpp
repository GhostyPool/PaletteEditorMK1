#include "pch.h"
#include "UTexture2D.h"

void UTexture2D::UpdateResource()
{
	static uintptr_t pat = _pattern(PATID_UTexture2D_UpdateResource);

	if (pat)
		((void(*)(UTexture2D*))pat)(this);
}

void* FBulkDataBase::Realloc(int64 InElementCount)
{
	static uintptr_t pat = _pattern(PATID_BulkData_Realloc);

	if (LockStatus == LOCK_READ_WRITE)
	{
		if (pat)
			return ((void*(*)(FBulkDataBase*, int64))pat)(this, InElementCount);
		else
			return nullptr;
	}
	else
	{
		LOG_ERROR("BulkData isn't locked for read/write!");
		return nullptr;
	}
}

void* FBulkDataBase::Lock(unsigned int LockFlags)
{
	static uintptr_t pat = _pattern(PATID_BulkData_Lock);

	if (pat)
		return ((void*(*)(FBulkDataBase*, unsigned int))pat)(this, LockFlags);
	else
		return nullptr;
}

void FBulkDataBase::Unlock() const
{
	static uintptr_t pat = _pattern(PATID_BulkData_Unlock);

	if (pat)
		((void(*)(const FBulkDataBase*))pat)(this);
}