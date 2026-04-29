#include "pch.h"
#include "PaletteEditor.h"
#include <combaseapi.h>

#ifdef UpdateResource
#undef UpdateResource
#endif

static std::array<uint8_t, 4> RGBAToBGRA(ImVec4& colour)
{
	uint8_t R = colour.x * 255.0f;
	uint8_t G = colour.y * 255.0f;
	uint8_t B = colour.z * 255.0f;
	uint8_t A = colour.w * 255.0f;

	return { B, G, R, A };
}

void PaletteEditor::PaletteData::ApplyPaletteColour()
{
	if (weakPtr.IsValid())
	{
		uint8_t bytes[2048];

		//16 colour segments
		for (int i = 0; i < 16; i++)
		{
			std::array<uint8_t, 4> pixel = RGBAToBGRA(colours[i]);
			uint8_t* segment = bytes + i * (32 * 4);

			//32 pixels each
			for (int p = 0; p < 32; p++)
				memcpy(segment + p * 4, pixel.data(), 4);
		}

		UTexture2D* texture = static_cast<UTexture2D*>(weakPtr.Get());
		FBulkDataBase& bulkdata = texture->PlatformData->Mips.Get(0)->BulkData;

		if (bulkdata.isSingleUse())
			bulkdata.BulkDataFlags &= ~0x8;

		void* data = bulkdata.Lock(LOCK_READ_WRITE);
		if (!data) data = bulkdata.Realloc(2048);

		if (!data)
		{
			LOG_ERROR("Unable to apply new palette colour as BulkData is still nullptr after reallocation!");
			return;
		}

		memcpy(data, bytes, 2048);

		bulkdata.Unlock();

		texture->UpdateResource();
	}
	else
		LOG_WARNING("Tried applying a palette colour to an invalid palette: %s!", name.c_str());
}