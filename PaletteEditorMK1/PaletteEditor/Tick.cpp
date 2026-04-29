#include "pch.h"
#include "PaletteEditor.h"
#include <queue>
#include <mutex>
#include <functional>
#include <ranges>

void PaletteEditor::Tick::ProcessTickQueue()
{
	std::queue<std::function<void()>> local_queue;

	{
		std::lock_guard<std::mutex> lock(mtx_tick_queue);
		if (!tick_queue.empty())
		{
			std::swap(local_queue, tick_queue);
		}
	}

	while (!local_queue.empty())
	{
		(local_queue.front())();
		local_queue.pop();
	}
}

void PaletteEditor::Tick::CheckPalettes()
{
	std::vector<size_t> invalid_palettes;
	{
		std::lock_guard<std::mutex> lock(mtx_pal_UI);
		for (size_t i = 0; i < palettesUI.size(); ++i)
		{
			PaletteData& palData = palettesData.at(palettesUI[i].fname);
			if (!palData.weakPtr.IsValid())
				invalid_palettes.push_back(i);
		}

		if (!invalid_palettes.empty())
		{
			for (size_t i : invalid_palettes | std::views::reverse)
			{
				PaletteData& palData = palettesData.at(palettesUI[i].fname);
				palettesUI.erase(palettesUI.begin() + i);
				palData.inUI = false;
			}
		}
	}
}