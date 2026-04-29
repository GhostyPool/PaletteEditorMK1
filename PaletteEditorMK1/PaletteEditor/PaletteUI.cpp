#include "pch.h"
#include "PaletteEditor.h"
#include <shobjidl.h>

static void ShowMessageBox(bool success, bool saving)
{
	if (success)
	{
		const wchar_t* type = saving ? L"saved" : L"loaded";
		std::wstring message = std::wstring(L"Palette ") + type + L" successfully.";
		MessageBoxW(nullptr, message.c_str(), L"Success", MB_OK | MB_ICONINFORMATION);
	}
	else
	{
		const wchar_t* type = saving ? L"save" : L"load";
		std::wstring message = std::wstring(L"Failed to ") + type + L" palette!";
		MessageBoxW(nullptr, message.c_str(), L"Error", MB_OK | MB_ICONERROR);
	}
}

#define PrintErrorMessage(hr) LOG_ERROR("Encountered error: 0x%08X", hr);

bool PaletteEditor::PaletteUI::OpenPaletteLoadDialog()
{
	bool loaded = false;
	bool needUninit = false;
	HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
	if (hr == S_OK) needUninit = true;
	else if (hr == S_FALSE) needUninit = true;
	else if (hr == RPC_E_CHANGED_MODE) needUninit = false;
	else
	{
		PrintErrorMessage(hr);
		goto leave;
	}

	IFileOpenDialog* dialog = nullptr;
	hr = CoCreateInstance(CLSID_FileOpenDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&dialog));
	if (FAILED(hr))
	{
		PrintErrorMessage(hr);
		goto leave;
	}

	COMDLG_FILTERSPEC filters[] =
	{
		{ L"MK1 palette preset (*.paletteMK1)", L"*.paletteMK1" },
		{ L"All Files (*.*)", L"*.*" }
	};
	dialog->SetFileTypes(ARRAYSIZE(filters), filters);
	dialog->SetFileTypeIndex(1);
	dialog->SetTitle(L"Load palette preset");

	hr = dialog->Show(nullptr);
	if (FAILED(hr)) goto release_dialog;

	IShellItem* file = nullptr;
	hr = dialog->GetResult(&file);
	if (FAILED(hr) || !file) goto release_dialog;

	PWSTR pszPath = nullptr;
	hr = file->GetDisplayName(SIGDN_FILESYSPATH, &pszPath);
	file->Release();
	if (FAILED(hr) || !pszPath) goto release_dialog;

	loaded = ReadPresetFromDisk(colours, pszPath);
	CoTaskMemFree(pszPath);

release_dialog:
	dialog->Release();

leave:
	if (needUninit) CoUninitialize();
	if (hr != HRESULT_FROM_WIN32(ERROR_CANCELLED)) ShowMessageBox(loaded, false);
	return loaded;
}
void PaletteEditor::PaletteUI::OpenPaletteSaveDialog() const
{
	bool saved = false;
	bool needUninit = false;
	HRESULT hr = CoInitializeEx(nullptr, COINIT_APARTMENTTHREADED);
	if (hr == S_OK) needUninit = true;
	else if (hr == S_FALSE) needUninit = true;
	else if (hr == RPC_E_CHANGED_MODE) needUninit = false;
	else
	{
		PrintErrorMessage(hr);
		goto leave;
	}

	IFileSaveDialog* dialog = nullptr;
	hr = CoCreateInstance(CLSID_FileSaveDialog, nullptr, CLSCTX_INPROC_SERVER, IID_PPV_ARGS(&dialog));
	if (FAILED(hr))
	{
		PrintErrorMessage(hr);
		goto leave;
	}

	COMDLG_FILTERSPEC filters[] =
	{
		{ L"MK1 palette preset (*.paletteMK1)", L"*.paletteMK1" },
		{ L"All Files (*.*)", L"*.*" }
	};
	dialog->SetFileTypes(ARRAYSIZE(filters), filters);
	dialog->SetFileTypeIndex(1);
	dialog->SetDefaultExtension(L"paletteMK1");
	dialog->SetFileName(std::wstring(name.begin(), name.end()).c_str());
	dialog->SetTitle(L"Save MK1 palette preset");

	hr = dialog->Show(nullptr);
	if (FAILED(hr)) goto release_dialog;

	IShellItem* file = nullptr;
	hr = dialog->GetResult(&file);
	if (FAILED(hr) || !file) goto release_dialog;

	PWSTR pszPath = nullptr;
	hr = file->GetDisplayName(SIGDN_FILESYSPATH, &pszPath);
	file->Release();
	if (FAILED(hr) || !pszPath) goto release_dialog;

	saved = WritePresetToDisk(colours, pszPath);
	CoTaskMemFree(pszPath);

release_dialog:
	dialog->Release();

leave:
	if (needUninit) CoUninitialize();
	if (hr != HRESULT_FROM_WIN32(ERROR_CANCELLED)) ShowMessageBox(saved, true);
}