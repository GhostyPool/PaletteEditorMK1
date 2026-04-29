#pragma once
#include "../unreal/UObject.h"
#include "../unreal/FName.h"
#include "../unreal/FWeakObjectPtr.h"
#include "../unreal/UTexture2D.h"
#include "../ImGui/ImGui.h"
#include <array>
#include <unordered_map>
#include <mutex>
#include <queue>
#include <functional>

class PaletteEditor
{
public:
	struct FNameHash
	{
		size_t operator()(const FName& name) const noexcept
		{
			return (static_cast<size_t>(name.Index) << 32) | static_cast<size_t>(name.Number);
		}
	};

	struct PaletteData
	{
		FWeakObjectPtr				weakPtr;
		const std::string			name;
		std::array<ImVec4, 16>		colours;
		bool						appliedPalette;
		bool						inUI;

		PaletteData(const UTexture2D* texObj)
			: weakPtr(texObj),
			name([fname = texObj->GetFName()] {
				FString temp;
				fname.ToString(&temp);
				wchar_t* texName = temp.GetStr();
				std::string strName = std::string(texName, texName + wcslen(texName));
				temp.Destroy();
				return strName;
			}()),
			colours{},
			appliedPalette(false),
			inUI(false)
		{
			colours.fill(ImVec4{ 1.0f, 1.0f, 1.0f, 1.0f });
		}

		void ApplyPaletteColour();
	};

	struct PaletteUI
	{
		std::string				name;
		std::array<ImVec4, 16>	colours;
		bool					appliedPalette;
		FName					fname;

		PaletteUI(const PaletteData& data, const FName& fname)
			: name(data.name),
			colours(data.colours),
			appliedPalette(data.appliedPalette),
			fname(fname)
		{
		}

		bool OpenPaletteLoadDialog();
		void OpenPaletteSaveDialog() const;
	};

	struct Tick
	{
		static void ProcessTickQueue();
		static void CheckPalettes();
		static inline std::queue<std::function<void()>> tick_queue;
		static inline std::mutex mtx_tick_queue;
	};

	static void CheckAndLoadFromDisk(PaletteEditor::PaletteData& data);
	static void GetPalettesFolderPath();

	static bool WritePresetToDisk(const std::array<ImVec4, 16>& colours, const wchar_t* path);
	static bool ReadPresetFromDisk(std::array<ImVec4, 16>& colours, const wchar_t* path);

	static void DrawPalettesMenu();

private:
	static inline std::unordered_map<FName, PaletteData, FNameHash> palettesData;
	static inline std::vector<PaletteUI> palettesUI;
	static inline std::mutex mtx_pal_UI;

	static inline wchar_t palettesFolder[MAX_PATH];
	static inline bool gotPalettesFolder = false;

public:
	static void SetPaletteTexture_Hook(int64 ptr, FName ParameterName, UTexture2D* Value);
	static inline void(*oSetTextureParameterValue)(int64, FName, UTexture2D*) = nullptr;
};