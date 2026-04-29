#include "pch.h"
#include "PaletteEditor.h"
#include <mutex>

static const char presetHeader[11] = "PaletteMK1";
bool PaletteEditor::WritePresetToDisk(const std::array<ImVec4, 16>& colours, const wchar_t* path)
{
	FILE* f = _wfopen(path, L"wb");
	if (!f)
	{
		LOG_ERROR("Unable to open file at path \"%ws\" for writing!", path);
		return false;
	}

	if (std::fwrite(presetHeader, sizeof(presetHeader), 1, f) != 1)
	{
		std::fclose(f);
		return false;
	}

	for (const ImVec4& col : colours)
	{
		if (std::fwrite(&col, sizeof(float), 4, f) != 4)
		{
			std::fclose(f);
			return false;
		}
	}

	std::fclose(f);
	return true;
}

bool PaletteEditor::ReadPresetFromDisk(std::array<ImVec4, 16>& colours, const wchar_t* path)
{
	FILE* f = _wfopen(path, L"rb");
	if (!f)
	{
		LOG_ERROR("Unable to open file at path \"%ws\" for reading!", path);
		return false;
	}

	char header[sizeof(presetHeader)];
	bool isLegacy = false;
	if (std::fread(header, sizeof(presetHeader), 1, f) != 1 || memcmp(header, presetHeader, sizeof(presetHeader)) != 0)
	{
		rewind(f);
		// legacy "Palette" header
		if (std::fread(header, 8, 1, f) != 1 || memcmp(header, "Palette", 8) != 0)
		{
			LOG_ERROR("Failed to load palette preset, preset header does not match expected header!");
			std::fclose(f);
			return false;
		}
		isLegacy = true;
	}

	for (ImVec4& col : colours)
	{
		float newCol[4];
		if (std::fread(newCol, sizeof(float), 4, f) != 4)
		{
			std::fclose(f);
			return false;
		}
		col = ImVec4{ newCol[0], newCol[1], newCol[2], newCol[3] };
	}

	std::fclose(f);

	if (isLegacy && WritePresetToDisk(colours, path)) // overwrite file with new header
		LOG_INFO("Successfully converted palette file \"%ws\" into new format.", path);

	return true;
}

static const wchar_t paletteFolderName[] = L"Palettes";

void PaletteEditor::GetPalettesFolderPath()
{
	DWORD nSize = GetModuleFileNameW(nullptr, palettesFolder, MAX_PATH);
	if (nSize == 0 || nSize == MAX_PATH)
	{
		LOG_ERROR("Unable to get module path! This program does not support paths over 260 characters!");
		return;
	}

	wchar_t* slashPtr = wcsrchr(palettesFolder, L'\\');
	++slashPtr;
	*slashPtr = L'\0';

	if (wcscat_s(palettesFolder, MAX_PATH, paletteFolderName) || wcscat_s(palettesFolder, MAX_PATH, L"\\"))
	{
		LOG_ERROR("Unable to concatenate palette folder name to path! This program does not support paths over 260 characters!");
		return;
	}

	gotPalettesFolder = true;
}

void PaletteEditor::CheckAndLoadFromDisk(PaletteEditor::PaletteData& palData)
{
	wchar_t palFilePath[MAX_PATH];
	swprintf(palFilePath, MAX_PATH, palettesFolder);

	wchar_t fileName[MAX_PATH];
	swprintf(fileName, MAX_PATH, L"%S", palData.name.c_str());
	wcscat(fileName, L".paletteMK1");

	if (wcscat_s(palFilePath, MAX_PATH, fileName))
	{
		LOG_ERROR("Failed to load: %s from disk! This program does not support paths over 260 characters!", palData.name.c_str());
		return;
	}

	DWORD attr = GetFileAttributesW(palFilePath);
	if (attr == INVALID_FILE_ATTRIBUTES || (attr & FILE_ATTRIBUTE_DIRECTORY))
	{
		// legacy ".palette" extension
		wchar_t legacyPath[MAX_PATH];
		swprintf(legacyPath, MAX_PATH, L"%s", palFilePath);
		wchar_t* dotPtr = wcsrchr(legacyPath, L'.');
		*dotPtr = L'\0';
		wcscat(legacyPath, L".palette");
		attr = GetFileAttributesW(legacyPath);
		if (attr == INVALID_FILE_ATTRIBUTES || (attr & FILE_ATTRIBUTE_DIRECTORY)) return;

		// convert to new extension automatically
		if (MoveFileW(legacyPath, palFilePath))
			LOG_INFO("Successfully converted palette %s to new extension.", palData.name.c_str());
		else
			swprintf(palFilePath, MAX_PATH, legacyPath);
	}

	bool loaded = ReadPresetFromDisk(palData.colours, palFilePath);
	if (loaded)
	{
		LOG_INFO("Loaded palette: %s from disk.", palData.name.c_str());
		palData.ApplyPaletteColour();
		palData.appliedPalette = true;
	}
}

void PaletteEditor::SetPaletteTexture_Hook(int64 ptr, FName ParameterName, UTexture2D* Value)
{
	const FName& palName = Value->GetFName();
	auto i = palettesData.find(palName);
	if (i != palettesData.end())
	{
		PaletteData& existingPal = i->second;

		if (!existingPal.weakPtr.IsValid())
		{
			existingPal.weakPtr = Value;

			if (existingPal.appliedPalette)
				existingPal.ApplyPaletteColour();

			if (!existingPal.inUI)
			{
				{
					std::lock_guard<std::mutex> lock(mtx_pal_UI);
					palettesUI.emplace_back(existingPal, i->first);
				}
				existingPal.inUI = true;
			}
		}
	}
	else
	{
		if (Value->PlatformData->PixelFormat == 0x2) // reject unsupported textures
		{
			auto& entry = palettesData.emplace(palName, PaletteData(Value)).first;
			PaletteData& data = entry->second;

			if (gotPalettesFolder)
				CheckAndLoadFromDisk(data);

			{
				std::lock_guard<std::mutex> lock(mtx_pal_UI);
				palettesUI.emplace_back(data, entry->first);
			}
			data.inUI = true;
		}
	}

	if (oSetTextureParameterValue)
		oSetTextureParameterValue(ptr, ParameterName, Value);
}