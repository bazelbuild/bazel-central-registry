// Use the same include form as implot3d.h. Mixing "imgui.h" and
// <imgui/imgui.h> includes the header twice on Windows.
#include "imgui.h"
#include "implot3d.h"

#include <cstdio>

static_assert(IMPLOT3D_VERSION_NUM == 500, "Expected ImPlot3D 0.5");

int main() {
    IMGUI_CHECKVERSION();
    ImGui::CreateContext();
    ImPlot3D::CreateContext();

    ImGuiIO& io = ImGui::GetIO();
    io.IniFilename = nullptr;
    io.LogFilename = nullptr;
    io.DisplaySize = ImVec2(1920, 1080);
    io.DeltaTime = 1.0f / 60.0f;
    io.BackendFlags |= ImGuiBackendFlags_RendererHasVtxOffset;

    unsigned char* pixels = nullptr;
    int width = 0, height = 0;
    io.Fonts->GetTexDataAsRGBA32(&pixels, &width, &height);
    io.Fonts->SetTexID(static_cast<ImTextureID>(1));

    const double xs[] = {0, 1, 2, 3};
    const double ys[] = {0, 1, 4, 2};
    const double zs[] = {0, 2, 1, 3};

    bool saw_plot = false;
    bool saw_geometry = false;
    for (int frame = 0; frame < 10; ++frame) {
        ImGui::NewFrame();
        ImPlot3D::ShowDemoWindow();

        ImGui::SetNextWindowPos(ImVec2(0, 0));
        ImGui::SetNextWindowSize(ImVec2(600, 600));
        ImGui::Begin("Smoke test");
        if (ImPlot3D::BeginPlot("Line and scatter")) {
            ImPlot3D::PlotLine("Line", xs, ys, zs, 4);
            ImPlot3D::PlotScatter("Scatter", xs, ys, zs, 4);
            ImPlot3D::EndPlot();
            saw_plot = true;
        }
        ImGui::End();

        ImGui::Render();
        const ImDrawData* draw_data = ImGui::GetDrawData();
        saw_geometry |= draw_data != nullptr && draw_data->Valid && draw_data->TotalVtxCount > 0;
    }

    ImPlot3D::DestroyContext();
    ImGui::DestroyContext();

    if (!saw_plot || !saw_geometry) {
        std::fprintf(stderr, "saw_plot=%d saw_geometry=%d\n", saw_plot, saw_geometry);
        return 1;
    }
    return 0;
}
