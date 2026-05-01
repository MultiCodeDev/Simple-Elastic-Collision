#include "raylib.h"
#include "simulation.h"
#include "constants.h"

int main() {
    
    InitWindow(WIDTH, HEIGHT, "Elastic Collision Simulation");
    SetTargetFPS(60);
    Simulation simulation;

    while(!WindowShouldClose()) {
        // Get input
        simulation.getInput();

        // Update 
        simulation.updatePositions();

        // Render
        BeginDrawing();
        simulation.drawSimulation();
        EndDrawing();
    }
    CloseWindow();

    return 0;
}