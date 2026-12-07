// An ivf2 application: a scene window with lit primitives, a custom shader from assets/ and a
// small ImGui panel. Start here and replace the scene with your own.
//
// Documentation: https://interactive-visualisation-framework-2.readthedocs.io/

#include <imgui.h>
#include <ivf/gl.h>
#include <ivf/nodes.h>
#include <ivf/shader_material.h>
#include <ivfui/glfw_application.h>
#include <ivfui/glfw_scene_window.h>
#include <ivfui/ui.h>

// The optional libraries chosen with the APP_WITH_* options in CMakeLists.txt
#ifdef APP_WITH_VIS
#include <ivfvis/ivfvis.h>
#endif
#ifdef APP_WITH_PHYSICS
#include <ivfphysics/ivfphysics.h>
#endif
#ifdef APP_WITH_PROC
#include <ivfproc/ivfproc.h>
#endif
#ifdef APP_WITH_MUSIC
#include <ivfmusic/ivfmusic.h>
#endif

#include <memory>

class AppWindow : public ivfui::GLFWSceneWindow {
private:
    std::shared_ptr<ivf::ShaderMaterial> m_glow;
    glm::vec3 m_glowColor{0.3f, 0.9f, 1.0f};
    float m_pulse{1.0f};

public:
    using GLFWSceneWindow::GLFWSceneWindow;

    int onSetup() override
    {
        auto material = ivf::Material::create();
        material->setDiffuseColor(glm::vec4(0.9f, 0.55f, 0.2f, 1.0f));

        auto cube = ivf::Cube::create();
        cube->setMaterial(material);
        cube->setPos({-1.6f, 0.0f, 0.0f});
        add(cube);

        auto cylinder = ivf::CappedCylinder::create(0.7, 1.6);
        cylinder->setMaterial(material);
        cylinder->setPos({1.6f, 0.0f, 0.0f});
        add(cylinder);

        // A shader of our own, loaded from assets/shaders and reloaded when the files are saved
        m_glow = ivf::ShaderMaterial::createFromFiles("assets/shaders/glow.vert", "assets/shaders/glow.frag", "glow",
                                                      true);
        if (!m_glow)
            return -1; // the compile error is in the log

        auto sphere = ivf::Sphere::create(0.8);
        sphere->setMaterial(m_glow);
        add(sphere);

        auto floor = ivf::Plane::create(12.0, 12.0);
        floor->setPos({0.0f, -1.0f, 0.0f});
        add(floor);

        cameraManipulator()->setCameraPosition({0.0f, 3.0f, 7.0f});
        cameraManipulator()->setCameraTarget({0.0f, 0.0f, 0.0f});

        addShortcutHelp("Space", "Pulse on or off", "Application");
        return 0;
    }

    void onUpdate() override
    {
        m_glow->setUniform("time", static_cast<float>(elapsedTime()));
        m_glow->setUniform("pulse", m_pulse);
        m_glow->setUniform("glowColor", m_glowColor);
    }

    void onKey(ivf::Key key, int /*scancode*/, ivf::InputAction action, ivf::Modifiers /*mods*/) override
    {
        if (action == ivf::InputAction::Press && key == ivf::Key::Space)
            m_pulse = m_pulse > 0.0f ? 0.0f : 1.0f;
    }

    void onDrawUi() override
    {
        ivfui::placeNextWindow(ivfui::PanelPlacement::TopLeft);
        ImGui::Begin("Application");
        ImGui::ColorEdit3("Glow", &m_glowColor.x);
        ImGui::SliderFloat("Pulse", &m_pulse, 0.0f, 2.0f);
        ImGui::TextDisabled("Edit assets/shaders/glow.frag while this runs.");
        ImGui::End();
    }
};

int main()
{
    auto app = ivfui::GLFWApplication::create();
    app->hint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    app->hint(GLFW_CONTEXT_VERSION_MINOR, 3);
    app->hint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    app->hint(GLFW_SAMPLES, 4);

    auto window = std::make_shared<AppWindow>(1280, 720, "ivf2 application");
    app->addWindow(window);
    return app->loop();
}
