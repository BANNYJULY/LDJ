
#include "camera.hpp"

int main(int argc, char** argv)
{
    try
    {
        App app(argc, argv, "A3 - World and camera");

        Program program(
            std::string(SHADER_DIR) + "/scene.vert",
            std::string(SHADER_DIR) + "/scene.frag"
        );

        Mesh house;
        createMesh(house, houseVertices(), houseIndices());

        auto world = makeWorld(house);
        Camera camera;

        while (app.begin())
        {
            // A3.7: Update viewport
            glViewport(
                0,
                0,
                app.width,
                app.height
            );

            // Update camera controls
            updateCamera(camera, app);

            // Use shader program
            glUseProgram(program.id);

            // Upload camera matrices
            uploadCamera(
                program.id,
                camera,
                app.width,
                app.height
            );

            // Draw all objects
            for (const auto& o : world)
                drawObject(o, program.id);

            app.end();
        }

        return 0;
    }
    catch (const std::exception& e)
    {
        std::fprintf(stderr, "%s\n", e.what());
        return 1;
    }
}
