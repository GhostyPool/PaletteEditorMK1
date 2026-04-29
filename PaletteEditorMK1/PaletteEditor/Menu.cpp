#include "pch.h"
#include "PaletteEditor.h"
#include "../EHP/SDK.h"
#include <mutex>
#include <queue>
#include <functional>

extern "C" PLUGIN_API void TabFunction()
{
	PaletteEditor::DrawPalettesMenu();
}

void PaletteEditor::DrawPalettesMenu()
{

	std::vector<PaletteUI> renderPalettesUI;
	{
		std::lock_guard<std::mutex> lock(mtx_pal_UI);
		if (!PaletteEditor::palettesUI.empty())
			renderPalettesUI = palettesUI;
	}

	if (!renderPalettesUI.empty())
	{
		for (PaletteUI& ui_data : renderPalettesUI)
		{
			const ImVec4 buttonCol = MK12HOOKSDK::ImGui_GetStyleColorVec4(ImGuiCol_Button);
			const ImVec4 hoveredCol = MK12HOOKSDK::ImGui_GetStyleColorVec4(ImGuiCol_ButtonHovered);
			const ImVec4 activeCol = MK12HOOKSDK::ImGui_GetStyleColorVec4(ImGuiCol_ButtonActive);

			// Red
			const ImVec4 buttonColRed{ 0.72f, 0.32f, 0.28f, buttonCol.w };
			const ImVec4 hoveredColRed{ 0.84f, 0.38f, 0.34f, hoveredCol.w };
			const ImVec4 activeColRed{ 0.58f, 0.26f, 0.24f, activeCol.w };

			// Green
			const ImVec4 buttonColGreen{ 0.38f, 0.62f, 0.44f, buttonCol.w };
			const ImVec4 hoveredColGreen{ 0.46f, 0.72f, 0.52f, hoveredCol.w };
			const ImVec4 activeColGreen{ 0.30f, 0.52f, 0.36f, activeCol.w };

			// Blue
			const ImVec4 buttonColBlue{ 0.36f, 0.50f, 0.72f, buttonCol.w };
			const ImVec4 hoveredColBlue{ 0.44f, 0.60f, 0.82f, hoveredCol.w };
			const ImVec4 activeColBlue{ 0.28f, 0.40f, 0.60f, activeCol.w };

			// Orange
			const ImVec4 buttonColYellow{ 0.78f, 0.54f, 0.26f, buttonCol.w };
			const ImVec4 hoveredColYellow{ 0.88f, 0.62f, 0.30f, hoveredCol.w };
			const ImVec4 activeColYellow{ 0.66f, 0.44f, 0.20f, activeCol.w };

			// widths
			const ImVec2 fullWidth = ImVec2{ MK12HOOKSDK::ImGui_CalcItemWidth(), 0.0f };
			const ImVec2 halfWidth = ImVec2{ (fullWidth.x - MK12HOOKSDK::ImGui_GetStyle().ItemSpacing.x) * 0.5f, 0.0f };

			// lambda helper for finding index of palette in UI (runs in game thread)
			auto FindInUI = [](FName fname) {
				for (int i = 0; i < palettesUI.size(); ++i)
				{
					if (palettesUI[i].fname == fname)
					{
						return i;
					}
				}
				return -1;
			};

			if (MK12HOOKSDK::ImGui_CollapsingHeader(ui_data.name.c_str()))
			{
				MK12HOOKSDK::ImGui_PushID(ui_data.name.c_str());

				for (int i = 0; i < 16; i++)
				{
					char label[32] = {};
					snprintf(label, sizeof(label), "Colour %d", i + 1);
					const bool colour_changed = MK12HOOKSDK::ImGui_ColorEdit4(label, &ui_data.colours[i].x);
					if (colour_changed)
					{
						std::lock_guard<std::mutex> lock(Tick::mtx_tick_queue);
						
						// sync colour updates
						Tick::tick_queue.emplace([ui_data, i, FindInUI]() {
							int p = FindInUI(ui_data.fname);
							if (p != -1)
							{
								std::lock_guard<std::mutex> lock(mtx_pal_UI);
								palettesUI[p].colours[i] = ui_data.colours[i];
							}
						});
					}

					if (MK12HOOKSDK::ImGui_IsItemDeactivatedAfterEdit() || (colour_changed && !MK12HOOKSDK::ImGui_IsItemActive()))
					{
						std::lock_guard<std::mutex> lock(Tick::mtx_tick_queue);

						Tick::tick_queue.emplace([ui_data, i, FindInUI]() {
							PaletteData& palData = palettesData.at(ui_data.fname);
							palData.colours[i] = ui_data.colours[i];

							if (palData.inUI)
							{
								int p = FindInUI(ui_data.fname);
								if (p != -1)
								{
									std::lock_guard<std::mutex> lock(mtx_pal_UI);
									palettesUI[p].colours[i] = ui_data.colours[i];
								}
							}
						});
					}

					if (i == 0)
					{
						MK12HOOKSDK::ImGui_SameLine(MK12HOOKSDK::ImGui_GetItemRectSize().x + MK12HOOKSDK::ImGui_GetStyle().ItemSpacing.x + 50.0f, -1.0f);
						if (MK12HOOKSDK::ImGui_Button("Randomize colours"))
						{
							for (int c = 0; c < 16; c++)
							{
								ImVec4 random = { ((float)rand() / RAND_MAX), ((float)rand() / RAND_MAX), ((float)rand() / RAND_MAX), ((float)rand() / RAND_MAX) };
								ui_data.colours[c] = random;
							}

							{
								std::lock_guard<std::mutex> lock(Tick::mtx_tick_queue);
								Tick::tick_queue.emplace([ui_data, FindInUI]() {
									PaletteData& palData = palettesData.at(ui_data.fname);
									palData.colours = ui_data.colours;

									if (palData.inUI)
									{
										int p = FindInUI(ui_data.fname);
										if (p != -1)
										{
											std::lock_guard<std::mutex> lock(mtx_pal_UI);
											palettesUI[p].colours = ui_data.colours;
										}
									}
								});
							}
						}
					}
					else if (i == 1)
					{
						const float randomizeButtonWidth = MK12HOOKSDK::ImGui_CalcTextSize("Randomize colours").x + MK12HOOKSDK::ImGui_GetStyle().FramePadding.x * 2.0f;
						const float resetButtonWidth = MK12HOOKSDK::ImGui_CalcTextSize("Reset colours").x + MK12HOOKSDK::ImGui_GetStyle().FramePadding.x * 2.0f;
						MK12HOOKSDK::ImGui_SameLine(MK12HOOKSDK::ImGui_GetItemRectSize().x + MK12HOOKSDK::ImGui_GetStyle().ItemSpacing.x + 50.0f + randomizeButtonWidth * 0.5f - resetButtonWidth * 0.5f, -1.0f);
						MK12HOOKSDK::ImGui_PushStyleColor(ImGuiCol_Button, buttonColRed);
						MK12HOOKSDK::ImGui_PushStyleColor(ImGuiCol_ButtonHovered, hoveredColRed);
						MK12HOOKSDK::ImGui_PushStyleColor(ImGuiCol_ButtonActive, activeColRed);
						if (MK12HOOKSDK::ImGui_Button("Reset colours"))
						{
							for (int c = 0; c < 16; c++)
							{
								ImVec4 white{ 1.0f, 1.0f, 1.0f, 1.0f };
								ui_data.colours[c] = white;
							}

							{
								std::lock_guard<std::mutex> lock(Tick::mtx_tick_queue);
								Tick::tick_queue.emplace([ui_data, FindInUI]() {
									PaletteData& palData = palettesData.at(ui_data.fname);
									palData.colours = ui_data.colours;

									if (palData.inUI)
									{
										int p = FindInUI(ui_data.fname);
										if (p != -1)
										{
											std::lock_guard<std::mutex> lock(mtx_pal_UI);
											palettesUI[p].colours = ui_data.colours;
										}
									}
									});
							}
						}
						MK12HOOKSDK::ImGui_PopStyleColor(3);
					}
				}



				// Apply button
				bool pressedApplyKey = MK12HOOKSDK::ImGui_IsKeyPressed(ImGuiKey_Enter, 0, 0) || MK12HOOKSDK::ImGui_IsKeyPressed(ImGuiKey_KeypadEnter, 0, 0) || MK12HOOKSDK::ImGui_IsKeyPressed(ImGuiKey_Space, 0, 0);
				MK12HOOKSDK::ImGui_PushStyleColor(ImGuiCol_Button, buttonColGreen);
				MK12HOOKSDK::ImGui_PushStyleColor(ImGuiCol_ButtonHovered, hoveredColGreen);
				MK12HOOKSDK::ImGui_PushStyleColor(ImGuiCol_ButtonActive, activeColGreen);
				if (MK12HOOKSDK::ImGui_ButtonEx("Apply", &fullWidth, 0) || (pressedApplyKey && !MK12HOOKSDK::ImGui_GetIO().WantTextInput))
				{
					std::lock_guard<std::mutex> lock(Tick::mtx_tick_queue);
					Tick::tick_queue.emplace([ui_data, FindInUI]() {
						PaletteData& palData = palettesData.at(ui_data.fname);
						palData.colours = ui_data.colours;
						palData.ApplyPaletteColour();
						palData.appliedPalette = true;
						
						if (palData.inUI) // if it's also in the UI, update it there too
						{
							int p = FindInUI(ui_data.fname);
							if (p != -1)
							{
								std::lock_guard<std::mutex> lock(mtx_pal_UI);
								palettesUI[p].appliedPalette = true;
								palettesUI[p].colours = ui_data.colours;
							}
						}
					});
				}
				MK12HOOKSDK::ImGui_PopStyleColor(3);


				
				// Save button
				MK12HOOKSDK::ImGui_PushStyleColor(ImGuiCol_Button, buttonColBlue);
				MK12HOOKSDK::ImGui_PushStyleColor(ImGuiCol_ButtonHovered, hoveredColBlue);
				MK12HOOKSDK::ImGui_PushStyleColor(ImGuiCol_ButtonActive, activeColBlue);
				if (MK12HOOKSDK::ImGui_ButtonEx("Save preset", &halfWidth, 0))
				{
					ui_data.OpenPaletteSaveDialog();
				}
				MK12HOOKSDK::ImGui_PopStyleColor(3);



				// Load button
				MK12HOOKSDK::ImGui_PushStyleColor(ImGuiCol_Button, buttonColYellow);
				MK12HOOKSDK::ImGui_PushStyleColor(ImGuiCol_ButtonHovered, hoveredColYellow);
				MK12HOOKSDK::ImGui_PushStyleColor(ImGuiCol_ButtonActive, activeColYellow);
				MK12HOOKSDK::ImGui_SameLine(0.0f, -1.0f);
				if (MK12HOOKSDK::ImGui_ButtonEx("Load preset", &halfWidth, 0))
				{
					bool loaded = ui_data.OpenPaletteLoadDialog();
					if (loaded)
					{
						{
							std::lock_guard<std::mutex> lock(Tick::mtx_tick_queue);
							Tick::tick_queue.emplace([ui_data, FindInUI]() {
								PaletteData& palData = palettesData.at(ui_data.fname);
								palData.colours = ui_data.colours;
								palData.ApplyPaletteColour();
								palData.appliedPalette = true;

								if (palData.inUI)
								{
									int p = FindInUI(ui_data.fname);
									if (p != -1)
									{
										std::lock_guard<std::mutex> lock(mtx_pal_UI);
										palettesUI[p].appliedPalette = true;
										palettesUI[p].colours = ui_data.colours;
									}
								}
							});
						}
					}
				}
				MK12HOOKSDK::ImGui_PopStyleColor(3);

				if (ui_data.appliedPalette)
				{
					// Reset button
					MK12HOOKSDK::ImGui_PushStyleColor(ImGuiCol_Button, buttonColRed);
					MK12HOOKSDK::ImGui_PushStyleColor(ImGuiCol_ButtonHovered, hoveredColRed);
					MK12HOOKSDK::ImGui_PushStyleColor(ImGuiCol_ButtonActive, activeColRed);
					if (MK12HOOKSDK::ImGui_ButtonEx("Remove applied palette", &fullWidth, 0))
					{
						ui_data.appliedPalette = false;

						// sync with palettesData
						{
							std::lock_guard<std::mutex> lock(Tick::mtx_tick_queue);
							Tick::tick_queue.emplace([ui_data, FindInUI]() {
								PaletteData& palData = palettesData.at(ui_data.fname);
								palData.appliedPalette = false;

								if (palData.inUI)
								{
									int p = FindInUI(ui_data.fname);
									if (p != -1)
									{
										std::lock_guard<std::mutex> lock(mtx_pal_UI);
										palettesUI[p].appliedPalette = false;
									}
								}
							});
						}
					}

					if (MK12HOOKSDK::ImGui_IsItemHovered(0))
					{
						MK12HOOKSDK::ImGui_SetTooltip("Takes effect on character reload.");
					}
					MK12HOOKSDK::ImGui_PopStyleColor(3);
				}

				MK12HOOKSDK::ImGui_PopID();
			}
		}
	}
	else
		MK12HOOKSDK::ImGui_Text("No palettes currently loaded!");
}