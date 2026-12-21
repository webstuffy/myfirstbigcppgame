#include <iostream>
#include <raylib.h>

#include <imgui.h>
#include <rlImGui.h>
#include <gameLayer/gameMain.h>

int main(void)
{
#if PRODUCTION_BUILD
	SetTraceLogLevel(LOG_NONE);
#endif
	SetConfigFlags(FLAG_WINDOW_RESIZABLE);
	InitWindow(800, 450, "window name");
	SetExitKey(KEY_NULL);
	SetTargetFPS(240);

#pragma region imgui
	rlImGuiSetup(true);


	ImGuiIO& io = ImGui::GetIO();
	io.FontGlobalScale = 2; // Make ImGui bigger
	io.ConfigFlags |= ImGuiConfigFlags_DockingEnable;

#pragma endregion

	if (!initGame())
	{
		return 0;
	}

	SetWindowFocused();
	while (!WindowShouldClose())
	{
		BeginDrawing();
		ClearBackground(BLACK);

#pragma region imgui
		rlImGuiBegin();

		//docking stuff
		ImGui::PushStyleColor(ImGuiCol_WindowBg, {});
		ImGui::PushStyleColor(ImGuiCol_DockingEmptyBg, {});
		ImGui::DockSpaceOverViewport(ImGui::GetMainViewport());
		ImGui::PopStyleColor(2);
#pragma endregion

		if (!updateGame())
		{
			CloseWindow();
		}
		

#pragma region imgui
		rlImGuiEnd();

#pragma endregion

		EndDrawing();
	}

#pragma region imgui
	rlImGuiShutdown();
#pragma endregion

	CloseWindow();

	closeGame();

	return 0;
}