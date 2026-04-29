#pragma once
#include "UObject.h"

#ifdef UpdateResource
#undef UpdateResource
#endif

#define LOCK_READ_WRITE (uint8_t)2

struct FBulkDataBase
{
	char pad[16];
	int64 BulkDataSize;
	int64 BulkDataOffset;
	int BulkDataFlags;
	uint8_t LockStatus;
	char _pad[3];

	void* Realloc(int64 InElementCount);
	bool isSingleUse() const { return (BulkDataFlags & 0x8) != 0; }
	void* Lock(unsigned int LockFlags);
	void Unlock() const;
};
VALIDATE_SIZE(FBulkDataBase, 40);
VALIDATE_OFFSET(FBulkDataBase, BulkDataFlags, 0x20);
VALIDATE_OFFSET(FBulkDataBase, LockStatus, 0x24);

struct FTexture2DMipMap
{
	int SizeX;
	int SizeY;
	int SizeZ;
	char _pad[4];
	FBulkDataBase BulkData;
};
VALIDATE_SIZE(FTexture2DMipMap, 56);
VALIDATE_OFFSET(FTexture2DMipMap, BulkData, 0x10);

struct FTexturePlatformData
{
	int SizeX;
	int SizeY;
	char _pad[4];
	int PixelFormat;
	char __pad[8];
	TArray<FTexture2DMipMap*> Mips;
	char ___pad[8];
};
VALIDATE_SIZE(FTexturePlatformData, 48);
VALIDATE_OFFSET(FTexturePlatformData, PixelFormat, 0x0C);
VALIDATE_OFFSET(FTexturePlatformData, Mips, 0x18);

class UTexture2D : public UObject
{
public:
	char _pad[360];
	FTexturePlatformData* PlatformData;
	char __pad[8];

	void UpdateResource();
};
VALIDATE_SIZE(UTexture2D, 416);
VALIDATE_OFFSET(UTexture2D, PlatformData, 0x190);