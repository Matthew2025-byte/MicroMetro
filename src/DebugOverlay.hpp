#pragma once

#include <SDL3/SDL.h>
#include <imgui.h>
#include <imgui_impl_sdl3.h>
#include <imgui_impl_sdlrenderer3.h>

#include "World.hpp"

class DebugOverlay {
   public:
	static constexpr bool OverlayEnabled = true;

	DebugOverlay(SDL_Window* window, SDL_Renderer* renderer) {
		if constexpr (!OverlayEnabled) return;

		IMGUI_CHECKVERSION();
		ImGui::CreateContext();

		ImGui_ImplSDL3_InitForSDLRenderer(window, renderer);
		ImGui_ImplSDLRenderer3_Init(renderer);
	}
	void DrawOverlay(SDL_Renderer* renderer, const World& world) {
		if constexpr (!OverlayEnabled) return;

		ImGui_ImplSDLRenderer3_NewFrame();
		ImGui_ImplSDL3_NewFrame();
		ImGui::NewFrame();

		// Station overlay
		for (std::size_t i = 0; i < world.stations.size(); ++i) {
			Vector2f pos = world.stations[i]->getPos();
			ImGui::SetNextWindowPos({ pos.x - 100, pos.y - 100 }, ImGuiCond_FirstUseEver);
			ImGui::Begin(std::format("##Station {}", i).c_str(), nullptr, ImGuiWindowFlags_AlwaysAutoResize);
			ImGui::Text("%s", std::format("Station {}", i).c_str());
			ImGui::Text("%s", std::format("Position: {}", pos).c_str());

			ImDrawList* draw_list = ImGui::GetBackgroundDrawList();
			ImVec2 p1 = { pos.x, pos.y };
			ImVec2 p2 = ImGui::GetWindowPos();
			draw_list->AddLine(p1, p2, IM_COL32(255, 255, 255, 255));
			ImGui::End();
		}

		// Train Overlay
		for (std::size_t i = 0; i < world.lines.size(); ++i) {
			for (std::size_t j = 0; j < world.lines[i].trains.size(); ++j) {
				auto [pos, angle] = world.lines[i].trainPos(world.lines[i].trains[j]);
				ImGui::Begin(std::format("##{} {}", i, j).c_str(), nullptr, ImGuiWindowFlags_AlwaysAutoResize);
				ImGui::Text("%s", std::format("Line {}", i).c_str());

				ImGui::Text("%s", std::format("Position: {:.0f}", pos).c_str());
				ImGui::SameLine();
				ImGui::Text("%s", std::format("Angle: {:.0f}", angle).c_str());

				ImGui::End();
			}
		}
		ImGui::Render();
	}

	DebugOverlay() = default;
};